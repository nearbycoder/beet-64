#include "CelestialDetails.h"

namespace orchard::celestial
{
using namespace biome;

void Edges(Landscape& land,const garden::Course& course,const Batch& art,double radius,
           std::initializer_list<Site> sites)
{
    for(const Site& site : sites)
    {
        const double r=site.scale*radius;
        for(const garden::Plot& plot : course.plots)
        {
            if(plot.kind!=garden::Ground::Meadow || plot.rate!=0) continue;
            // Allow for the bevel between the collision outline and the turf.
            const double bevel=.03*FMath::Max(plot.extent.x,plot.extent.y);
            if(plot.distance({float(site.x),float(site.y)},0)>-bevel-r) continue;
            const P foot(site.x,site.y,plot.p.z);
            land.detail.Add(art,foot,Yaw(site.yaw),site.scale);
            land.soft.Shade(foot+Up(1.58),r,r*.85,103,0x362053);
            break;
        }
    }
}

// Thin struts, ropes and stems terminate in a solid joint at either end.
void Strut(Batch& b,P a,P d,double radius,Color col)
{
    b.Tube(a,d,radius,radius,col,5,false);
}

P Sag(P a,P d,double drop,double t)
{
    return a+(d-a)*t-Up(drop*4*t*(1-t));
}

void Cable(Batch& b,P a,P d,double drop,double width,Color col,int n)
{
    P last=a;
    for(int i=1;i<=n;i++)
    {
        P point=Sag(a,d,drop,double(i)/n);
        Strut(b,last,point,width,col);
        last=point;
    }
}

void Rosette(Batch& b,P p,P normal,double r,Color petal,Color center,int count)
{
    P n=normal.GetSafeNormal(),u,v;
    n.FindBestAxisVectors(u,v);
    for(int j=0;j<count;j++)
    {
        double a=j*UE_DOUBLE_TWO_PI/count;
        P dir=u*FMath::Cos(a)+v*FMath::Sin(a);
        P side=(dir^n)*(.34*r);
        P root=p+dir*(.15*r),tip=p+dir*r+n*(.09*r),mid=p+dir*(.68*r);
        P fold=mid+n*(.19*r);
        for(int s : {-1,1})
        {
            const Color c=s<0?petal:Blend(petal,Linen,.25);
            b.Face(root,mid+side*s,fold,c,n,true);
            b.Face(fold,mid+side*s,tip,Blend(c,Linen,.23),n,true);
        }
    }
    b.Ball(p+n*(.13*r),P(.19,.37,.37)*r,center,8,4,n.Rotation());
}

void Shoots(Batch& b,P p,double h,Color leaf,Color light)
{
    for(int k=0;k<7;k++)
    {
        double a=k*2.4+p.Y*.07;
        Blade(b,p,p+Ray(a,h*(.53+.12*(k%3)),h*(k%2?.93:.49)),Up(1),
              h*.192,h*.18,leaf,k%3?light:Blend(light,Linen,.37));
    }
}

// Broken ribbons sit at the waterline. Unlike a solid disc these leave the
// animated water visible all the way to the base of the object.
void Ripples(Batch& b,P p,double r,Color foam)
{
    for(int j=0;j<3;j++)
    {
        double radius=r*(1.+.158*j);
        for(int k=0;k<19;k++)
        {
            if((k*3+j)%7<j+1) continue;
            auto at=[&](int i,double w)
            {
                double a=i*UE_DOUBLE_TWO_PI/19+j*.39;
                return p+Ray(a,radius+w*r*(.054-.009*j)+.026*r*FMath::Sin(a*6+j),4.1);
            };
            b.Quad(at(k,0),at(k+1,0),at(k+1,1),at(k,1),foam,foam,Up(1));
        }
    }
}

// Only the narrow end caps of the two paired wall-jump towers get a
// cloisonne panel. All pigment is within five units of the wall. The gold
// lip, outer faces and the full width of the jump shaft remain untouched.
void WallPanels(Landscape& land,const garden::Course& course,bool royal)
{
    Batch panel;
    const P n=Forward(1);
    const Color ground=royal?0x3e1336:0x242b72, enamel=royal?0x9a2355:0x5860ce;
    const Color metal=royal?0xf58a56:0x67efff, glow=royal?0xff4279:0xd2ffff;
    auto stripe=[&](P a,P d,double w,Color color)
    {
        P v=(n^(d-a)).GetSafeNormal()*w;
        panel.Quad(a-v,a+v,d+v,d-v,color,color,n);
    };
    panel.Quad(P(0,-148,-302),P(0,148,-302),P(0,148,302),P(0,-148,302),ground,enamel,n);
    for(int s : {-1,1})
    {
        stripe(P(.4,141*s,-300),P(.4,141*s,300),6,metal);
        stripe(P(.6,-146,294*s),P(.6,146,294*s),6,metal);
        stripe(P(1,116*s,-263),P(1,116*s,265),3,glow);
        for(int k=0;k<3;k++)
        {
            P p(1.1+.23*k,21*s,-75-46*k);
            P tip(1.1+.23*k,(104-16*k)*s,129-50*k);
            P ridge=(p+tip)*.5+Across(24*s);
            panel.Face(p,tip,ridge,k%2?enamel:metal,n);
            panel.Face(p,tip,ridge-Across(35*s),k%2?metal:glow,n);
        }
        for(int t : {-1,1})
        {
            P tip(1.2,113*s,t*188);
            P wing(1.2,53*s,t*267);
            panel.Face(tip,wing,P(1.2,106*s,258*t),metal,n);
            panel.Disc(P(1.4,93*s,225*t),n,8,ground,6);
        }
    }
    for(int k=0;k<8;k++)
    {
        double angle=k*UE_DOUBLE_PI/4;
        auto node=[&](double a){return P(2,69*FMath::Sin(a),203*FMath::Cos(a));};
        panel.Face(Forward(2),node(angle),node(angle+UE_DOUBLE_PI/4),k%2?ground:enamel,n);
    }
    if(royal)
    {
        for(int s : {-1,1})
        {
            P a(2.5,-106,17),d(2.5,106,17),tip(2.5,0,17+58*s);
            panel.Face(a,d,tip,s>0?Honey:0xff7249,n);
            panel.Face(P(3,-25,17),P(3,25,17),P(3,0,17+52*s),ground,n);
        }
        panel.Disc(P(3.2,-13,33),n,9,Linen,8);
    }
    else
    {
        P p[]={P(2.6,22,142),P(2.6,-30,7),P(2.6,29,11),P(2.6,-23,-132)};
        for(int i=0;i<3;i++) stripe(p[i],p[i+1],13,Linen);
    }
    for(const garden::Plot& wall : course.plots)
    {
        if(wall.kind!=garden::Ground::Wall) continue;
        for(int s : {-1,1})
            land.detail.Add(panel,Vec(wall.p)+P(s*(wall.extent.x+.9),0,-342),Yaw(s<0?180:0));
    }
}
} // namespace orchard::celestial

namespace orchard
{
void CelestialDetails(Landscape& land,const garden::Course& course)
{
    switch(land.index)
    {
    case 16: celestial::flowers::Dress(land,course); break;
    case 17: celestial::armada::Dress(land,course); break;
    case 18: celestial::circuit::Dress(land,course); break;
    case 19: celestial::storm::Dress(land,course); break;
    case 20: celestial::woods::Dress(land,course); break;
    case 21: celestial::lanterns::Dress(land,course); break;
    case 22: celestial::stars::Dress(land,course); break;
    case 23: celestial::throne::Dress(land,course); break;
    }
}
}
