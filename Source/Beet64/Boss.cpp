#include "Garden.h"

namespace garden
{
void Boss::enter(Phase state,float seconds)
{
    phase=state;
    timer=duration=seconds;
    origin=p;
}

namespace
{
enum class Attack { Dive, Charge, Quake, Fan, Spiral, Burst };
using A=Attack;
constexpr Attack patterns[12][4]={
    {A::Charge,A::Fan,A::Dive,A::Charge},
    {A::Quake,A::Charge,A::Quake,A::Burst},
    {A::Charge,A::Burst,A::Fan,A::Charge},
    {A::Spiral,A::Dive,A::Burst,A::Quake},
    {A::Fan,A::Quake,A::Fan,A::Dive},
    {A::Charge,A::Dive,A::Quake,A::Charge},
    {A::Burst,A::Charge,A::Spiral,A::Fan},
    {A::Dive,A::Fan,A::Quake,A::Spiral},
    {A::Spiral,A::Burst,A::Charge,A::Dive},
    {A::Dive,A::Dive,A::Spiral,A::Charge},
    {A::Fan,A::Spiral,A::Burst,A::Quake},
    {A::Quake,A::Spiral,A::Dive,A::Burst}
};

V clampRing(V p,V center,float r)
{
    V off=(p-center).flat();
    return center+off.unit()*std::min(off.size(),r);
}
}

void Game::stepBoss()
{
    Boss& b=boss;
    if(!b.alive() || won || respawn>0) return;
    V pos=beet.p;
    V relative=pos-b.home;
    float radius=b.major()?108:83;
    bool furious=b.health<=2 && b.major();
    float distance=relative.flat().size();
    if(b.phase==Phase::Idle)
    {
        if(distance>799 || std::abs(relative.z)>245) return;
        emit(Cue::BossWake,b.p,b.id);
        b.enter(Phase::Aim,1.42f);
    }
    if(distance>1420 || relative.z < -253)
    {
        b.p=b.home;
        b.attacks.clear();
        b.enter(Phase::Idle,0);
        return;
    }

    auto aim=[&](){
        V u=(pos-b.p).flat();
        if(u.size()>3) b.facing=u.unit();
    };
    auto dizzy=[&](){
        b.enter(Phase::Dazed,b.major()?2.77f:3.24f);
        emit(Cue::Stun,b.p);
    };
    auto shot=[&](float angle,float speed,float r){
        b.attacks.push_back({b.p+V(0,0,52),V{std::cos(angle),std::sin(angle)}*speed,r,0,3.62f});
    };
    auto ring=[&](float speed){
        b.attacks.push_back({b.p,{},radius,speed,2.15f});
        emit(Cue::Fire,b.p,1);
    };
    Attack pattern=patterns[b.id][b.cycle%4];
    float old=b.timer;
    b.timer=std::max(0.f,b.timer-Step);
    switch(b.phase)
    {
    case Phase::Aim:
        if(b.timer>.24f || old==b.duration)
        {
            aim();
            b.target=clampRing(pos,b.home,575);
            if(pattern==Attack::Charge) b.target=clampRing(pos+b.facing*225,b.home,618);
            if(pattern==Attack::Quake) b.target=b.home;
        }
        if(b.timer<=0)
        {
            switch(pattern)
            {
            case Attack::Dive: case Attack::Quake:
                b.enter(Phase::Rise,pattern==Attack::Dive?.95f:.72f);
                break;
            case Attack::Charge:
                b.enter(Phase::Rush,.24f+(b.target-b.p).size()/(furious?1950.f:1560.f));
                emit(Cue::Fire,b.p,0);
                break;
            default:
                b.enter(Phase::Shoot,pattern==Attack::Spiral?1.62f:1.26f);
                break;
            }
        }
        break;
    case Phase::Rush:
        b.p=b.origin+(b.target-b.origin)*b.progress();
        if(b.timer<=0)
        {
            if(furious) ring(476);
            dizzy();
        }
        break;
    case Phase::Rise:
    {
        const float t=b.progress();
        b.p=b.origin+(b.target-b.origin)*t+V(0,0,4*t*(1-t)*346);
        if(b.timer<=0)
        {
            b.p=b.target;
            ring(pattern==Attack::Dive?533.f:649.f);
            b.enter(Phase::Crash,.61f);
        }
        break;
    }
    case Phase::Crash:
        if(b.timer<=0)
        {
            if(furious || pattern==Attack::Quake) ring(481);
            dizzy();
        }
        break;
    case Phase::Shoot:
    {
        aim();
        float interval=pattern==Attack::Spiral?.132f:.52f;
        if(old==b.duration || int(old/interval)!=int(b.timer/interval))
        {
            emit(Cue::Fire,b.p,2);
            float angle=std::atan2(b.facing.y,b.facing.x);
            float speed=(furious?550.f:448.f)+b.id*7.f;
            if(pattern==Attack::Fan)
            {
                for(int j=-2;j<=2;j++) shot(angle+j*.324f,speed,24);
            }
            else if(pattern==Attack::Burst)
            {
                int n=b.major()?12:9;
                for(int j=0;j<n;j++) shot(j*2*Pi/n+b.timer,speed,27);
            }
            else
            {
                for(int j=0;j<3;j++) shot(j*2*Pi/3+6.12f*b.progress(),speed,23);
            }
        }
        if(b.timer<=0) dizzy();
        break;
    }
    case Phase::Dazed:
    case Phase::Recoil:
        if(b.timer<=0)
        {
            ++b.cycle;
            b.enter(Phase::Aim,furious?.83f:1.18f);
            aim();
        }
        break;
    default: break;
    }

    for(auto& h:b.attacks)
    {
        h.p+=h.velocity*Step;
        h.radius+=h.speed*Step;
        h.ttl-=Step;
        float d=(pos-h.p).flat().size();
        if(h.speed>0)
        {
            if(std::abs(d-h.radius)<31 && relative.z>=-10 && relative.z<52) hurt(h.p);
        }
        else if(d<h.radius+28 && relative.z<89 && relative.z>=-24) hurt(h.p);
    }
    std::erase_if(b.attacks,[&](const Hazard& h){return h.ttl<=0 || (h.p-b.home).size()>1310;});
    V diff=beet.p-b.p;
    float dist=diff.flat().size();
    if (dist>radius+42 || diff.z>radius*1.57f || diff.z<-81) return;
    if (b.phase==Phase::Dazed)
    {
        bool stomp=beet.velocity.z<-49 && diff.z>=32;
        if(beet.dash<=0 && beet.pound<=0 && !stomp) return;
        --b.health;
        b.attacks.clear();
        b.enter(b.health ? Phase::Recoil:Phase::Gone,.64f);
        beet.velocity=diff.flat().unit()*533+V(0,0,692);
        beet.floorId=-1;
        beet.dash=beet.pound=0;
        beet.invulnerable=.88f;
        beet.canDash=beet.canSpin=true;
        emit(Cue::BossHit,b.p,b.health);
        if(!b.health) award(job(Job::Boss));
    }
    else if(b.phase!=Phase::Recoil && b.phase!=Phase::Aim && dist<radius+17) hurt(b.p);
    else if(b.phase==Phase::Aim && dist<radius*.82f) beet.p+=diff.flat().unit()*(radius*.82f-dist);
}
}
