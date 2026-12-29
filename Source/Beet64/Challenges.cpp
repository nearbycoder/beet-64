#include "Garden.h"

namespace garden
{
int Game::job(Job type) const
{
    for(int i=0;i<level.blooms;i++) if(level.jobs[i].kind==type) return i;
    return -1;
}

bool Game::goalMet(int slot) const
{
    return slot<0 || slot>=level.blooms || (progress.blooms & (1<<slot));
}

bool Game::bellReady() const
{
    return progress.bloomCount()>=2 && !boss.alive();
}

void Game::award(int slot)
{
    if(goalMet(slot)) return;
    const auto& task=level.jobs[slot];
    progress.blooms|=(1<<slot);
    if(task.kind==Job::Race) race=0;
    if(task.kind==Job::Parcel) carrying=false;
    for(auto& i:level.items)
        if((i.type==Thing::Bloom || i.type==Thing::Switch) && i.value==slot) i.gone=true;
    beet.hp=3;
    emit(Cue::Bloom,beet.p+V(0,0,104),slot);
}

void Game::credit(Job type,V p)
{
    int slot=job(type);
    if(goalMet(slot)) return;
    int& n=counts[slot];
    n=type==Job::Seeds ? progress.seedCount() : n+1;
    if(n>=level.jobs[slot].amount) award(slot);
    else if(type!=Job::Seeds) emit(Cue::Challenge,p,slot);
}

void Game::dropParcel()
{
    if(!carrying) return;
    carrying=false;
    for(auto& i:level.items) if(i.type==Thing::Parcel) i.gone=false;
    emit(Cue::RaceLost,beet.p,1);
}

V Game::guide(int slot) const
{
    const Mission& m=level.jobs[slot];
    if(m.kind==Job::Boss) return boss.p;
    if(m.kind==Job::Parcel && carrying) return m.p;
    if(m.kind==Job::Race && race>0) return m.p;
    float best=1.e10f;
    V target=m.p;
    for(const auto& i:level.items)
    {
        if(i.gone) continue;
        const auto t=i.type;
        bool relevant=false;
        switch(m.kind)
        {
        case Job::Lights: relevant=t==Thing::Lamp; break;
        case Job::Plates: relevant=t==Thing::Plate; break;
        case Job::Rings: relevant=t==Thing::Ring; break;
        case Job::Crates: relevant=t==Thing::Crate; break;
        case Job::Seeds: relevant=t==Thing::Seed; break;
        case Job::Dash: relevant=t==Thing::Target; break;
        case Job::Hunt: relevant=t==Thing::Bee || t==Thing::Bug; break;
        case Job::Race: relevant=t==Thing::StartGate; break;
        case Job::Parcel: relevant=t==Thing::Parcel; break;
        default: break;
        }
        if(!relevant) continue;
        V p=i.at(time);
        float dist=(beet.p-p).size();
        if(dist<best) { target=p; best=dist; }
    }
    return target;
}
}
