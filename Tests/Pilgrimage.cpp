// Standalone C++20 regression. Run Scripts/Pilgrimage.ps1 or compile this
// translation unit with the seven gameplay sources named in that script.
#include "PilgrimageRoutes.h"
#include <charconv>
#include <cstdio>
#include <string_view>

namespace pilgrimage
{
static void require(bool ok,const char* reason)
{
    if(!ok) throw std::runtime_error(reason);
}

static bool same(Progress a,Progress b)
{
    return a.seeds==b.seeds && a.blooms==b.blooms && a.flag==b.flag && a.cleared==b.cleared;
}

static const char* action(Move move)
{
    static constexpr const char* names[]={
        "walk","jump","spring","fly","smash","dash","hunt","climb","fight","bell"
    };
    return names[static_cast<int>(move)];
}

static void checkSpawn(const Game& g,Progress saved)
{
    V p=g.level.start;
    if(saved.flag)
    {
        const Item* flag=g.level.find(Thing::Flag,saved.flag);
        require(flag,"checkpoint missing");
        p=flag->p;
    }
    require(same(saved,g.progress),"lost progress on reset");
    require(g.beet.grounded() && (g.beet.p-p).size()<1 && g.beet.hp==3,"incorrect spawn");
    require(!saved.flag || g.beet.invulnerable>0,"no protection at checkpoint");
    require(!g.won && g.respawn==0 && g.race==0 && !g.carrying,"stale state on reset");
    require(!g.boss.active() && g.boss.attacks.empty(),"guardian still attacking on reset");
    require(g.boss.alive()==!g.goalMet(g.job(Job::Boss)),"guardian status on reset");
    for(const Item& i:g.level.items)
    {
        if(i.type==Thing::Seed)
            require(i.gone==bool(saved.seeds&(1u<<i.value)),"seed status on reset");
        if(i.type==Thing::Bloom || i.type==Thing::Switch)
            require(i.gone==g.goalMet(i.value),"mission status on reset");
    }
}

// Each save comes from a real flag event. Load it in a separate game, walk
// off a nearby edge and wait for a natural respawn. The winning run never
// resets. Try several directions because a wall or a bridge may block one.
static void checkpoint(int course,Progress saved)
{
    for(V dir:{V{0,1},V{0,-1},V{1,0},V{-1,0},V{1,1},V{1,-1},V{-1,1},V{-1,-1}})
    {
        Game g;
        g.load(course,saved);
        checkSpawn(g,saved);
        if(int slot=g.job(Job::Seeds);slot>=0)
            require(g.counts[slot]==saved.seedCount(),"seed objective lost on reload");
        for(int n=0;n<600 && !g.won && g.progress.flag==saved.flag;n++)
        {
            g.tick({dir.unit()});
            if(!heard(g,Cue::Fall)) continue;
            Progress fallen=g.progress;
            require(fallen.flag==saved.flag && g.respawn>0,"fall lost the checkpoint");
            for(int k=0;k<120 && g.respawn>0;k++) g.tick({});
            require(heard(g,Cue::Reset),"no automatic respawn");
            checkSpawn(g,fallen);
            return;
        }
    }
    throw std::runtime_error("no fall found from checkpoint");
}

// Check the underlying objective as well as the rescue bit. Race and parcel
// completion consume their state on the award tick, so use the prior input's
// state to verify that Beet had started the race or held the parcel.
static void checkRescue(const Game& g,int slot,bool racing,bool carrying)
{
    const Mission& task=g.level.jobs[slot];
    switch(task.kind)
    {
    case Job::Find:
        require((g.beet.p-task.p).flat().size()<91,"rescue out of range");
        break;
    case Job::Slam:
        require(heard(g,Cue::Press) && heard(g,Cue::Land,1),"switch without a ground pound");
        break;
    case Job::Race:
        require(racing && !g.race,"race completion without a live timer");
        break;
    case Job::Parcel:
        require(carrying && !g.carrying,"delivery without a parcel");
        break;
    case Job::Boss:
        require(g.boss.phase==Phase::Gone && heard(g,Cue::BossHit,0),"premature guardian rescue");
        break;
    default:
        require(g.counts[slot]==task.amount,"rescue count does not match mission");
        break;
    }
}

struct Result
{
    const char* name="";
    int missions=0, seeds=0, flags=0, hits=0, damage=0;
    float seconds=0;
};

static bool run(int index,int idleTicks,bool trace,Result& result)
{
    Game g;
    g.load(index);
    int step=0;
    Leg leg=walk(0,0);
    const auto& level=g.level;
    std::vector<Input> tape(idleTicks);
    std::vector<Progress> flags(level.flags);
    int rescues=0, seeds=0, hits=0, damage=0, clears=0, checkingFlag=0;
    try
    {
        require(level.blooms==4 && level.seeds>0 && level.seeds<=32,"invalid collectible counts");
        require(level.flags>0 && level.find(Thing::Bell),"missing flags or bell");
        require(g.boss.alive()==bool(index%2),"guardian setup");
        checkSpawn(g,{});
        for(const Input& in:tape) g.tick(in);
        for(Leg next:route(index))
        {
            ++step;
            leg=next;
            Pilot pilot(g,leg);
            while(!pilot.done(g))
            {
                require(!g.won,"premature bell");
                require(pilot.frames<(leg.move==Move::Fight?5400:600),"waypoint timed out");
                Input in=pilot.drive(g);
                // A hold can only continue a previous press. In particular
                // a spring launch cannot start a jump-button hold on its own.
                bool held=!tape.empty() && tape.back().jumpHeld;
                require(!(in.jump && held),"jump pressed without a release");
                in.jumpHeld=in.jump || (held && in.jumpHeld);
                require(in.dir.size()<=1.001f && in.dir.z==0,"invalid input");
                bool racing=g.race>0, carrying=g.carrying;
                tape.push_back(in);
                g.tick(in);
                for(const Event& e:g.events)
                {
                    switch(e.cue)
                    {
                    case Cue::Flag:
                        require(e.arg>0 && e.arg<=level.flags && g.progress.flag==e.arg,"invalid flag");
                        if(!flags[e.arg-1].flag) flags[e.arg-1]=g.progress;
                        break;
                    case Cue::Collect:
                        ++seeds;
                        require(e.arg==seeds,"unexpected seed count");
                        break;
                    case Cue::Bloom:
                        require(e.arg>=0 && e.arg<4 && g.goalMet(e.arg),"invalid rescue");
                        require(!(rescues&(1<<e.arg)),"duplicate rescue");
                        checkRescue(g,e.arg,racing,carrying);
                        rescues|=1<<e.arg;
                        if(trace) std::printf("       %6.2fs  rescued  %s\n",g.time,level.jobs[e.arg].name);
                        break;
                    case Cue::Hit:
                        ++damage;
                        if(trace) std::printf("       %6.2fs  hit  HP %d\n",g.time,e.arg);
                        break;
                    case Cue::BossHit:
                        ++hits;
                        require(e.arg==g.boss.full-hits,"unexpected guardian damage");
                        if(trace) std::printf("       %6.2fs  guardian HP %d\n",g.time,e.arg);
                        break;
                    case Cue::Locked:
                        throw std::runtime_error(g.boss.alive() ?
                            "bell locked by undefeated guardian" : "bell locked before enough rescues");
                    case Cue::Clear: ++clears; break;
                    default: break;
                    }
                }
                require(g.respawn==0 && !heard(g,Cue::Fall) && !heard(g,Cue::Reset),"death or fall");
                require(!heard(g,Cue::RaceLost),"time expired or parcel dropped");
            }
            if(trace)
                std::printf("  %02d   %6.2fs  %-6s  (%5.0f,%5.0f,%4.0f)  flag %d  seeds %2d  HP %d\n",
                            step,g.time,action(leg.move),g.beet.p.x,g.beet.p.y,g.beet.p.z,g.progress.flag,seeds,g.beet.hp);
        }
        require(g.won && clears==1 && g.bellReady() && g.progress.cleared && !g.progress.flag,"bell failed");
        require(rescues==15 && g.progress.blooms==15,"missed rescue");
        require(seeds==level.seeds && g.progress.seedCount()==seeds,"missed seed");
        require(!g.boss.alive() && hits==g.boss.full,"guardian not defeated");
        for(Progress saved:flags) require(saved.flag>0,"missed checkpoint");

        // Reproduce the same result on a clean game with no controller
        // feedback, using only the exact sequence of inputs we just recorded.
        Game replay;
        replay.load(index);
        for(const Input& in:tape) replay.tick(in);
        require(replay.won && same(g.progress,replay.progress) && g.time==replay.time &&
                (g.beet.p-replay.beet.p).size()<.01f,"input replay diverged");
        for(Progress saved:flags)
        {
            checkingFlag=saved.flag;
            checkpoint(index,saved);
            if(trace) std::printf("       flag %d  reload and fall passed\n",saved.flag);
        }
        checkingFlag=0;
        Game cleared;
        cleared.load(index,g.progress);
        checkSpawn(cleared,g.progress);
        require(cleared.bellReady(),"cleared game did not retain bell access");
    }
    catch(const std::exception& err)
    {
        std::printf("FAIL %02d %-21s  %s, start delay %d ticks",index+1,level.name,err.what(),idleTicks);
        if(checkingFlag) std::printf(", checkpoint %d\n",checkingFlag);
        else
        {
            std::printf(", step %d %s",step,action(leg.move));
            if(leg.move!=Move::Fight && leg.move!=Move::Bell) std::printf(" (%.0f,%.0f)",leg.p.x,leg.p.y);
            std::printf(", t %.2fs, p (%.0f,%.0f,%.0f) HP %d\n",g.time,g.beet.p.x,g.beet.p.y,g.beet.p.z,g.beet.hp);
        }
        for(const Item& item:level.items)
        {
            if(item.type==Thing::Seed && !item.gone && g.won)
                std::printf("      missing seed %d at (%.0f,%.0f,%.0f)\n",item.value,item.p.x,item.p.y,item.p.z);
            if(item.type==Thing::Flag && g.won && item.value>0 && item.value<=level.flags && !flags[item.value-1].flag)
                std::printf("      missing flag %d at (%.0f,%.0f,%.0f)\n",item.value,item.p.x,item.p.y,item.p.z);
        }
        if(g.won) for(int i=0;i<level.blooms;i++)
            if(!g.goalMet(i)) std::printf("      missing rescue %s\n",level.jobs[i].name);
        return false;
    }
    result={level.name,g.progress.bloomCount(),seeds,level.flags,hits,damage,g.time};
    return true;
}

static int number(std::string_view arg)
{
    int value=0;
    auto result=std::from_chars(arg.data(),arg.data()+arg.size(),value);
    if(result.ec!=std::errc{} || result.ptr!=arg.data()+arg.size()) return -1;
    return value;
}
}

int main(int argc,char** argv)
{
    using namespace pilgrimage;
    int course=0, delay=0;
    bool trace=false, sweep=false;
    for(int i=1;i<argc;i++)
    {
        std::string_view arg=argv[i];
        if(arg=="--trace") trace=true;
        else if(arg=="--sweep") sweep=true;
        else if(arg=="--delay" && i+1<argc) delay=number(argv[++i]);
        else
        {
            int selected=number(arg);
            course=(!course && selected>0)?selected:-1;
        }
    }
    if(course<0 || course>CourseCount || delay<0 || delay>720 || (sweep && (delay || trace)))
    {
        std::fprintf(stderr,"Usage: Pilgrimage [1-%d] [--trace] [--delay 0-720] or Pilgrimage [1-%d] --sweep\n",CourseCount,CourseCount);
        return 2;
    }
    int courses=0, missions=0, seeds=0, flags=0, guardians=0;
    for(int i=0;i<CourseCount;i++)
    {
        if(course && course!=i+1) continue;
        Result first;
        if(!run(i,delay,trace,first)) continue;
        // Sweep every possible departure tick for six seconds. This moves
        // rafts, lifts, patrols and other timed encounters relative to Beet.
        int starts=1;
        int worstDamage=first.damage;
        if(sweep)
        {
            Result extra;
            while(starts<=720 && run(i,starts,false,extra))
            {
                worstDamage=std::max(worstDamage,extra.damage);
                ++starts;
            }
            if(starts<=720) continue;
        }
        std::printf("PASS %02d %-21s  %6.2fs  %d rescues  %d seeds  %d flags  %d boss hits",
                    i+1,first.name,first.seconds,first.missions,first.seeds,first.flags,first.hits);
        if(sweep) std::printf("  %d starts  max damage %d",starts,worstDamage);
        else std::printf("  %d damage",first.damage);
        std::printf("\n");
        std::fflush(stdout);
        ++courses;
        missions+=first.missions;
        seeds+=first.seeds;
        flags+=first.flags;
        guardians+=first.hits>0;
    }
    std::printf("%d/%d courses, %d rescues, %d seeds, %d checkpoints, %d guardians\n",
                courses,course?1:CourseCount,missions,seeds,flags,guardians);
    if(course) return courses==1?0:1;
    return courses==24 && missions==96 && seeds==534 && flags==63 && guardians==12 ? 0:1;
}
