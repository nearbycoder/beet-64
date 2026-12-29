#include "AlpineDetails.h"

namespace orchard::alpine
{
void Carve(Batch& b,const Bend* vertices,int count,P side,Color base,Color tip,int facets)
{
    const int start=b.pos.Num();
    for(int j=0;j<count;j++)
    {
        const P direction=(vertices[FMath::Min(j+1,count-1)].p-vertices[FMath::Max(j-1,0)].p).GetSafeNormal();
        const P a=(side^direction).GetSafeNormal(),d=direction^a;
        const Color dye=Blend(base,tip,double(j)/(count-1));
        const P p=vertices[j].p;
        for(int k=0;k<facets;k++)
        {
            const double angle=k*UE_DOUBLE_TWO_PI/facets;
            const P n=a*FMath::Cos(angle)+d*FMath::Sin(angle);
            b.Vertex(p+n*vertices[j].radius,n,dye);
        }
        for(int k=0;k<facets;k++)
        {
            const int u=start+j*facets+k,v=start+j*facets+(k+1)%facets;
            if(j)
            {
                b.Triangle(u-facets,v-facets,v);
                b.Triangle(u-facets,v,u);
            }
        }
    }
    // Caps need distinct flat normals. Append them last so the side rings
    // stay contiguous, including the two ends of the bend.
    for(int j : {0,count-1})
    {
        if(vertices[j].radius<=0) continue;
        const P p=vertices[j].p,out=p-vertices[j==0?1:j-1].p;
        for(int k=0;k<facets;k++)
        {
            const int u=start+j*facets+k,v=start+j*facets+(k+1)%facets;
            b.Face(p,b.pos[u],b.pos[v],j==0?base:tip,out);
        }
    }
}

void Ledge(Batch& b,P p,double depth,double width,double yaw,Color wall,Color cap,Color band)
{
    // A narrow shelf cut through a fluted rock face. Reuse exactly the
    // same slightly uneven outline for the different layers of the rock.
    constexpr int sides=14;
    const P x=Yaw(yaw).RotateVector(Forward(depth)),y=Yaw(yaw).RotateVector(Across(width));
    const double height=p.Z-garden::WaterZ+66;
    const double z[]={-height,-height*.43,-height*.43+17,-58,-33,-30,0};
    const double r[]={1.12,.98,1.01,.94,1.016,1.024,1.};
    const Color paint[]={Blend(wall,Navy,.33),band,wall,Blend(wall,Navy,.36),band,cap};
    const int center=b.Vertex(p,Up(1),cap);
    for(int i=0;i<sides;i++)
    {
        const double a=i*UE_DOUBLE_TWO_PI/sides;
        const double f=1.+.037*FMath::Sin(i*4.381);
        b.Vertex(p+(x*FMath::Cos(a)+y*FMath::Sin(a))*f,Up(1),Blend(cap,Linen,.12));
    }
    for(int i=0;i<sides;i++)
    {
        const int left=center+1+i,right=center+1+(i+1)%sides;
        b.Triangle(center,left,right);
        P u=b.pos[left]-p,v=b.pos[right]-p;
        for(int j=0;j<6;j++)
        {
            const Color c=paint[j];
            b.Quad(p+u*r[j]+Up(z[j]),p+v*r[j]+Up(z[j]),p+v*r[j+1]+Up(z[j+1]),
                   p+u*r[j+1]+Up(z[j+1]),Blend(c,Navy,j==5?.11:.19),c,u+v);
        }
        if(i%3==1)
        {
            P out=(u+v)*.46;
            b.Ball(p+out-Up(height*.64),P(79,91,height*.27),Blend(wall,band,.19),6,4,Yaw(yaw+27*i),true);
        }
    }
}

void Window(Batch& b,P p,double w,double h,Color trim,Color glass)
{
    b.Box(p,P(6,w,h),trim);
    b.Box(p+Forward(7),P(3,w*.80,h*.85),glass);
    b.Box(p+Forward(11),P(3,w*.08,h*.91),trim);
    b.Box(p+P(11,0,h*.17),P(3,w*.84,h*.058),trim);
    b.Box(p-Up(h),P(13,w*1.16,h*.085),trim);
}

void Swag(Batch& b,P a,P d,double drop,Color line,Color first,Color second,int flags)
{
    auto at=[&](double t){return a+(d-a)*t-Up(4*t*(1-t)*drop);};
    const double length=(d-a).Size()/flags;
    for(int i=0;i<flags;i++)
    {
        b.Tube(at(double(i)/flags),at((i+1.)/flags),3,3,line,5,false);
        P l=at((i+.13)/flags),r=at((i+.87)/flags);
        P fold=(l+r)*.5+Forward(length*.08),tip=fold+P(.11,.08,-.86)*length;
        const Color c=i%3==0?Linen:i%3==1?first:second;
        b.Face(l,fold,tip,c,Forward(1),true);
        b.Face(fold,r,tip,Blend(c,Linen,.26),Forward(1),true);
    }
}

Rims::Rims(Landscape& scenery,const garden::Course& level) : land(scenery),course(level)
{
    // The existing soft footprints include the bases of the slalom flags,
    // mine carts and other corner sculptures. Keep their full outlines clear.
    for(P p : land.soft.pos) taken.Add({p,21});
}

static double DistanceToLine(P point,P a,P d)
{
    P v=d-a;
    v.Z=0;
    const double t=FMath::Clamp(((point-a)|v)/FMath::Max(1.,v.SizeSquared()),0.,1.);
    return (point-a-v*t).Size2D();
}

bool Rims::Plant(const Batch& model,double x,double y,double angle,double scale,double radius)
{
    const double r=radius*scale;
    const garden::V xy{float(x),float(y)};
    for(const auto& lawn : course.plots)
    {
        if(lawn.kind!=garden::Ground::Meadow || lawn.rate!=0 || lawn.distance(xy,0)>-r-24) continue;
        const P p(x,y,lawn.p.z);
        if((p-Vec(course.start)).Size2D()<188+r) return false;
        for(const auto& job : course.jobs)
            if(job.kind==garden::Job::Boss && lawn.distance(job.p,0)<0) return false;
        for(const auto& spot : taken)
            if(FMath::Abs(p.Z-spot.p.Z)<114 && (p-spot.p).Size2D()<r+spot.radius+7) return false;
        for(const auto& item : course.items)
        {
            const P pos=Vec(item.p),travel=Vec(item.travel);
            if(FMath::Abs(p.Z-pos.Z)>310+FMath::Abs(travel.Z)) continue;
            const double gap=item.type==garden::Thing::Seed?56:item.type==garden::Thing::Bell?195:108;
            if(DistanceToLine(p,pos-travel,pos+travel)<r+gap) return false;
        }
        for(const auto& plot : course.plots)
        {
            if(&plot==&lawn) continue;
            const P q=Vec(plot.p),move=Vec(plot.travel);
            const double gap=plot.distance(xy,0)-move.Size2D();
            if(gap<r+81 && q.Z>p.Z-124) return false;
            if(gap>705) continue;
            if(DistanceToLine(p,Vec(lawn.p),q)<r+117 ||
               DistanceToLine(p,Vec(lawn.p),q+move)<r+117 ||
               DistanceToLine(p,Vec(lawn.p),q-move)<r+117) return false;
        }
        Set(land.detail,model,p,angle,scale);
        land.soft.Shade(p+Up(1.23),r*.94,r*.82,71);
        taken.Add({p,r});
        return true;
    }
    return false;
}

void Rims::Scatter(const Batch& a,const Batch& b,double radius)
{
    int i=land.index;
    for(const auto& plot : course.plots)
    {
        if(plot.kind!=garden::Ground::Meadow || plot.extent.x>870) continue;
        int count=0;
        for(int k=0;k<21 && count<6;k++,i++)
        {
            const double angle=i*2.40;
            const double scale=.73+.094*(i%5);
            const P n=Ray(angle),c=Vec(plot.p);
            const double r=plot.corner-radius*scale-31.-(i%2)*17;
            const P p=c+P((n.X>0?1:-1)*(plot.extent.x-plot.corner),
                          (n.Y>0?1:-1)*(plot.extent.y-plot.corner),0)+n*r;
            if(FMath::Abs(p.Y-c.Y)<154+radius*scale) continue;
            if(Plant(i%3?a:b,p.X,p.Y,i*137.,scale,radius)) count++;
        }
    }
}
}

namespace orchard
{
void AlpineDetails(Landscape& land,const garden::Course& course)
{
    if(land.index<8 || land.index>15) return;
    alpine::Rims rim(land,course);
    switch(land.index)
    {
    case 8:  alpine::Snowcap(land,rim); break;
    case 9:  alpine::Clockwork(land,rim); break;
    case 10: alpine::Aurora(land,rim); break;
    case 11: alpine::Glacier(land,rim); break;
    case 12: alpine::Caravan(land,rim); break;
    case 13: alpine::Canyon(land,rim); break;
    case 14: alpine::Kiln(land,rim); break;
    case 15: alpine::Crucible(land,rim); break;
    }
}
}
