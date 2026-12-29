#include "Garden.h"
#include "Castle.h"
#include <bit>

namespace garden
{
int Progress::seedCount() const { return std::popcount(seeds); }
int Progress::bloomCount() const { return std::popcount(blooms); }

float Plot::distance(V point, float time, V* normal) const
{
    V d = point - at(time);
    float a = std::abs(d.x) - extent.x + corner;
    float b = std::abs(d.y) - extent.y + corner;
    V outside{std::max(0.f,a), std::max(0.f,b)};
    if (normal)
    {
        V n = outside.size() > .0001f ? outside.unit() : (a > b ? V(1,0) : V(0,1));
        *normal = {std::copysign(n.x,d.x), std::copysign(n.y,d.y)};
    }
    return outside.size() + std::min(std::max(a,b),0.f) - corner;
}

float Course::floor(V point, float time, int* plotId, float margin) const
{
    float best = WaterZ;
    int id = -1;
    for (int i=0; i<int(plots.size()); ++i)
    {
        const Plot& plot = plots[i];
        const float z = plot.at(time).z;
        if (z <= point.z && z > best && plot.distance(point,time) <= margin)
        {
            best = z;
            id = i;
        }
    }
    if (plotId) *plotId = id;
    return best;
}

void Game::load(int course, Progress data, int keyMask, int wardMask)
{
    index = std::clamp(course,0,Hub);
    level = makeCourse(index);
    progress = data;
    if(level.seeds<32) progress.seeds &= (1u << level.seeds)-1;
    progress.blooms &= (1u << level.blooms)-1;
    if (progress.flag > level.flags) progress.flag = 0;
    events.clear();
    time = 0;
    lockNotice = 0;
    won = false;
    portal = -1;
    keys=keyMask; wards=wardMask;
    boss={};
    race=0; carrying=false;
    for(auto& state:doors) state=0;
    for(auto& count:counts) count=0;
    const int seedTask=job(Job::Seeds);
    if(seedTask>=0) counts[seedTask]=progress.seedCount();
    const int battle=job(Job::Boss);
    if (battle>=0 && !goalMet(battle))
    {
        boss.id=index/2;
        boss.full=boss.health=boss.id==11?6:(boss.major()?4:3);
        boss.home=boss.p=level.jobs[battle].p;
    }
    for (Item& i : level.items)
    {
        if ((i.type==Thing::Parcel && goalMet(job(Job::Parcel))) ||
            (i.type==Thing::StartGate && goalMet(job(Job::Race)))) i.gone=true;
        if (i.type == Thing::Key) i.gone=keys&1;
        if (i.type == Thing::Seed || i.type == Thing::Ink) i.gone = (progress.seeds & (1u << i.value)) != 0;
        if (i.type == Thing::Bloom || i.type == Thing::Switch) i.gone = (progress.blooms & (1u << i.value)) != 0;
    }
    resetPlayer(true);
}

void Game::resetPlayer(bool useFlag)
{
    dropParcel();
    race=0;
    if (boss.alive())
    {
        boss.p=boss.home;
        boss.enter(Phase::Idle,0);
        boss.attacks.clear();
    }
    beet = {};
    beet.p = level.start;
    if (useFlag && progress.flag)
    {
        if (const Item* flag = level.find(Thing::Flag,progress.flag)) beet.p = flag->p;
    }
    beet.p.z = level.floor(beet.p + V(0,0,20),time,&beet.floorId);
    beet.grace = .11f;
    beet.invulnerable = useFlag && progress.flag ? .75f : 0;
    respawn = 0;
}

void Game::hurt(V from)
{
    Player& b = beet;
    if (b.invulnerable > 0 || respawn > 0) return;
    dropParcel();
    b.hp--;
    b.invulnerable = 1.75f;
    b.hurt = .28f;
    b.dash = b.pound = b.spin = b.grace = 0;
    b.wallTime = b.kickTime = b.dashBuffer = b.buffer = 0;
    b.floorId = -1;
    b.velocity = (b.p-from).flat().unit()*394 + V(0,0,535);
    emit(Cue::Hit,b.p,b.hp);
    if (b.hp <= 0) respawn = .95f;
}

void Game::collect(Item& i)
{
    i.gone = true;
    if (i.type == Thing::Seed)
    {
        progress.seeds |= (1u << i.value);
        emit(Cue::Collect,i.at(time),progress.seedCount());
        credit(Job::Seeds,i.at(time));
    }
    else
    {
        award(i.value);
    }
}

void Game::press(V p)
{
    for (Item& item : level.items)
    {
        if (item.gone) continue;
        V d = item.at(time)-p;
        if (std::abs(d.z) > 98) continue;
        float dist = d.flat().size();
        if (item.type == Thing::Switch && dist < 146)
        {
            emit(Cue::Press, item.p);
            collect(item);
        }
        if(item.type==Thing::Plate && dist<132)
        {
            item.gone=true;
            credit(Job::Plates,item.p);
        }
        if ((item.type == Thing::Bug || item.type == Thing::Crate) && dist < 209)
        {
            item.gone = true;
            credit(item.type==Thing::Bug?Job::Hunt:Job::Crates,item.at(time));
            emit(item.type == Thing::Bug ? Cue::Defeat : Cue::Break,item.at(time));
            if (item.type == Thing::Crate && beet.hp < 3) { beet.hp++; emit(Cue::Heal,beet.p); }
        }
    }
}

void Game::touch(Item& i, bool landedHard)
{
    if (i.gone || respawn > 0 || won) return;
    Player& b = beet;
    V at = i.at(time);
    V d = b.p-at;
    if (i.type == Thing::Painting)
    {
        const V n=i.travel, tangent{-n.y,n.x};
        const float side=d.dot(n), lateral=std::abs(d.dot(tangent));
        if (lateral>438 || std::abs(side)>98 || d.z>602) return;
        // Enter from the painted side only. Running into the frame on foot
        // stops at the sill and gives a clear opportunity to jump.
        if (side>=0 && side<87 && lateral<354 && d.z>=55 && d.z<454 &&
            !b.grounded() && b.velocity.dot(n)<40 && b.pound<=0)
        {
            if(frameOpen(i.value))
            {
                portal=i.value;
                emit(Cue::Portal,b.p,i.value);
            }
            else
            {
                b.p+=n*(89-side);
                b.velocity=n*310+V(0,0,237);
                if(lockNotice<=0) { emit(Cue::Sealed,i.p,i.value); lockNotice=2.25f; }
            }
        }
        else if(std::abs(side)<64)
        {
            V out=n*(side>=0?1.f:-1.f);
            b.p+=out*(64-std::abs(side));
            b.velocity=b.velocity-out*std::min(0.f,b.velocity.dot(out));
        }
        return;
    }
    float dist = d.flat().size();
    if (dist > 175 || d.z > 235 || d.z < -210) return;
    switch (i.type)
    {
    case Thing::Door: break;
    case Thing::Key:
        if(dist<123 && d.z>=-158 && d.z<85)
        {
            keys|=1;
            i.gone=true;
            emit(Cue::ClaimKey,i.p);
        }
        break;
    case Thing::Ring: case Thing::Lamp: case Thing::Target:
        if(dist<102 && d.z>(i.type==Thing::Ring?-169:-47) && d.z<88 &&
           (i.type!=Thing::Target || b.dash>0))
        {
            i.gone=true;
            credit(i.type==Thing::Ring?Job::Rings:i.type==Thing::Lamp?Job::Lights:Job::Dash,i.p);
        }
        break;
    case Thing::StartGate:
        if(dist<90 && d.z>=-36 && d.z<149 && race<=0 && !goalMet(job(Job::Race)))
        {
            race=float(level.jobs[job(Job::Race)].amount);
            emit(Cue::Challenge,i.p,job(Job::Race));
        }
        break;
    case Thing::Parcel:
        if(dist<88 && d.z>=-40 && d.z<129 && !goalMet(job(Job::Parcel)))
        {
            carrying=true;
            i.gone=true;
            emit(Cue::Challenge,i.p,job(Job::Parcel));
        }
        break;
    case Thing::Plate: break;
    case Thing::Seed:
        if (dist < 66 && d.z > -138 && d.z < 35) collect(i);
        break;
    case Thing::Ink:
        if (dist < 82 && d.z > -120 && d.z < 59)
        {
            i.gone=true;
            progress.seeds|=1u<<i.value;
            emit(Cue::Ink,i.p,progress.seedCount());
        }
        break;
    case Thing::Bloom:
        if (dist < 91 && d.z >= -55 && d.z < 185)
        {
            Job task=level.jobs[i.value].kind;
            if(task==Job::Find || (task==Job::Race && race>0) || (task==Job::Parcel && carrying)) collect(i);
        }
        break;
    case Thing::Switch:
        if (landedHard && dist < 146) collect(i);
        break;
    case Thing::Heart:
        if (dist < 73 && b.hp < 3 && d.z >= -48 && d.z < 129)
        {
            i.gone = true;
            i.timer = 18;
            b.hp++;
            emit(Cue::Heal,at);
        }
        break;
    case Thing::Flag:
        if (dist < 153 && d.z >= -12 && d.z < 145 && progress.flag != i.value)
        {
            progress.flag = uint8_t(i.value);
            b.hp = 3;
            emit(Cue::Flag,at,i.value);
        }
        break;
    case Thing::Bell:
        if (dist < 112 && d.z >= -18 && d.z < 208)
        {
            if (bellReady())
            {
                won = true;
                progress.cleared = true;
                progress.flag = 0;
                emit(Cue::Clear,at);
            }
            else if (lockNotice <= 0) { emit(Cue::Locked,at); lockNotice = 4; }
        }
        break;
    case Thing::Spikes:
        if (dist < 85 && d.z > -39 && d.z < 41 && !landedHard) hurt(at);
        break;
    case Thing::Crate:
    case Thing::Bee:
    case Thing::Bug:
        if (dist < (i.type == Thing::Crate ? 65 : 67) && d.z >= -76 && d.z < 65)
        {
            bool stomp = b.velocity.z < -65 && d.z > 22;
            if (stomp || b.dash > 0 || b.pound > 0 || landedHard)
            {
                i.gone = true;
                credit(i.type==Thing::Crate?Job::Crates:Job::Hunt,at);
                emit(i.type == Thing::Crate ? Cue::Break : Cue::Defeat,at);
                if (stomp && b.pound <= 0)
                {
                    b.velocity.z = 760;
                    b.canSpin = b.canDash = true;
                    b.floorId = -1;
                    b.spin = .38f;
                }
                if (i.type == Thing::Crate && b.hp < 3) { b.hp++; emit(Cue::Heal,b.p); }
            }
            else if (i.type != Thing::Crate) hurt(at);
            else if (dist > 0) b.p += d.flat().unit() * (65-dist);
        }
        break;
    default: break;
    }
}

static void decay(float& t) { t = std::max(0.f,t-Step); }

void Game::move(const Input& in)
{
    Player& b = beet;
    const bool grounded = b.grounded();
    decay(b.squash); decay(b.hurt); decay(b.dash); decay(b.spin);
    decay(b.dashWait); decay(b.invulnerable); decay(b.grace); decay(b.buffer);
    decay(b.wallTime); decay(b.kickTime); decay(b.minSpinDelay); decay(b.dashBuffer);
    b.sliding=false;
    b.landTime += Step;
    if (grounded)
    {
        const Plot& ride = level.plots[b.floorId];
        b.p += ride.at(time)-ride.at(time-Step);
        b.grace = .115f;
    }
    V dir = in.dir.flat();
    if (dir.size() > 1) dir = dir.unit();
    if (in.jump && b.pound <= 0) b.buffer = .143f;
    // A press just short of a landing or cooldown expiry should still count.
    if (in.dash && b.pound <= 0 && b.hurt <= 0) b.dashBuffer = .101f;
    // Sample the normal before consuming input. A jump pressed just before
    // contact becomes a kick even if this frame has not quite hit the wall.
    bool onWall=false;
    if (!grounded && b.kickTime<=.035f && b.pound<=0 && b.hurt<=0)
    {
        float best=PlayerRadius+18;
        for (const Block& block : level.blocks)
        {
            if ((block.door>=0 && doors[block.door]>.54f) || b.p.z>1150) continue;
            V n;
            float gap=block.distance(b.p,&n);
            if(gap<0 || gap>best || b.velocity.dot(n)>183) continue;
            b.wallTime=.129f;
            b.wallNormal=n;
            best=gap;
            onWall=gap<PlayerRadius+5;
        }
        for (const Plot& plot : level.plots)
        {
            if (!plot.solid() || plot.p.z<b.p.z+8 || plot.p.z-plot.extent.z>b.p.z+68) continue;
            V n;
            float gap=plot.distance(b.p,time,&n);
            if(gap<0 || gap>best || b.velocity.dot(n)>183) continue;
            b.wallTime=.129f;
            b.wallNormal=n;
            best=gap;
            onWall=gap<PlayerRadius+5;
        }
    }
    if (b.hurt <= 0)
    {
        if (b.dash <= 0 && b.pound <= 0 && b.kickTime<=0 && dir.size() > .06f) b.facing = dir.unit();
        if (in.pound && !grounded && b.pound <= 0)
        {
            b.pound = Step;
            b.dash = b.spin = b.buffer = b.grace = b.dashBuffer = 0;
            b.velocity = {0,0,185};
            emit(Cue::Pound,b.p);
        }
        if (b.pound > 0)
        {
            b.pound += Step;
            if (b.pound > .112f) b.velocity.z = -1720;
        }
        else
        {
            if (b.buffer > 0 && b.grace > 0)
            {
                b.combo = b.landTime < .30f && b.velocity.flat().size() > 205 ? (b.combo%3)+1 : 1;
                b.velocity.z = b.combo == 1 ? 924.f : (b.combo == 2 ? 1012.f : 1140.f);
                b.floorId = -1;
                b.grace = b.buffer = b.dash = 0;
                b.downTime = .086f;
                b.minSpinDelay=.119f;
                if (b.combo == 3) b.spin = .56f;
                emit(Cue::Jump,b.p,b.combo);
            }
            else if (b.buffer>0 && b.wallTime>0 && b.kickTime<=0)
            {
                V tangent=b.velocity.flat()-b.wallNormal*b.velocity.dot(b.wallNormal);
                b.velocity=b.wallNormal*692 + tangent*.56f + V(0,0,984);
                b.facing=b.velocity.flat().unit();
                b.dash=b.wallTime=b.buffer=b.spin=0;
                b.kickTime=.198f;
                b.downTime=.228f;
                b.minSpinDelay=.102f;
                b.canSpin=b.canDash=true;
                onWall=false;
                emit(Cue::Kick,b.p+V(0,0,34));
            }
            else if (b.buffer>0 && b.canSpin && !grounded && b.grace<=0 && b.minSpinDelay<=0 &&
                     (b.velocity.z>=0 || b.p.z-level.floor(b.p,time)>44))
            {
                b.canSpin = false;
                b.velocity.z = std::max(b.velocity.z,835.f);
                b.spin = .44f;
                b.dash = b.buffer = 0;
                b.downTime = .25f;
                emit(Cue::Spin,b.p);
            }
            if (b.dashBuffer > 0 && b.canDash && b.dashWait <= 0)
            {
                b.dashBuffer = 0;
                b.dashDir = b.facing;
                b.dash = .205f;
                b.dashWait = .47f;
                b.canDash = false;
                b.spin = 0;
                b.velocity.z = b.grounded() ? 0 : std::max(0.f,b.velocity.z*.4f);
                emit(Cue::Dash,b.p);
            }
            if (b.dash > 0)
            {
                b.velocity = b.dashDir*1330 + V(0,0,b.velocity.z);
            }
            else
            {
                V change = dir*665 - b.velocity.flat();
                float accel = b.grounded() ? (dir.size() > .01f ? 4400.f : 5460.f) :
                    (b.kickTime>0 ? 380.f : (dir.size()>.01f?3090.f:2190.f));
                if (b.grounded())
                {
                    // Plant a foot for a deliberate reversal. A small tilt,
                    // airborne steering and the long slide on ice stay intact.
                    const float brake=std::clamp((-dir.dot(b.velocity)-160.f)/240.f,0.f,1.f);
                    accel+=brake*4900.f;
                    if (level.plots[b.floorId].kind==Ground::Ice) accel=dir.size()>.08f?1790.f:710.f;
                }
                b.velocity += change.unit()*std::min(change.size(),accel*Step);
            }
        }
    }
    // Lighter gravity around the apex buys time to sight the landing. A
    // released button cuts the first jump short without cutting spring launches.
    float gravity = b.dash > 0 ? 265.f : (b.velocity.z<0?2430.f:2170.f);
    if (std::abs(b.velocity.z)<147 && b.pound<=0 && b.dash<=0 && b.downTime<=0) gravity*=.72f;
    if (b.velocity.z > 50 && !in.jumpHeld && b.downTime <= 0 && b.spin <= 0 && b.hurt <= 0)
        gravity += 1540;
    decay(b.downTime);
    b.velocity.z = std::max(-1850.f,b.velocity.z-gravity*Step);
    if (onWall && b.velocity.z<0 && b.pound<=0 && b.hurt<=0 && dir.dot(b.wallNormal)<.16f)
    {
        b.sliding=true;
        b.spin=b.dash=0;
        b.velocity.z=std::max(-188.f,b.velocity.z);
        b.facing=b.wallNormal;
    }
    const V previous = b.p;
    b.p += b.velocity * Step;

    // Grounded characters can climb shallow lips. Floating pads and mushrooms
    // are one-way so the player can jump up through them from below.
    const float stepHeight = b.grounded() ? 22.f : 0.f;
    for (const Plot& plot : level.plots)
    {
        if (!plot.solid()) continue;
        if (std::max(previous.z+stepHeight,b.p.z) >= plot.p.z - .05f) continue;
        V n;
        float separation = plot.distance(b.p,time,&n);
        if (separation >= PlayerRadius || separation < -PlayerRadius) continue;
        b.p += n * (PlayerRadius - separation);
        b.velocity = b.velocity - n * std::min(b.velocity.dot(n),0.f);
    }

    if(index==Hub) stepCastle();
    int support = -1;
    float z = level.floor(previous + (b.p-previous).flat() + V(0,0,stepHeight+.1f),time,&support,14);
    b.floorId = -1;
    bool hard = false;
    if (support >= 0 && b.velocity.z <= 0 && b.p.z <= z + (grounded ? 13 : .02f))
    {
        hard = b.pound > 0;
        b.p.z = z;
        if (!grounded)
        {
            b.landTime = 0;
            b.squash = hard ? .30f : .17f;
            emit(Cue::Land,b.p,hard ? 1 : 0);
            if (hard) press(b.p);
        }
        b.pound = b.spin = 0;
        b.wallTime=b.kickTime=b.minSpinDelay=0;
        b.sliding=false;
        b.velocity.z = 0;
        b.floorId = support;
        b.canSpin = true;
        b.canDash = b.dash <= 0;
        if (level.plots[support].kind == Ground::Spring)
        {
            b.velocity.z = 1650;
            b.floorId = -1;
            b.grace = b.dash = 0;
            b.downTime = .86f;
            b.spin = .58f;
            emit(Cue::Spring,b.p);
        }
        else if (b.velocity.flat().size() > 280)
        {
            b.stepClock -= Step;
            if (b.stepClock <= 0)
            {
                b.stepClock = .145f;
                emit(Cue::StepDust,b.p);
            }
        }
    }

    if (b.p.z < WaterZ + 8)
    {
        dropParcel();
        respawn = .72f;
        emit(Cue::Fall,b.p);
    }
    for (Item& i : level.items) touch(i,hard);
}

void Game::tick(const Input& in)
{
    events.clear();
    if (won || portal>=0) return;
    time += Step;
    decay(lockNotice);
    if (race>0)
    {
        decay(race);
        if (race<=0) emit(Cue::RaceLost,beet.p,0);
    }
    for (Item& i : level.items)
    {
        if (i.timer > 0)
        {
            decay(i.timer);
            if (i.timer == 0) i.gone = false;
        }
    }
    if (respawn > 0)
    {
        decay(respawn);
        if (respawn <= 0)
        {
            resetPlayer(true);
            beet.invulnerable = 1.4f;
            emit(Cue::Reset,beet.p);
        }
        return;
    }
    move(in);
    if (boss.alive() && respawn<=0) stepBoss();
}

int Game::closestSign() const
{
    if(beet.sliding) return 6;
    for (const Item& i : level.items)
    {
        if ((i.p-beet.p).size() > 258) continue;
        if (i.type == Thing::Sign) return i.value;
        if (i.type == Thing::Switch && !i.gone) return 3;
    }
    return 0;
}

int Game::nearbyFrame() const
{
    if(index!=Hub) return -1;
    int best=-1;
    float radius=868;
    for(const Item& i : level.items)
    {
        if(i.type!=Thing::Painting) continue;
        V d=(beet.p-i.p).flat();
        float distance=d.size();
        if(d.dot(i.travel)>0 && distance<radius)
        {
            radius=distance;
            best=i.value;
        }
    }
    return best;
}

V Game::objective() const
{
    if(index==Hub)
    {
        if(!(keys&1)) return level.find(Thing::Key)->p;
        float best=1.e10f;
        V p=level.start;
        for (auto& i:level.items)
        {
            if(i.type!=Thing::Painting || !frameOpen(i.value)) continue;
            float d=(i.p-beet.p).size();
            if(d<best) { best=d; p=i.p+V(0,0,95); }
        }
        return p;
    }
    if (boss.active()) return boss.p;
    V p=level.find(Thing::Bell)->p;
    if (bellReady()) return p;
    float best=1.e10f;
    for(int k=0;k<level.blooms;k++) if(!goalMet(k))
    {
        V v=guide(k);
        float d=(v-beet.p).size();
        if(d<best) { p=v; best=d; }
    }
    return p;
}
}
