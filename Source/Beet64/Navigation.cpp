#include "BeetPawn.h"
#include "Castle.h"

int ABeetPawn::NearestWing() const
{
    if(Run.index!=garden::Hub) return -1;
    float best=1.e9f;
    int choice=-1;
    for(int i=0;i<garden::WingCount;i++)
    {
        float d=(garden::Door(i)-Run.beet.p).flat().size();
        if(d<best) { choice=i; best=d; }
    }
    return choice;
}

int ABeetPawn::BestJob() const
{
    if(Run.index==garden::Hub) return -1;
    if(Run.boss.active()) return Run.job(garden::Job::Boss);
    if(!Run.goalMet(Focus)) return Focus;
    if(Run.race>0) return Run.job(garden::Job::Race);
    if(Run.carrying) return Run.job(garden::Job::Parcel);
    if(Run.bellReady()) return -1;
    int choice=-1;
    float best=1.e9f;
    for(int j=0;j<Run.level.blooms;j++) if(!Run.goalMet(j))
    {
        float d=(Run.guide(j)-Run.beet.p).size();
        if(d<best) { choice=j; best=d; }
    }
    return choice;
}

garden::V ABeetPawn::Target() const
{
    using namespace garden;
    if(Run.index!=Hub)
    {
        int slot=BestJob();
        return slot<0 ? Run.level.find(Thing::Bell)->p : Run.guide(slot);
    }
    V p=Run.beet.p;
    if(!(Run.keys&1)) return Run.level.find(Thing::Key)->p;
    if(p.x<GateX-63) return {GateX+182,0,HallHeight};
    auto book=Book->Album();
    bool inside=FMath::Abs(p.y)>HallHalf+38;
    int wing=inside?NearestWing():book.currentWing();
    if(Destination>=0 && Destination/4==wing && inside)
        return Run.level.find(Thing::Painting,Destination)->p+V(0,0,112);
    if(inside && book.guardian(wing*4+3) && wing<book.currentWing()) return Door(wing)+V(0,-Side(wing)*320);
    if(!inside)
    {
        if(Destination>=0) wing=Destination/4;
        V door=Door(wing);
        if(FMath::Abs(p.x-door.x)>280 && FMath::Abs(p.y)>HallHalf-480) return {p.x,0,HallHeight};
        return door+V(0,Side(wing)*252);
    }
    return Run.level.find(Thing::Painting,book.next(wing))->p+V(0,0,112);
}

void ABeetPawn::Visit(int wing)
{
    if(!(Run.keys&(1<<wing))) { PlaySound(TEXT("Button"),.8f,.6f); return; }
    Run.resetPlayer(false);
    Run.beet.p=garden::Door(wing)-garden::V(0,790*garden::Side(wing));
    Run.beet.p.z=Run.level.floor(Run.beet.p+garden::V(0,0,26),0,&Run.beet.floorId);
    Destination=Book->Album().next(wing);
    Yaw=90*garden::Side(wing);
    Elevation=16;
    Run.beet.facing={0,garden::Side(wing)};
    Intro=NoteTime=0;
    Open(EPage::Play);
    Camera(0,true);
}
