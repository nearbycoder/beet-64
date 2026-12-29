#pragma once

#include "BiomeArt.h"

// Small sculptures used both along the rim of a meadow and at landscape
// scale. The local front of a standing ornament is +X, and its foot is Z=0.
namespace orchard::biome
{
void Landmark(Landscape& land,P base,double scale,double yaw);

constexpr Color Honey=0xffbf36, Butter=0xffed9a, Linen=0xfff6da, Bark=0x753749, Oak=0xb96935;
constexpr Color Lagoon=0x159ca2, Navy=0x25234c, Vermilion=0xf24447, Snow=0xfaffff;
inline P Forward(double x) { return P(x,0,0); }
inline P Across(double y) { return P(0,y,0); }
inline FRotator Yaw(double degrees) { return FRotator(0,degrees,0); }
inline P Dial(double a,double r) { return P(0,r*FMath::Sin(a),r*FMath::Cos(a)); }

// A chunky folded leaf, usable at screen-filling size. Each side of the rib
// has a different highlight, and the back is darker than the front.
inline void Blade(Batch& b,P root,P tip,P normal,double width,double arch,Color low,Color high)
{
    P side=(normal^(tip-root)).GetSafeNormal();
    P n=((tip-root)^side).GetSafeNormal();
    P mid=(root+tip)*.5+n*arch;
    for(int s : {-1,1})
    {
        P edge=mid+side*(s*width)-n*(width*.29);
        Color shadow=Blend(low,high,s>0?.23:.06), light=Blend(low,high,s>0?1.:.75);
        b.Face(root,edge,mid,shadow,n,true);
        b.Face(tip,mid,edge,light,n,true);
    }
}

inline void Star(Batch& b,P p,double radius,Color col,int points=5,double roll=0)
{
    for(int i=0;i<2*points;i++)
    {
        auto pt=[&](int k) { return p+Dial(roll+k*UE_DOUBLE_PI/points,radius*(k%2?.47:1.)); };
        const P a=pt(i),d=pt(i+1);
        b.Face(a,d,p+Forward(radius*.31),i%2?col:Blend(col,Linen,.41),Forward(1));
        b.Face(a,d,p-Forward(radius*.24),Blend(col,Navy,.2),Forward(-1));
    }
}

inline void Gem(Batch& b,P p,P tip,double width,Color base,Color light)
{
    // Offset tops break up the silhouettes of groups of crystals.
    P shoulder=p+(tip-p)*.71;
    for(int k=0;k<6;k++)
    {
        P a=Ray(k*UE_DOUBLE_PI/3,width), d=Ray((k+1)*UE_DOUBLE_PI/3,width);
        P v=shoulder+a*.85, w=shoulder+d*.85;
        const double f=k%3==0?.38:k%3==1?.15:.0;
        b.Quad(p+a,p+d,w,v,Blend(base,light,f),Blend(base,light,f+.37),a+d);
        b.Face(v,w,tip,Blend(light,Snow,f*1.5),a+d+Up(width));
        b.Face(p,p+a,p+d,base,Up(-1));
    }
}

inline void Cluster(Batch& b,P p,double h,Color base,Color tip)
{
    Gem(b,p,p+P(.12,0,1)*h,h*.175,base,tip);
    for(int s : {-1,1})
    {
        P foot=p+Across(s*.15*h);
        Gem(b,foot,foot+P(-.117,.26*s,s>0?.61:.78)*h,h*.119,Blend(base,Navy,.16),Blend(tip,Snow,.23));
    }
}

inline void Fir(Batch& b,P p,double h,Color pine,bool frosted)
{
    b.Tube(p-Up(h*.015),p+Up(h*.42),h*.069,h*.044,Bark,7);
    for(int k=0;k<3;k++)
    {
        double radius=(.32-.065*k)*h;
        P foot=p+Up((.18+.195*k)*h), top=foot+Up(h*.43);
        Color needles=Blend(pine,0x9bffde,k*.121);
        b.Tube(foot,top,radius,0,needles,9);
        if(frosted) b.Tube(foot+Up(h*.083),top+Up(h*.041),radius*.92,0,k==2?Snow:0xd6f3ff,9);
    }
}

inline void Palm(Batch& b,P p,double h)
{
    const P elbow=p+P(.056,.06,.48)*h, top=p+P(.02,.20,.83)*h;
    b.Tube(p-Up(5),elbow,h*.079,h*.055,0x9d4b31,8);
    b.Tube(elbow,top,h*.056,h*.043,0xc4792b,8);
    for(int k=0;k<6;k++)
    {
        P a=k<3?p:elbow, d=k<3?elbow:top, center=a+(d-a)*((k%3+.5)/3);
        b.Tube(center,center+(d-a)*.067,h*(.082-k*.0055),h*(.071-k*.0055),0x773e33,8,false);
    }
    for(int j=0;j<9;j++)
    {
        double a=j*2.4;
        P end=top+Ray(a,j%2?.48:.51,j%2?-.108:.039)*h;
        P tangent=Ray(a+UE_DOUBLE_HALF_PI,h*.135);
        // A deep central fold and two V-shaped nicks in each frond.
        for(int s : {-1,1})
        {
            const Color leaf=s>0?0x1cbb63:0x10875a;
            auto rib=[&](double t){return top+(end-top)*t+Up(h*.179*FMath::Sin(UE_DOUBLE_PI*t));};
            for(int k=0;k<4;k++)
            {
                const double t=k*.25, f=t+.25;
                P edge=tangent*s-Up(h*.058);
                P a0=rib(t), a1=rib(f);
                P e0=a0+edge*(k==0?.12:k==3?.74:1.);
                P e1=a1+edge*(k==3?.015:k==2?.36:.76);
                b.Quad(a0,e0,e1,a1,leaf,Blend(leaf,0xeaff3f,.18+.118*k),Up(1));
                b.Quad(a0,e0,e1,a1,0x126246,leaf,Up(-1));
            }
        }
    }
    for(int k=0;k<3;k++) b.Ball(top+Ray(k*2.094,h*.074,-h*.035),P(h*.063),k?0x95442d:0xffbb32,7,4);
}

inline void Cactus(Batch& b,P p,double h,Color body)
{
    P crown=p+Up(.87*h);
    b.Tube(p-Up(3),crown,.131*h,.103*h,body,10);
    b.Ball(crown,P(.103*h),body,10,5);
    for(int s : {-1,1})
    {
        P elbow=p+P(0,.269*s,s<0?.35:.54)*h;
        P tip=elbow+Up(h*(s<0?.305:.23));
        b.Link(elbow-Across(.27*h*s)-Up(.066*h),elbow,h*.08,body,7);
        b.Link(elbow,tip,h*.077,body,7);
        b.Ball(elbow,P(h*.08),body,7,4);
        b.Ball(tip,P(h*.077),body,7,4);
    }
    for(int j=0;j<5;j++)
    {
        const double a=j*UE_DOUBLE_TWO_PI/5.;
        b.Tube(p+Ray(a,h*.13,h*.05),crown+Ray(a,h*.098),h*.011,h*.008,0xa6d853,5,false);
        b.Ball(crown+Ray(a,h*.069,h*.099),P(.06,.031,.045)*h,0xfe4475,6,4,Yaw(72.*j));
    }
    b.Ball(crown+Up(h*.12),P(.052*h),Honey,6,4);
}

inline void Coral(Batch& b,P p,double h,Color col)
{
    auto branch=[&](P a,P d,double w)
    {
        b.Tube(p+a*h,p+d*h,h*w*1.33,h*w,col,7,false);
        b.Ball(p+d*h,P(h*w*1.08),Blend(col,Linen,.13),7,4);
    };
    branch(P(0),P(0,.043,.50),.089);
    branch(P(0,.043,.47),P(.03,-.064,.92),.064);
    for(int s : {-1,1})
    {
        const double t=s>0?.23:.4;
        P a(.05*s,.32*s,.15+t), d(-.03,.29*s,t+.42);
        branch(P(.0,0,t),a,.068);
        branch(a,d,.057);
        branch(a,P(.08,.49*s,t+.23),.044);
        branch(P(.08,.49*s,t+.23),P(.12,.52*s,t+.38),.043);
        branch(P(0,.02,.59),P(.01,.144*s,.77),.043);
    }
}

inline void Bellflower(Batch& b,P p,double r,Color col,Color rim)
{
    // p is the attachment point. The clapper peeks out below the petal tips.
    b.Tube(p-Up(1.19*r),p-Up(.45*r),.86*r,.54*r,col,9,false);
    b.Tube(p-Up(.45*r),p,.54*r,.21*r,Blend(col,Linen,.29),9);
    b.Tube(p-Up(1.32*r),p-Up(1.16*r),r,.84*r,rim,9);
    b.Ball(p-Up(1.46*r),P(r*.268),Butter,7,4);
    for(int j=0;j<5;j++)
    {
        P a=Ray(j*1.257,r);
        b.Face(p+a-Up(r*1.27),p+Ray(j*1.257+.54,r,-r*1.27),
               p+Ray(j*1.257+.26,r*.91,-r*1.72),rim,a,true);
    }
}

inline void PaperLamp(Batch& b,P p,double r,Color col)
{
    b.Ball(p,P(1,1,1.20)*r,col,10,6);
    for(int s : {-1,1})
    {
        b.Tube(p+Up(s*r*.96),p+Up(s*r*1.21),r*.61,r*.52,Navy,9);
        b.Tube(p+Up(s*r*.90),p+Up(s*r*.99),r*.69,r*.62,Honey,9);
    }
    b.Tube(p-Up(r*1.13),p-Up(r*1.88),r*.052,r*.17,Vermilion,6);
    b.Ball(p-Up(r*1.38),P(.14*r),Honey,6,4);
}

inline void Pennant(Batch& b,P p,double h,Color col,int sign=1)
{
    P tip=p+Up(h);
    b.Tube(p,tip,h*.025,h*.017,Bark,7);
    b.Ball(tip,P(.043*h),Honey,7,4);
    P a=tip-Up(h*.07),d=a+P(.055,sign*.25,-.056)*h,e=a+P(-.026,sign*.55,-.11)*h;
    b.Quad(a,d,d-Up(.21*h),a-Up(.26*h),col,Blend(col,Linen,.22),Forward(1));
    b.Quad(a,d,d-Up(.21*h),a-Up(.26*h),col,col,Forward(-1));
    b.Face(d,d-Up(.21*h),e,col,Forward(1),true);
}

inline void Wheel(Batch& b,P p,double r,Color body,Color rim,bool gear)
{
    const P axle=Forward(1);
    b.Hoop(p,axle,.85*r,.097*r,body,24,5);
    b.Hoop(p+axle*(.058*r),axle,.87*r,.037*r,rim,24,4);
    for(int k=0;k<12;k++)
    {
        double a=k*UE_DOUBLE_PI/6;
        P v=Dial(a,r);
        if(k%2==0) b.Link(p,p+v*.84,.065*r,body,6);
        if(gear) b.Box(p+v*.945,P(.086,.123,.107)*r,body,FRotator(0,0,k*30.));
    }
    b.Tube(p-axle*(.195*r),p+axle*(.195*r),.223*r,.183*r,body,12);
    b.Ball(p+axle*(.19*r),P(.079,.145,.145)*r,rim,9,5);
}
}
