#include "PilgrimagePilot.h"
#include "Album.h"
#include "Castle.h"
#include "TouchDeck.h"
#include <string>
#include <set>
#include <cstdio>
#include <cstdlib>

using namespace garden;
#define CHECK(cond) do { if (!(cond)) { std::printf("FAIL %s line %d\n",#cond,__LINE__); std::exit(1); } } while(0)

static bool has(const Game& g,Cue c)
{
    for (auto event:g.events) if(event.cue==c) return true;
    return false;
}

static void checkControls()
{
    CHECK(stick(.07f,.06f,.145f).size()==0);
    CHECK(stick(.18f,0,.145f).x>.03f);
    CHECK(std::abs(stick(.91f,.91f,.145f).size()-1)<.0001f);
    CHECK(stick(.4f,0,.12f,true).x<stick(.4f,0,.12f).x);
    // Verify both the thumb's analog range and the release of a contact
    // between simulation samples, on phones, tablets and wide monitors.
    for(V screen: {V{800,480},V{1440,900},V{1920,1080},V{2560,1080},V{1280,960},V{3840,2160}})
    {
        TouchDeck t;
        t.fit(screen.x,screen.y);
        t.begin(0,t.home());
        CHECK(t.sample().walk.size()==0);
        t.move(0,t.home()+V(0,-58));
        const float walk=t.sample().walk.y;
        CHECK(walk>.48f && walk<.56f);
        t.move(0,t.home()+V(0,-112));
        t.begin(1,{780,430});
        t.move(1,{855,405});
        t.begin(2,t.at(t.buttons[0]));
        auto e=t.sample();
        CHECK(e.jump && e.held && e.walk.y>.99f && e.drag.x==75 && e.drag.y==-25);
        e=t.sample();
        CHECK(!e.jump && e.held && !e.drag.size());
        t.move(2,t.at(t.buttons[2]));
        e=t.sample();
        CHECK(e.held && !e.slam);
        t.end(2);
        t.begin(2,t.at(t.buttons[0]));
        t.end(2);
        e=t.sample();
        CHECK(e.jump && !e.held && e.walk.y>.99f);
        t.end(1); t.end(0);
        CHECK(!t.active() && !t.sample().walk.size());
        for(auto b:t.buttons)
        {
            const auto p=t.at(b);
            CHECK(p.x-b.radius>=-t.extraX && p.x+b.radius<=1600+t.extraX);
            CHECK(p.y-b.radius>=-t.extraY && p.y+b.radius<=900+t.extraY);
            t.begin(5,p);
            CHECK(t.down(b.key) && t.hit(b.key));
            t.end(5);
            CHECK(!t.down(b.key));
            t.sample();
        }
        t.begin(0,t.home()-V(0,107));
        V jump=t.at(t.buttons[0]);
        t.begin(1,jump);
        t.move(1,jump+V(7,0));
        e=t.sample();
        CHECK(e.jump && e.held && !e.drag.size());
        t.move(1,jump+V(91,0));
        e=t.sample();
        CHECK(e.walk.y>.99f && e.held && !e.jump && e.drag.x==72 && !e.drag.y);
        t.keepWalk();
        e=t.sample();
        CHECK(e.walk.y>.99f && !e.held && !e.jump && !e.drag.size());
        t.end(0);
        t.keepWalk();
        CHECK(t.sample().walk.size()==0 && !t.active());
        t.begin(0,{462,517});
        t.move(0,{464,260});
        CHECK(t.sample().walk.y>.98f);
        t.begin(4,{776,380});
        t.begin(7,{1056,380});
        t.move(4,{736,380});
        t.move(7,{1116,380});
        e=t.sample();
        CHECK(e.pinch==100 && !e.drag.size() && e.walk.y>.98f);
        CHECK(!t.sample().pinch);
        t.move(7,{1086,380});
        t.move(4,{756,380});
        e=t.sample();
        CHECK(e.pinch==-50 && !e.drag.size());
        t.end(4);
        t.move(7,{1070,396});
        e=t.sample();
        CHECK(e.drag.x==-16 && e.drag.y==16 && !e.pinch);
        t.begin(4,{736,380});
        t.move(4,{680,383});
        t.keepWalk();
        e=t.sample();
        CHECK(e.walk.y>.98f && !e.pinch && !e.drag.size());
        t.end(0);
    }
    std::printf("Input curves, touch targets, two-thumb aiming, pinch zoom, three fingers and rapid re-taps passed at six resolutions.\n");
}

static void checkTurn()
{
    Game g; g.load(Hub);
    for(int i=0;i<30;++i) g.tick({{1,0}});
    CHECK(g.beet.velocity.x>660);
    const float start=g.beet.p.x;
    float farthest=start;
    int ticks=0;
    while(g.beet.velocity.x>0 && ticks<24)
    {
        g.tick({{-1,0}});
        farthest=std::max(farthest,g.beet.p.x);
        ++ticks;
    }
    CHECK(ticks<=12 && farthest-start<27 && g.beet.velocity.x<=0);
    for(int i=0;i<19;++i) g.tick({{-1,0}});
    CHECK(g.beet.velocity.x<-660);
    std::printf("Full-speed reversal changed direction in %.1f ms, overrun %.1f cm.\n",ticks*Step*1000,farthest-start);

    g.load(Hub);
    g.level.plots[g.beet.floorId].kind=Ground::Ice;
    g.beet.velocity={665,0};
    for(int i=0;i<12;++i) g.tick({{-1,0}});
    CHECK(g.beet.velocity.x>465);
}

static void checkJump()
{
    float peak[3]={};
    for(int j=0;j<3;j++)
    {
        Game g; g.load(Hub);
        int spins=0;
        for(int k=0;k<220;k++)
        {
            Input in;
            in.jump=k==0 || (j==2 && (k==46 || k==64));
            in.jumpHeld=j>0;
            g.tick(in);
            if(has(g,Cue::Spin)) ++spins;
            peak[j]=std::max(peak[j],g.beet.p.z);
        }
        CHECK(spins==(j==2?1:0));
        CHECK(g.beet.grounded());
    }
    CHECK(peak[0]<peak[1]-40 && peak[1]>=189 && peak[2]>peak[1]+135);
    std::printf("Short / full / double jump apex %.1f / %.1f / %.1f cm\n",peak[0],peak[1],peak[2]);
    Game g; g.load(Hub);
    g.tick({{},true,true});
    for(int i=0;i<8;i++) g.tick({{},false,true});
    g.tick({{},true,true});
    bool queued=false;
    for(int i=0;i<9;i++) {g.tick({}); queued|=has(g,Cue::Spin);}
    CHECK(queued);
    // Leaving an edge offers a full jump for a short grace period.
    g.load(0);
    g.beet.p={0,714,0};
    for(int i=0;i<17;i++) g.tick({{0,1}});
    CHECK(!g.beet.grounded());
    g.tick({{0,1},true,true});
    CHECK(has(g,Cue::Jump) && g.beet.canSpin);
    // Queue a normal jump on descent, after the aerial jump has been spent.
    g.load(0);
    g.beet.floorId=-1; g.beet.p.z=53; g.beet.velocity.z=-559;
    g.beet.grace=0; g.beet.canSpin=false;
    g.tick({{},true,true});
    bool buffered=false;
    for(int i=0;i<16;i++){ g.tick({{},false,true}); buffered|=has(g,Cue::Jump); }
    CHECK(buffered && g.beet.velocity.z>690);

    // The last 100 ms of a dash cooldown and the final arc before landing
    // should be forgiving. Earlier presses must never fire unexpectedly.
    for(int delay : {6,18})
    {
        g.load(Hub);
        g.beet.dashWait=delay*Step;
        int dashes=0;
        for(int k=0;k<38;++k)
        {
            g.tick({{1,0},false,false,k==0});
            dashes+=has(g,Cue::Dash);
        }
        CHECK(dashes==(delay==6?1:0));
    }
    g.load(Hub);
    g.beet.floorId=-1; g.beet.p.z=21; g.beet.velocity.z=-445; g.beet.canDash=false;
    int dashes=0;
    for(int k=0;k<24;++k)
    {
        g.tick({{0,1},false,false,k==0});
        dashes+=has(g,Cue::Dash);
    }
    CHECK(dashes==1 && g.beet.velocity.y>1200);
    std::printf("Late dash before landing and cooldown expiry passed. Early dash expires.\n");
}

static void reach(Game& g, pilgrimage::Leg target,int limit=3200)
{
    pilgrimage::Pilot pilot(g,target);
    for(int k=0;k<limit;k++)
    {
        if(pilot.done(g)) return;
        g.tick(pilot.drive(g));
        if(g.respawn>0 || g.portal>=0) break;
    }
    std::printf("route failed at %.1f %.1f %.1f, target %.1f %.1f\n",
        g.beet.p.x,g.beet.p.y,g.beet.p.z,target.p.x,target.p.y);
    CHECK(false);
}
static void approach(Game& g,int wing)
{
    using namespace pilgrimage;
    if(!(g.keys&1)) { reach(g,walk(3440,0)); CHECK(g.keys&1); }
    reach(g,walk(WingX(wing),0));
    reach(g,walk(WingX(wing),Side(wing)*2860));
    CHECK(g.doors[wing]>.99);
}
static void enter(Game& g,int id,bool sealed=false)
{
    V p=g.level.find(Thing::Painting,id)->p;
    V n=g.level.find(Thing::Painting,id)->travel;
    V seat=p+n*350;
    reach(g,pilgrimage::walk(seat.x,seat.y));
    for(int k=0;k<110;k++) g.tick({(p-g.beet.p).flat().unit()});
    CHECK(g.portal==-1 && g.nearbyFrame()==id);
    bool bounce=false;
    for(int k=0;k<65 && g.portal<0;k++)
    {
        g.tick({(p-g.beet.p).flat().unit(),k==0,true});
        bounce|=has(g,Cue::Sealed);
    }
    if(sealed) { CHECK(bounce && g.portal==-1); }
    else { CHECK(g.portal==id && has(g,Cue::Portal)); }
}

static void checkAlbum()
{
    Album book;
    CHECK(!book.keys() && !book.wards());
    book.brassKey=true;
    for(int wing=0;wing<6;wing++)
    {
        int base=4*wing;
        CHECK(book.currentWing()==wing);
        CHECK(book.keys()==(1<<(wing+1))-1);
        CHECK(book.next(wing)==base);
        book.pages[base].blooms=15;
        book.pages[base+1].blooms=3;
        CHECK(!(book.wards()&(1<<wing)));
        book.pages[base+1].blooms=9;
        CHECK(!(book.wards()&(1<<wing))); // must rescue one in third stage
        book.pages[base].blooms=3;
        book.pages[base+2].blooms=1;
        CHECK(!(book.wards()&(1<<wing))); // five is too few
        CHECK(book.next(wing)==base+2); // guide back to an open course with a missing baby
        book.pages[base+2].blooms=3;
        CHECK(book.wards()&(1<<wing));
        CHECK(book.next(wing)==base+3);
        book.pages[base+3].blooms=8;
        CHECK(book.guardian(base+3));
    }
    CHECK(book.wards()==63 && book.keys()==63 && book.totalBabies()==42);
    std::printf("All 6 key and guardian chains passed.\n");
}

static void checkHub()
{
    for(int wing=0;wing<6;wing++)
    {
        Game closed; closed.load(Hub,{},0,0);
        // Miss the brass key. Stand against the locked door and try to dash.
        reach(closed,pilgrimage::walk(3180,291));
        reach(closed,pilgrimage::walk(4030,291));
        reach(closed,pilgrimage::walk(WingX(wing),0));
        for(int k=0;k<525;k++)
            closed.tick({{0,Side(wing)},k%100==75,true,k%66==0});
        CHECK(closed.keys==0 && closed.doors[wing]==0 && std::abs(closed.beet.p.y)<HallHalf);
        Game sealed; sealed.load(Hub,{},63,0);
        approach(sealed,wing);
        enter(sealed,wing*4+3,true);
        for(int j=0;j<4;j++)
        {
            Game g; g.load(Hub,{},wing?63:0,63);
            CHECK(g.level.seeds==8 && g.level.blooms==0);
            approach(g,wing);
            enter(g,wing*4+j);
        }
    }
    std::printf("All 24 castle routes, 6 locked doors and 6 sealed paintings passed.\n");
}

static void checkPaint()
{
    using namespace pilgrimage;
    Game g; g.load(Hub);
    for(auto l:{walk(1732,-1253),walk(1650,-2208),walk(786,-2215),walk(177,-2215)}) reach(g,l);
    int kicks=0;
    float steer=1;
    bool slide=false;
    for(int k=0;k<660 && g.progress.seedCount()==0;k++)
    {
        bool kick=g.beet.wallTime>0 && g.beet.kickTime<=0 && g.beet.p.z<679 &&
            ((kicks==0 && g.beet.sliding) || (kicks>0 && g.beet.velocity.z<103));
        g.tick({V{0,steer},k==0 || kick,true});
        if(has(g,Cue::Kick))
        {
            CHECK(g.beet.velocity.z>930 && g.beet.velocity.y*steer<0);
            kicks++; steer*=-1;
        }
        if(g.beet.sliding) { CHECK(g.beet.velocity.z>=-188); slide=true; }
    }
    CHECK(slide && kicks>=2 && g.progress.seedCount()==1);
    int other=(g.progress.seeds&8)?4:3;
    V ink=g.level.find(Thing::Ink,other)->p;
    reach(g,jump(ink.x,ink.y));
    CHECK(g.progress.seedCount()==2);
    for(auto l:{jump(-440,-2210),walk(-1470,-2280),walk(-1403,-1720),walk(-1710,-1000),walk(-1700,310),
                jump(-2130,330),jump(-2110,-127),jump(-2000,-638),jump(-1650,-960)}) reach(g,l);
    CHECK(g.progress.seedCount()==4);
    for(auto l:{jump(-1592,-374),walk(-1462,927),walk(-1390,1577),walk(-1560,2400),walk(-772,2376),
                spring(-302,2414),fly(355,2530)}) reach(g,l);
    CHECK(g.progress.seedCount()==6);
    for(auto l:{jump(901,2220),walk(1771,2150),jump(2180,2270),spring(2580,2280),fly(3150,2610)}) reach(g,l);
    CHECK(g.progress.seedCount()==7);
    for(auto l:{jump(2860,1940),walk(2130,1480),walk(1912,-1338),walk(1785,-2154),
                jump(2320,-2180),jump(2530,-2280),jump(3060,-2480),jump(3310,-1970)}) reach(g,l);
    CHECK(g.progress.seedCount()==8 && g.progress.seeds==255);
    std::printf("Mural canyon, %d wall kicks, 8/8 paint drops without a reset.\n",kicks);
}

int main()
{
    checkControls();
    checkTurn();
    checkJump();
    checkAlbum();
    checkHub();
    checkPaint();
    int seeds=0,flags=0;
    std::set<std::string> names,jobs;
    for(int id=0;id<CourseCount;id++)
    {
        Game g; g.load(id);
        const auto& c=g.level;
        CHECK(c.name==std::string(courseName(id)));
        names.insert(c.name);
        CHECK(c.blooms==4 && c.seeds<32 && c.find(Thing::Bell));
        CHECK(g.beet.grounded() && g.beet.hp==3);
        CHECK(g.job(Job::Boss)==(id%2?3:-1));
        seeds+=c.seeds; flags+=c.flags;
        for(const auto& goal:c.jobs) jobs.insert(goal.name);
        g.load(id,{~0u,255,255,true});
        CHECK(g.progress.flag==0 && g.progress.seedCount()==g.level.seeds);
        CHECK(g.progress.bloomCount()==4 && g.bellReady() && !g.boss.alive());
    }
    CHECK(seeds==534 && flags==63 && names.size()==24 && jobs.size()==96);
    std::printf("Campaign metadata verified. 24 names, 96 unique missions, 534 seeds, 63 checkpoints.\n");
}
