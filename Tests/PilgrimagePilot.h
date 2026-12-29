#pragma once
#include "Garden.h"
#include <stdexcept>

// A route specifies intentions in course coordinates. Only the simulation
// decides where Beet lands and what is collected. The pilot sees a const Game.
namespace pilgrimage
{
using namespace garden;

enum class Move { Walk, Jump, Spring, Fly, Smash, Dash, Hunt, Climb, Fight, Bell };

struct Leg
{
    Move move;
    V p;
};

inline Leg walk(float x,float y)   { return {Move::Walk,{x,y}}; }
inline Leg jump(float x,float y)   { return {Move::Jump,{x,y}}; }
inline Leg spring(float x,float y) { return {Move::Spring,{x,y}}; }
inline Leg fly(float x,float y)    { return {Move::Fly,{x,y}}; }
inline Leg smash(float x,float y)  { return {Move::Smash,{x,y}}; }
inline Leg dash(float x,float y)   { return {Move::Dash,{x,y}}; }
inline Leg hunt(float x,float y)   { return {Move::Hunt,{x,y}}; }
inline Leg climb(float x,float y)  { return {Move::Climb,{x,y}}; }
inline Leg fight()                 { return {Move::Fight,{}}; }
inline Leg bell()                  { return {Move::Bell,{}}; }

inline bool heard(const Game& g,Cue cue,int arg=-1)
{
    for(const Event& e:g.events) if(e.cue==cue && (arg<0 || arg==e.arg)) return true;
    return false;
}

inline V steer(V delta)
{
    delta=delta.flat();
    return delta.unit()*std::min(1.f,delta.size()/85.f);
}

// Stay clear of charges and landings. Jump over the last volley, then close
// the distance for a stomp or dash during the guardian's dazed window.
inline Input fightGuardian(const Game& g)
{
    const Boss& boss=g.boss;
    const Player& b=g.beet;
    auto away=[&](V from){ return boss.home+V(from.x<boss.home.x?410.f:-410.f,0); };
    V goal=away(boss.p);
    float distance=(boss.p-b.p).flat().size();
    Input in;
    bool leap=false;
    switch(boss.phase)
    {
    case Phase::Rush:
        goal=boss.target;
        leap=true;
        break;
    case Phase::Rise:
        // On a central quake stay on this side of the arena. Crossing
        // under the descending guardian risks a hit before the shockwave.
        goal=(boss.target-boss.home).size()<1 ?
             boss.home+V(b.p.x<boss.home.x?-410.f:410.f,0) : away(boss.target);
        leap=boss.timer<.17f;
        break;
    case Phase::Crash:
        goal=boss.p;
        leap=true;
        break;
    case Phase::Shoot:
        if(boss.timer<distance/665.f+.16f) goal=boss.p;
        leap=boss.timer<1.18f;
        break;
    case Phase::Dazed:
        goal=boss.p;
        in.pound=!b.grounded() && b.pound<=0 && distance<92;
        in.dash=b.grounded() && distance<280 && b.dashWait<=0;
        break;
    default: break;
    }
    in.dir=steer(goal-b.p);
    if(leap)
    {
        in.jump=b.grounded() || (b.canSpin && b.velocity.z<25);
        in.jumpHeld=in.jump || b.velocity.z>70;
    }
    return in;
}

struct Pilot
{
    Leg leg;
    const Item* item=nullptr;
    const Plot* pad=nullptr;
    int frames=0, launched=-1, kicks=0;
    float side=1;

    Pilot(const Game& g,Leg next) : leg(next)
    {
        // Pads and patrols are named by their authored center, so motion is
        // tracked on every tick without depending on insertion order.
        for(const Plot& p:g.level.plots)
            if((p.p-leg.p).flat().size()<1 && (p.rate>0 || p.kind==Ground::Wall)) pad=&p;
        if(leg.move==Move::Bell) item=g.level.find(Thing::Bell);
        if(leg.move==Move::Hunt || leg.move==Move::Dash)
        {
            for(const Item& i:g.level.items)
            {
                bool match=leg.move==Move::Dash ? i.type==Thing::Target :
                           (i.type==Thing::Bee || i.type==Thing::Bug);
                if(match && (i.p-leg.p).flat().size()<1) item=&i;
            }
        }
        if(!item && (leg.move==Move::Hunt || leg.move==Move::Dash || leg.move==Move::Bell))
            throw std::runtime_error("route target missing");
        if(leg.move==Move::Climb && (!pad || pad->kind!=Ground::Wall))
            throw std::runtime_error("wall missing");
        if(leg.move==Move::Fight && !g.boss.alive())
            throw std::runtime_error("expected a live guardian");
    }

    V target(const Game& g) const
    {
        if(item) return item->at(g.time+(leg.move==Move::Hunt?.16f:0));
        if(pad) return pad->at(g.time+(g.beet.grounded()?.02f:.12f));
        return leg.p;
    }

    bool done(const Game& g) const
    {
        const Player& b=g.beet;
        bool arrived=b.grounded() && (target(g)-b.p).flat().size()<34;
        switch(leg.move)
        {
        case Move::Bell: return g.won;
        case Move::Fight: return !g.boss.alive();
        case Move::Spring: return frames>0 && heard(g,Cue::Spring);
        case Move::Smash: return launched>=0 && b.grounded() && heard(g,Cue::Land,1);
        case Move::Dash: case Move::Hunt: return item->gone;
        case Move::Climb: return kicks>0 && arrived && std::abs(b.p.z-pad->p.z)<1;
        default: return arrived;
        }
    }

    Input drive(const Game& g)
    {
        const Player& b=g.beet;
        V delta=(target(g)-b.p).flat();
        float dist=delta.size();
        int t=frames++;
        Input in;
        in.dir=steer(delta);
        switch(leg.move)
        {
        case Move::Jump: case Move::Spring: case Move::Fly:
        {
            // Hold the first jump and tap again near its apex. A spring
            // supplies the initial impulse for a much longer flight.
            bool flying=leg.move==Move::Fly;
            if(launched<0 && !flying && b.grounded() && b.hurt<=0 && b.dash<=0)
            {
                launched=t;
                in.jump=true;
            }
            int age=flying?t:t-launched;
            int spin=flying?94:49;
            if(age==spin && !b.grounded() && (!flying || dist>205)) in.jump=true;
            in.jumpHeld=in.jump || (age!=spin-1 && b.velocity.z>50);
            // Only boost the long gaps. A late dash at a nearby approaching
            // raft can carry Beet all the way off the far side before landing.
            if(age==97 && dist>445 && !b.grounded()) in.dash=true;
            break;
        }
        case Move::Smash: case Move::Hunt:
            // Hop over a crate or moving opponent before pounding.
            if(b.grounded() && b.hurt<=0 && b.dash<=0 && dist<(leg.move==Move::Hunt?265:116))
            {
                in.jump=true;
                launched=t;
            }
            in.jumpHeld=in.jump || b.velocity.z>50;
            in.pound=!b.grounded() && b.pound<=0 && dist<34;
            break;
        case Move::Dash:
            in.dash=dist<284 && b.grounded() && b.dashWait<=0;
            break;
        case Move::Climb:
            if(heard(g,Cue::Kick)) { side=-side; ++kicks; }
            if(b.p.z<pad->p.z)
            {
                in.dir={0,side};
                in.jump=t==0 || (b.wallTime>0 && b.kickTime<=0 && b.velocity.z<95);
                in.jumpHeld=in.jump || b.velocity.z>145;
            }
            break;
        case Move::Fight: return fightGuardian(g);
        default: break;
        }
        return in;
    }
};
}
