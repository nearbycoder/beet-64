#include "BeetScene.h"
#include "Castle.h"
#include "CastArt.h"
#include "ProceduralMeshComponent.h"

namespace orchard
{
void Scene::Reunite(const garden::Album& album)
{
    residents=album;
    for(int j=0;j<16;j++)
    {
        bool needed=false;
        for(int i=0;i<6;i++) if(album.pages[4*i+j/4].blooms&(1<<(j%4))) needed=true;
        if(!family[j] && needed)
        {
            Batch little;
            BabyModel(little,j%4);
            family[j]=Piece(little,skin);
            family[j]->SetVisibility(false);
        }
    }
}

// Each mission has its own sprout. The celebration shows exactly the ones
// brought home on this trip. Cached rooms put them away on the next visit.
void Scene::Celebration(const garden::Game& g,Batch& fx,P cam,float t,bool active)
{
    const P foot=Vec(g.beet.p), front=(cam-foot).GetSafeNormal2D();
    const P right(front.Y,-front.X,0);
    int rank=0;
    for(int j=0;j<4;j++)
    {
        // The gallery uses 16 resident slots. In a course the first four
        // hold the dancers, followed by their four contact shadows.
        Mesh*& shade=family[j+4];
        if(!active || !(g.progress.blooms&(1<<j)))
        {
            if(family[j]) family[j]->SetVisibility(false);
            if(shade) shade->SetVisibility(false);
            continue;
        }
        if(!family[j])
        {
            Batch little;
            BabyModel(little,j);
            family[j]=Piece(little,skin);
            Batch oval;
            oval.Shade(P(0),41,37,117,0x211739);
            shade=Piece(oval,shadow,false);
        }
        const int side=rank%2?1:-1;
        const double bounce=FMath::Abs(FMath::Sin(4.2*t-.71*rank));
        const double distance=rank<2?125.:222.;
        const P p=foot+right*(side*distance)-front*(rank<2?14.:42.)+Up(3+39*bounce);
        shade->SetVisibility(true);
        shade->SetRelativeLocation(P(p.X,p.Y,foot.Z+2.7));
        shade->SetRelativeScale3D(P(1.-.15*bounce));
        family[j]->SetVisibility(true);
        family[j]->SetRelativeLocationAndRotation(p,FRotator(0,(cam-p).Rotation().Yaw,side*(bounce-.4)*13));
        family[j]->SetRelativeScale3D(P(1.38,1.38,1.32+.15*bounce));
        ++rank;
    }
    if(!active) return;
    constexpr Color petals[]={0xffb61f,0xff3f6c,0x3cfaef,0xdafe38,0xfffbe5};
    for(int j=0;j<73;j++)
    {
        const double drift=FMath::Frac(j*.61803399+t*(.34+.03*(j%7)));
        const double x=(j%2?1:-1)*(82+FMath::Fmod(97.*j,369.)+19*FMath::Sin(j+t*3.));
        const P center=foot+right*x+Up(321-drift*321)-front*(24+j%13*7);
        const double angle=t*6.4+j*2.76;
        const P a=right*FMath::Sin(angle)+Up(FMath::Cos(angle));
        const P b=right*FMath::Cos(angle)-Up(FMath::Sin(angle));
        const double size=7.*FMath::Sin(drift*UE_DOUBLE_PI);
        Spark(fx,center,a*size,b*(size*1.57),petals[j%5]);
    }
}

namespace wild
{
void Bird(Batch& b,P p,double angle,double flap,double size,Color feather)
{
    P f=Ray(angle,size),r=Ray(angle+UE_DOUBLE_HALF_PI,size),z=Up(size);
    P nose=p+f*24;
    b.Face(p-r*6,p+f*19+z*8,p+r*6,feather,z,true);
    b.Face(p-r*6,p-f*24,p+r*6,feather,z,true);
    b.Face(nose+z*7,nose-f*8+z*12,nose-f*6+z*3,0xffad30,r,true);
    for(int side:{-1,1})
    {
        P v=r*side;
        P elbow=p+v*24+z*(9+flap*13);
        P tip=elbow+v*(32-flap*5)+z*(flap*18-9)-f*12;
        b.Face(p+f*14,elbow+f*9,p-f*12,feather,z,true);
        b.Face(p-f*12,elbow+f*9,elbow-f*14,feather,z,true);
        b.Face(elbow-f*14,elbow+f*9,tip,feather,z,true);
        b.Face(elbow-f*16,tip,tip-f*8,0x433864,z,true);
        b.Face(p-f*15,p-f*31+v*12,p-f*23,feather,z,true);
    }
}
void Butterfly(Batch& b,P p,double angle,double flap,Color a,Color c)
{
    P f=Ray(angle),s=Ray(angle+UE_DOUBLE_HALF_PI);
    b.Link(p-f*8,p+f*9,1.6,0x392557,4);
    for(int side:{-1,1})
    {
        P dir=s*(side*(.8-.31*flap))+Up(.3+.72*flap);
        P t=p+dir*18+f*12,q=p+dir*15-f*11,r=p+dir*10;
        b.Face(p+f*6,t,r,a,Up(1),true);
        b.Face(t,r,p+dir*20+f*3,c,Up(1),true);
        b.Face(p-f*6,r,q,a,Up(1),true);
        b.Face(p+f*6,p-f*6,r,c,Up(1),true);
        b.Face(t,t-dir*7,t-f*7,0xfffedf,Up(1),true);
    }
}
}

void Scene::Life(const garden::Game& g,Batch& fx,P cam,float t)
{
    using namespace garden;
    Batch critters;
    bool castle=g.index==Hub;
    P foot=Vec(g.beet.p);
    if(castle)
    {
        int room=0;
        float best=1.e9f;
        for(int k=0;k<WingCount;k++)
        {
            float d=(Door(k)-g.beet.p).flat().size();
            if(d<best) { best=d; room=k; }
        }
        for(int j=0;j<16;j++) if(family[j])
        {
            Mesh* m=family[j];
            int level=room*4+j/4,slot=j%4;
            bool home=best<2820 && (residents.pages[level].blooms&(1<<slot));
            m->SetVisibility(home);
            if(!home) continue;
            const auto* frame=g.level.find(Thing::Painting,level);
            P n=Vec(frame->travel);
            P side(n.Y,-n.X,0);
            double phase=2.51*j+t*2;
            P p=Vec(frame->p)+n*(149+28*FMath::Sin(phase))+side*(slot<2?-1:1)*(283+108*(slot%2));
            double dist=(foot-p).Size2D();
            double bounce=FMath::Max(0.,FMath::Sin(phase*(dist<481?3.2:1.4)));
            p.Z+=3+FMath::Square(bounce)*(dist<481?33.:12.);
            P heading=(foot-p).GetSafeNormal2D();
            double angle=heading.Rotation().Yaw;
            m->SetRelativeLocationAndRotation(p,FRotator(0,angle,7*FMath::Sin(phase)));
            m->SetRelativeScale3D(P(1.03,1.03,1.03+.07*bounce));
            if(dist<380 && bounce>.67)
                Spark(fx,p+Up(101),side*7,Up(11),0xffb82d);
        }

        if(foot.X>GateX+480)
        {
            // A stream of glowing dust catches the light in the high vault.
            for(int j=0;j<91;++j)
            {
                P p=foot+Ray(j*2.3999,310+FMath::Fmod(j*457.,1810.));
                p.X=FMath::GridSnap(p.X,211.);
                p.Y=FMath::GridSnap(p.Y,211.);
                p.Z=168+FMath::Fmod(t*18+j*113,1196.);
                p+=Ray(t*.77+j,71);
                double r=3.9*(.62+.38*FMath::Sin(t*2+j));
                Spark(fx,p,Ray(j*1.81,r),Up(r*1.3),0xffdd74);
            }
            fauna->ClearAllMeshSections();
            return;
        }
        for(int sign:{-1,1}) for(int k=0;k<27;k++)
        {
            double f=FMath::Frac(t*1.17+k*.21);
            P p=P(3020,sign*985,76)+Ray((k%9)*UE_DOUBLE_TWO_PI/9,73+86*f,123+154*f-249*f*f);
            fx.Ball(p,P(4.6,4.6,7.1),k%2?0x71e9ff:0xaafeee,5,3);
        }
    }
    bool ice=g.index>=8 && g.index<12;
    bool ember=g.index==14 || g.index==15;
    bool night=g.index==2 || g.index==6 || (g.index>17 && !castle);
    int row=0;
    for(const auto& plot:g.level.plots)
    {
        if(plot.kind!=Ground::Meadow) continue;
        P center=Vec(plot.p);
        if((center-foot).Size2D()>2830) continue;
        ++row;
        for(int j=0;j<6;j++)
        {
            int i=row*7+j;
            double a=t*.51+i*2.783;
            P p=center+Ray(a)*(Vec(plot.extent)*.73)+Up(94+47*FMath::Sin(t*1.27+i));
            if((cam-p).Size()<237 || (p-foot).Size()<187) continue;
            if(night || ember)
            {
                double r=5.6+3.4*FMath::Sin(t*3.1+i);
                fx.Ball(p,P(r),ember?0xff6222:0x75fdeb,6,3);
                Spark(fx,p,Ray(a,r*2),Up(r*2.3),0xffed72);
            }
            else if(!ice && j%2==0)
                wild::Butterfly(critters,p,a+1.57,FMath::Sin(t*18.9+i),j==0?0xff7f29:j==2?0x269cea:0xff3785,j==0?0x682545:0x592789);
        }
    }
    for(int k=0;k<3;k++)
    {
        double a=t*.122+k*2.1+g.index;
        P p=P(castle?657:3277,0,1203+k*283)+Ray(a,2851+924*k);
        if(castle && p.X>3400) continue;
        for(int j=-3;j<=3;j++)
        {
            P v=p+Ray(a,94*j,FMath::Sin(j*2.+t)*23)+Ray(a+1.57,-96*FMath::Abs(j));
            wild::Bird(critters,v,a+1.57,FMath::Sin(6.7*t+3.1*j),.76+(j%2==0?.21:0),night?0xa999ea:0xfffdeb);
        }
    }
    if(ice || ember || night)
    {
        for(int k=0;k<133;k++)
        {
            double x=FMath::Floor(foot.X/1473.)*1473;
            P p(x+FMath::Sin(k*265.3)*2640,FMath::Cos(k*753.4)*3100,0);
            double rise=FMath::Fmod(t*(ice?112.:75.)+k*457.,2180.);
            p.Z=(ice?2190-rise:rise)-40;
            p+=Ray(t*1.67+k*3.3,56);
            if((p-cam).Size()<261) continue;
            double r=ice?4.1:3.7;
            Spark(fx,p,Ray(k*8.11,r),Up(r*1.3),ice?0xe6ffff:ember?0xff8641:0xdfb1ff);
        }
    }
    critters.Upload(fauna);
}
}
