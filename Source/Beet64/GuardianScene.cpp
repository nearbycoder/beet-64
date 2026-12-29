#include "BeetScene.h"
#include "ProceduralMeshComponent.h"

namespace orchard
{
void Scene::Guardians(const garden::Game& game,Batch& fx,float t)
{
    using Phase=garden::Phase;
    const auto& guard=game.boss;
    bool active=guard.alive();
    for(auto* m:{boss,wings,bossShadow}) m->SetVisibility(active);
    if(!active) return;
    const bool dazed=guard.phase==Phase::Dazed;
    const bool hit=guard.phase==Phase::Recoil;
    const bool winding=guard.phase==Phase::Aim;
    const double f=guard.progress(),lift=guard.p.z-guard.home.z;
    double pulse=FMath::Sin(t*(winding?14.:4.));
    double height=1.+.025*pulse;
    if(winding) height-=.095*f;
    if(guard.phase==Phase::Crash) height-=.35*(1-f);
    if(dazed) height-=.19;
    P pos=Vec(guard.p);
    P scale(1+(1-height)*.59,1+(1-height)*.59,height);
    double angle=Vec(guard.facing).Rotation().Yaw;
    double lean=guard.phase==Phase::Rush?-22.:dazed?-13.:hit?28*(1-f):3*pulse;
    double sway=dazed?FMath::Sin(8*t)*11:hit?FMath::Sin(t*46)*6:2.1*pulse;
    if(hit) pos.Z+=53*FMath::Sin(f*UE_DOUBLE_PI);
    FRotator rot(lean,angle,sway);
    boss->SetRelativeTransform(FTransform(rot,pos,scale));
    FRotator extra=rot;
    extra.Yaw+=FMath::Sin(t*(winding?17.:5.))*6;
    extra.Pitch+=FMath::Sin(t*13.)*4;
    if(guard.id==8) extra.Yaw+=t*728;
    if(guard.id==0 || guard.id==9)
    {
        extra.Roll+=12*FMath::Sin(26*t);
    }
    wings->SetRelativeTransform(FTransform(extra,pos,scale));
    P ground(pos.X,pos.Y,guard.home.z+4);
    bossShadow->SetRelativeLocation(ground);
    bossShadow->SetRelativeScale3D(P((guard.major()?1:.79)*FMath::Max(.5,1.-lift*.0014)));

    if(winding || guard.phase==Phase::Rise)
    {
        P mark=Vec(guard.target)+Up(8);
        double r=(guard.major()?138.:113.)+14*FMath::Cos(t*8.);
        fx.Hoop(mark,Up(1),r,6.3,0xff3d49,32,5);
        fx.Hoop(mark+Up(2),Up(1),r*.68,2.4,0xffff9b,25,4);
        for(int j=0;j<4;j++)
        {
            double d=UE_DOUBLE_HALF_PI*j+t;
            fx.Link(mark+Ray(d,r*.72),mark+Ray(d,r*1.21),5.4,0xffe533,5);
        }
        if(winding)
        {
            for(int j=0;j<10;++j)
            {
                P bead=FMath::Lerp(ground,mark,(j+1)*.097);
                fx.Ball(bead+Up(5),P(j<f*10?8.:5.),j<f*10?0xff4532:0xffca40,6,3);
            }
        }
    }
    if(dazed)
    {
        double r=guard.major()?124:98;
        for(int j=0;j<5;++j)
        {
            double a=t*3.5+j*UE_DOUBLE_TWO_PI/5;
            P star=pos+Ray(a,r,r*1.96+15*FMath::Sin(2*a));
            Spark(fx,star,Ray(a+UE_DOUBLE_HALF_PI,25),Up(31),0xffed26);
            Spark(fx,star,Ray(a,21),Up(26),0xffffad);
        }
        fx.Hoop(ground,Up(1),r+18,7,0x69f5a0,25,6);
    }
    for(const auto& h:guard.attacks)
    {
        P v=Vec(h.p);
        if(h.speed>0)
        {
            fx.Hoop(v+Up(18),Up(1),h.radius,16,0xfe3954,56,6);
            fx.Hoop(v+Up(26),Up(1),h.radius+5,8,0xffe45b,56,5);
        }
        else
        {
            P trail=Vec(h.velocity).GetSafeNormal();
            fx.Ball(v,P(h.radius),0xfb3353,9,6);
            fx.Ball(v+Up(7),P(h.radius*.8),0xffaf25,8,5);
            fx.Link(v,v-trail*38,10,0xff7647,6);
            fx.Ball(v-trail*57,P(6),0xffec85,5,3);
        }
    }
}
}
