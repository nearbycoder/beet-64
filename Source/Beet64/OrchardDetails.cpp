#include "OrchardDetails.h"

namespace orchard::banks
{
void Cords(Batch& b,P a,P d,double sag,double radius,Color line,int panels)
{
    for(int j=0;j<panels;j++)
        Strut(b,Arc(a,d,sag,double(j)/panels),Arc(a,d,sag,double(j+1)/panels),radius,line);
}

void Wake(Batch& b,P p,double radius,Color foam,double turn)
{
    // Broken crescents, not continuous rings like the course objectives.
    p.Z=Sea+3.7;
    for(int k=0;k<3;k++)
    {
        const double width=k==0?.071:.045, r=radius*(1+.109*(k%2));
        auto at=[&](int j,double side)
        {
            const double a=turn+k*2.06+j*(k==0?.23:.17);
            return p+Ray(a,r*(1+side*width*(1.-FMath::Abs(j-3)*.30)));
        };
        for(int j=0;j<6;j++)
            b.Quad(at(j,-1),at(j+1,-1),at(j+1,1),at(j,1),foam,0xe3ffff,Up(1));
    }
}

void Bank(Batch& b,P top,double radius,Color base,Color soil,Color grass)
{
    // Low agricultural banks slope all the way down into the lagoon. The rim
    // is intentionally different from the overhanging lip of a playable lawn.
    const double depth=top.Z-Sea;
    const Color foot=Blend(base,0x192945,.47);
    constexpr int count=15;
    auto pt=[&](int i,double scale,double below)
    {
        const double a=i*UE_DOUBLE_TWO_PI/count;
        return top+Ray(a,radius*scale*(1+.037*FMath::Sin(a*5)+.019*FMath::Cos(a*3)),-below);
    };
    for(int i=0;i<count;i++)
    {
        P v=Ray(i*UE_DOUBLE_TWO_PI/count);
        const double lip=FMath::Min(depth*.16,61.);
        auto band=[&](double r0,double z0,double r1,double z1,Color low,Color high)
        {
            b.Quad(pt(i,r0,z0),pt(i+1,r0,z0),pt(i+1,r1,z1),pt(i,r1,z1),low,high,v,64);
        };
        band(1.26,depth+39,1.065,lip,foot,Blend(base,soil,i%4*.09));
        band(1.065,lip,1.,0,Blend(grass,base,.51),grass);
        b.Face(top,pt(i,1,0),pt(i+1,1,0),grass,Up(1));
        if(i%3==1)
        {
            P stone=pt(i,1.214,depth-7);
            Boulder(b,stone,P(.122,.137,.103)*radius,Blend(base,soil,.48),i*37.);
            Boulder(b,stone+Ray(i*UE_DOUBLE_TWO_PI/count+1.36,radius*.142,-13),
                    P(.076,.093,.064)*radius,soil,i*21.);
        }
    }
    Wake(b,top,1.28*radius,0x92e9e1,radius*.09);
}

void Rosette(Batch& b,P p,double h,double turn,Color dark,Color light,int leaves)
{
    for(int j=0;j<leaves;j++)
    {
        const double a=turn+j*2.4;
        P tip=p+Ray(a,j%2?.91:.54,j%2?.44:1.-.08*(j%3))*h;
        Blade(b,p,tip,Up(1),h*(j%2?.262:.21),.23*h,dark,Blend(light,Linen,(j%3)*.07));
    }
}

namespace
{
double Gap(P p,P a,P d)
{
    P v=d-a;
    v.Z=0;
    const double t=FMath::Clamp(((p-a)|v)/FMath::Max(1.,v.SizeSquared()),0.,1.);
    return (p-a-v*t).Size2D();
}

bool CanPlant(const garden::Course& c,const garden::Plot& lawn,P p,const TArray<P>& props)
{
    if((Vec(c.start)-p).Size2D()<212) return false;
    for(const auto& item : c.items)
    {
        const P q=Vec(item.p),v=Vec(item.travel);
        if(FMath::Abs(p.Z-q.Z)>278+FMath::Abs(v.Z)) continue;
        const double radius=item.type==garden::Thing::Bell?241:item.type==garden::Thing::Seed?106:146;
        if(Gap(p,q-v,q+v)<radius) return false;
    }
    for(const auto& job : c.jobs)
        if(FMath::Abs(job.p.z-p.Z)<253 && (Vec(job.p)-p).Size2D()<144) return false;
    for(P q : props) if((p-q).Size2D()<55) return false;
    for(const auto& other : c.plots)
    {
        if(&lawn==&other) continue;
        const double drift=Vec(other.travel).Size2D();
        const double distance=other.distance({float(p.X),float(p.Y)},0)-drift;
        if(distance<118) return false;
        if(distance<563 && Gap(p,Vec(lawn.p),Vec(other.p))<148+drift*.56) return false;
    }
    return true;
}
} // namespace

void Margins(Landscape& land,const garden::Course& course)
{
    Batch patches[3];
    for(int j=0;j<3;j++)
    {
        if(land.index<4) GardenPatch(patches[j],land.index,j);
        else BeachPatch(patches[j],land.index,j);
    }
    const int oldVertices=land.detail.pos.Num();
    int bed=0,placed=0;
    for(const auto& lawn : course.plots)
    {
        if(lawn.kind!=garden::Ground::Meadow) continue;
        // A boss needs the entire arena, including the corners.
        bool arena=false;
        for(const auto& job : course.jobs)
            if(job.kind==garden::Job::Boss && lawn.distance(job.p,0)<0) arena=true;
        if(arena) continue;
        const P center=Vec(lawn.p);
        const double x=lawn.extent.x,y=lawn.extent.y;
        TArray<P> props;
        // Reserve space for existing fences, pots, tree trunks and ornaments.
        // Only the vertices around knee height matter, not foliage overhead.
        for(int k=0;k<oldVertices;k++)
        {
            const P p=land.detail.pos[k];
            if(p.Z>center.Z+45 && p.Z<center.Z+111 &&
               FMath::Abs(p.X-center.X)<x+36 && FMath::Abs(p.Y-center.Y)<y+36)
                props.Add(p);
        }
        const int count=FMath::RoundToInt((x+y)/59.);
        const bool through=FMath::Abs(center.Y)<237;
        for(int i=0;i<count;i++)
        {
            double a=(i+.31*bed+.136*(i%3))*UE_DOUBLE_TWO_PI/count;
            const P dir=Ray(a)*P(x,y,0);
            // Follow rounded corners as well as the straight stretches.
            double lo=0,hi=1.1;
            const double inset=87+16*FMath::Sin(i*5.7+bed);
            for(int j=0;j<8;j++)
            {
                double f=(lo+hi)*.5;
                P q=center+dir*f;
                if(lawn.distance({float(q.X),float(q.Y)},0)<-inset) lo=f;
                else hi=f;
            }
            P p=center+dir*lo;
            if(through && FMath::Abs(p.Y-center.Y)<207) continue;
            if(!CanPlant(course,lawn,p,props)) continue;
            double scale=.79+.16*FMath::Cos(i*8.17+bed);
            land.detail.Add(patches[(i+bed)%3],p,Yaw(FMath::RadiansToDegrees(a)+180),scale);
            props.Add(p);
            // Reserve part of the triangle budget for each bank's large set pieces.
            if(++placed>=51) return;
        }
        ++bed;
    }
}
} // namespace orchard::banks

namespace orchard
{
void OrchardDetails(Landscape& land,const garden::Course& course)
{
    if(land.index<0 || land.index>7) return;
    if(land.index<4) banks::Inland(land);
    else banks::Coast(land);
    banks::Margins(land,course);
}
}
