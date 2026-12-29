#include "CastleArt.h"
#include "Castle.h"

namespace orchard::keep
{
namespace royal
{
const P North(1,0,0),East(0,1,0);
void Garland(Batch& m,P a,P b,double sag,Color rose,int divisions)
{
    auto point=[&](double f){return FMath::Lerp(a,b,f)-Up(sag*f*(1.-f)*4);};
    for(int j=0;j<divisions;j++)
    {
        P p=point(j*1./divisions),q=point((j+1.)/divisions);
        P n=(q-p).GetSafeNormal();
        m.Link(p,q,5.7,0x217248,6);
        P lateral=(n^Up(1)).GetSafeNormal();
        for(int s:{-1,1})
        {
            P end=p+n*14+lateral*23*s-Up(38+15*(j%2));
            m.Face(p,end,lateral*(s*15)+p-n*19,s>0?0x71cb47:0x128043,Up(1),true);
            m.Face(p,end,lateral*(s*18)+p+n*29,s>0?0x48ad33:0x94de44,Up(1),true);
        }
        if(j%3==1)
        {
            P center=p+lateral*25-Up(13);
            for(int k=0;k<5;k++) m.Ball(center+Ray(k*1.2566,12,k%2?6:0),P(11,12,9),k==2?Ivory:rose,6,3);
            m.Ball(center+Up(11),P(9),Honey,6,3);
        }
    }
}

void Fountain(Batch& m,Batch& sparkle,P foot)
{
    m.Tube(foot,foot+Up(15),239,232,Stone,24);
    m.Hoop(foot+Up(12),Up(1),223,11,Warm,24);
    m.Hoop(foot+Up(22),Up(1),217,8,Honey,24);
    m.Disc(foot+Up(16),Up(1),216,0x1baece,32);
    m.Hoop(foot+Up(17),Up(1),167,3,0x9affe7,24,5);
    for(int j=0;j<9;j++)
    {
        double a=j*UE_DOUBLE_TWO_PI/9;
        P c=foot+Ray(a,156,21);
        sparkle.Hoop(c,Up(1),18,2,0x95ffff,12,4);
        sparkle.Ball(c+Up(2),P(13,13,6),0x79eafa,7,3);
        m.Ball(foot+Ray(a,226,27),P(12),Gold,7,4);
        for(int k=0;k<10;k++)
        {
            auto stream=[&](double u){return foot+Ray(a,75+81*u,112+146*u-238*u*u);};
            m.Tube(stream(k*.1),stream((k+1)*.1),5.6-k*.23,5.4-k*.23,k%4==0?0xb7f5ff:0x4cdbf9,5,false);
        }
    }
    m.Tube(foot+Up(17),foot+Up(106),46,27,Stone,12);
    m.Tube(foot+Up(76),foot+Up(113),29,84,Ivory,16);
    m.Hoop(foot+Up(112),Up(1),83,8,Gold,16);
    m.Disc(foot+Up(114),Up(1),82,0x23e6eb,16);
    m.Link(foot+Up(114),foot+Up(167),18,Gold,10);
    m.Model(Part::Bulb,foot+Up(146),P(1.23),0xf78d2a,0xffe664);
    for(int j=0;j<4;j++)
    {
        P base=foot+Up(223);
        Leaf(m,base,base+Ray(j*1.57,44,66),Up(1),20,18,Gold,0xffff99,true);
    }
}

void Lamp(Batch& m,Batch& light,P p,double s)
{
    m.Tube(p,p+Up(34*s),34*s,23*s,Warm,8);
    m.Tube(p+Up(34*s),p+Up(191*s),14*s,7*s,Plum,8);
    for(int k:{29,51,178,188}) m.Link(p+Up(k*s),p+Up((k+7)*s),19*s,Gold,8);
    m.Tube(p+Up(190*s),p+Up(211*s),14*s,35*s,Plum,6);
    light.Tube(p+Up(210*s),p+Up(281*s),31*s,36*s,0xffce54,6);
    for(int j=0;j<6;j++)
        m.Link(p+Ray(j*UE_DOUBLE_PI/3,32,205)*s,p+Ray(j*UE_DOUBLE_PI/3,38,281)*s,4*s,Plum,5);
    m.Tube(p+Up(280*s),p+Up(318*s),47*s,6*s,Teal,6);
    m.Ball(p+Up(322*s),P(9*s),Gold,8,4);
}
void Planter(Landscape& land,P a,P b,double width)
{
    P mid=(a+b)*.5;
    const P t=(b-a).GetSafeNormal(),s=t^Up(1);
    double r=(a-b).Size()*.5;
    auto turn=t.Rotation();
    land.detail.Box(mid+Up(23),P(r,width,23),Warm,turn);
    land.detail.Box(mid+Up(47),P(r+3,width+4,6),Gold,turn);
    land.detail.Box(mid+Up(54),P(r-3,width-4,4),0x1f6037,turn);
    for(int j=0;j<int(r/22);j++)
    {
        P stem=a+t*(26+j*44.);
        for(int k=0;k<2;k++)
        {
            P p=stem+s*width*(k?.43:-.43)+Up(53);
            land.detail.Ball(p,P(39,31,33),k?0x218448:0x53bc3b,7,4);
            land.Blossom(p+Up(17),land.rng.FRandRange(.83f,1.45f),j%3==1?0xff4966:k?Ivory:0xffcc33);
        }
    }
}
}

void Gardens(Landscape& land)
{
    using namespace royal;
    using namespace garden;
    Batch& m=land.detail;
    Batch& far=land.far;

    // Orchard parade, fountains and lantern walks.
    for(int s:{-1,1})
    {
        Fountain(m,land.far,P(3020,s*985,76));
        for(int j:{0,1,2,3})
            Lamp(m,far,P(1003+j*814,(j%2==0?311:345)*s,j<2?0:11),.71+j*.076);
        Planter(land,P(1832,s*370,0),P(2130,s*405,0),47);
        Planter(land,P(3436,s*500,11),P(3701,s*553,11),54);
        Planter(land,P(646,s*231,0),P(962,s*275,0),42);
        // Wrought iron baskets and roses on the crenellations.
        double x=GateX-156;
        for(int k=0;k<3;k++)
        {
            double y=s*(1620+k*868);
            P p(x,y,498);
            far.Box(p,P(94,262,36),Warm);
            far.Box(p+Up(37),P(101,271,12),Gold);
            for(int j=-4;j<=4;j++)
            {
                P shrub=p+P(-74,54*j,74+16*FMath::Cos(j*2.2));
                far.Ball(shrub,P(64,61,57),j%2?0x248450:0x56bd3d,8,4);
                for(int k2=0;k2<4;k2++)
                    far.Ball(shrub+P(-55,14*k2-19,22*FMath::Sin(1.7*k2+j)),P(18),k2==1?Ivory:Rosy,6,3);
            }
            Garland(far,p+P(-103,-249,32),p+P(-103,249,32),76,Rosy,15);
        }
        // Twin garden colonnades run around the royal moat.
        for(int k=0;k<3;k++)
        {
            double y=s*(1798+k*691);
            P p(GateX-241,y,64);
            Batch col;
            Arch(col,Up(115),280,44,86,Ivory,Stone,13);
            for(int j:{-1,1})
            {
                P pier(0,j*302,0);
                col.Link(pier-Up(365),pier+Up(113),49,Stone,9);
                col.Link(pier+Up(81),pier+Up(126),66,Gold,9);
            }
            far.Add(col,p);
        }
        // A pair of fluted watchtowers beyond the orchard with pointed roofs.
        for(int k=0;k<3;k++)
        {
            P foot(5060+k*2460,s*(4810+243*k),WaterZ-50);
            double h=1730+367*k;
            far.Tube(foot,foot+Up(h),373,278,Ivory,14);
            for(int j=1;j<5;j++)
            {
                P at=foot+Up(h*j*.2);
                far.Link(at-Up(19),at+Up(19),399-j*19,Warm,14);
                far.Link(at+Up(13),at+Up(33),401-j*19,Gold,14);
            }
            far.Tube(foot+Up(h),foot+Up(h+892),413,11,Teal,14);
            far.Ball(foot+Up(h+911),P(37),Gold);
        }
        for(int j=0;j<4;j++)
        {
            P p(GateX-521,s*(643+j*633),0);
            if(j==0) continue;
            Garland(far,p+Up(1195),p+P(0,617*s,1195),111,0xff7391,19);
        }
        // Low flower borders at the foot of the stair.
        land.soft.Shade(P(3020,s*985,12.8),299,296,115);
        for(int j=0;j<9;j++)
        {
            P p=P(3020,s*985,11)+Ray(j*.698,298);
            for(int k=0;k<4;k++)
                land.Blossom(p+Ray(k*1.74,25),land.rng.FRandRange(.7f,1.21f),j%2?Rosy:0xfff190);
        }
    }
    // A full-width roof and stained glass lights fill the upper keep.
    P front(GateX+35,0,2054);
    far.Box(front,P(121,1326,501),Ivory);
    for(int j:{-1,1})
    {
        far.Box(front+P(-41,0,j*339),P(112,1350,37),Stone);
        far.Box(front+P(-61,0,j*373),P(131,1383,17),Gold);
        for(int k=0;k<2;k++)
        {
            double y=j*(654+487*k);
            Batch panes;
            Glass(panes,P(0),173,Teal);
            far.Add(panes,front+P(-135,y,0),FRotator(0,180,0));
        }
    }
    Batch dial;
    Glass(dial,P(0),302,0x2e8bc6);
    dial.Link(P(44,0,0),P(45,59,133),13,Gold,7);
    dial.Link(P(48,0,0),P(47,-185,84),9,Honey,7);
    dial.Ball(P(53,0,0),P(21),Ivory);
    far.Add(dial,front+P(-139,0,0),FRotator(0,180,0));
    for(int j=-5;j<=5;j++)
    {
        P p=front+P(-138,j*235,390);
        far.Box(p,P(65,58,124),Stone);
        far.Box(p+Up(127),P(74,67,11),Gold);
        far.Tube(p+Up(138),p+Up(330),102,0,Teal,8);
    }

}
}
