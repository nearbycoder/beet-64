#include "GardenArt.h"
#include "BiomeArt.h"

namespace orchard
{
void Landscape::Tree(P p,double size,int kind)
{
    Batch m;
    constexpr Color bark=0x93482b;
    const Color light=Blend(ink.tip,0xffec58,.17);
    const Color shadow=Blend(ink.leaf,0x123963,.20);
    if(kind==2)
    {
        // Broad luminous mushroom trees in the last course.
        m.Tube(P(0,0,-9),P(12,0,195),34,21,0xeaaed2,8);
        m.Model(Part::Cap,Up(149),P(3.54,3.54,3.05),0x5441b5,0xff73c3);
        m.Hoop(Up(168),Up(1),141,8.4,0x6affea,16);
        for(int i=0;i<9;i++) m.Ball(Ray(i*UE_DOUBLE_TWO_PI/9,106,222),P(18,18,11),0xffecb1,7,4);
    }
    else
    {
        m.Tube(P(0,0,-14),P(-7,0,147),32,18,bark,8);
        for(int j=0;j<5;j++)
        {
            double a=j*UE_DOUBLE_TWO_PI/5;
            m.Tube(Up(53),Ray(a,62,-4),23,9,0x975634,6);
            m.Tube(Up(99),Ray(a,81,206),16,9,bark,7);
        }
        for(int k=0;k<5;k++)
        {
            double a=k*UE_DOUBLE_TWO_PI/5;
            P c=Ray(a,70,201+18*(k%2));
            m.Ball(c,P(95,95,84),Blend(shadow,ink.tip,k%2?.46:.22),9,5,FRotator::ZeroRotator,true);
        }
        m.Ball(Up(278),P(126,126,117),ink.tip,10,7,FRotator::ZeroRotator,true);
        m.Ball(P(-27,15,306),P(107,103,97),light,9,6,FRotator::ZeroRotator,true);
        if(kind==1)
        {
            m.Link(P(0,12,230),P(20,149,215),8,bark);
            m.Link(P(20,139,215),P(20,139,167),3.7,0x5c2e36);
            m.Model(Part::Hive,P(20,139,84),P(1.2),0xe86b11,0xffca20);
            m.Ball(P(-22,139,127),P(7,13,16),0x47213a);
        }
        for(int k=0;k<11;k++)
        {
            double angle=2.4*k;
            P center=Ray(angle,k%2?145:117,k%2?182:287);
            m.Ball(center,P(18,18,19),kind==1?0xffdc4a:0xff3535,9,5);
            m.Link(center+Up(15),center+P(2,3,28),2.6,bark,5);
            m.Ball(center+P(0,11,24),P(5,12,4),0xbbf73c,6,3,FRotator(0,k*33.,0));
        }
    }
    detail.Add(m,p,FRotator(0,rng.FRandRange(0,360),0),size);
    soft.Shade(p+Up(1.7),130*size,118*size,86,0x173e47);
}

void Landscape::Blossom(P p,double size,Color petals)
{
    P lean=Ray(rng.FRandRange(0,6.28f),size*7);
    P top=p+Up(31*size)+lean;
    detail.Link(p,top,1.55*size,index==2?0x34caad:0x40862a,5);
    P d=Ray(rng.FRandRange(0,6.28f));
    detail.Ball(p+Up(10*size)+d*8*size,P(12,5,3)*size,ink.leaf,6,3,(d+Up(.5)).Rotation());
    P n=P(-.8,rng.FRandRange(-.55,.55),1).GetSafeNormal();
    Petals(detail,top,n,size*14,petals,index==2?0xfff591:0xffaa14,5);
}

void Landscape::Fence(P a,P b)
{
    const int count=FMath::Max(2,FMath::RoundToInt((a-b).Size()/115.));
    for(int i=0;i<=count;i++)
    {
        P p=a+(b-a)*i/count;
        double height=rng.FRandRange(66,81);
        detail.Box(p+Up(height/2),P(9,10,height/2),0xca7536);
        detail.Box(p+Up(height-4),P(10,11,6),0xffb64b);
    }
    for(int s : {22,51}) detail.Link(a+Up(s),b+Up(s),7,0xfaae55,6);
}

void Landscape::Dress(const garden::Course& c)
{
    if(index>=3 && index<garden::Hub) { BiomeDress(*this,c); return; }
    using G=garden::Ground;
    const Color flowers[]={0xfff7cd,0xff4d6c,0xffeb39,0xf38cff,0xff8423,0xfffcfb};
    const Color blossomNight[]={0xeffaff,0xff83ff,0x99f8ef,0x68eeff,0xffb6eb,0xffdc30};
    auto plant=[&](P p,double s)
    {
        int ix=rng.RandRange(0,5);
        Blossom(p,s,index==2?blossomNight[ix]:flowers[ix]);
    };
    auto patch=[&](P p, double r, int count)
    {
        for(int i=0;i<count;i++) plant(p+Ray(rng.FRandRange(0,6.28),rng.FRandRange(0,r)),rng.FRandRange(.63,1.32));
    };
    auto pot=[&](P p,double s)
    {
        detail.Model(Part::Pot,p,P(s),0xa33525,0xf98343);
        detail.Disc(p+Up(53*s),Up(1),32*s,0x522938,12);
        detail.Hoop(p+Up(41*s),Up(1),36*s,3*s,0xffdd8e,12);
        for(int j=0;j<5;j++) plant(p+Ray(j*2.4,18*s,52*s),s*1.2);
    };
    // Intentional sightlines from the start and a clear strip through each island.
    if(index!=garden::Hub)
    {
        Tree(P(170,-460,0),1.07,index);
        Tree(P(387,392,0),.94,index);
        Tree(P(-365,373,0),.72,index);
    }
    else
    {
        // Trees and flowers frame the entrance to Rootspire.
        Tree(P(1670,-607,0),1.43,0); Tree(P(1680,596,0),1.22,0);
        Tree(P(1440,-1120,0),1.33,1); Tree(P(725,-1427,0),1.06,1);
        Tree(P(1448,1136,0),1.68,2); Tree(P(216,1494,0),1.42,2);
        for (int s : {-1,1})
        {
            Tree(P(-479,s*1034,0),1.24,s>0?2:1);
            Tree(P(-873,s*798,0),.99,0);
            Tree(P(-2010,s*1021,13),1.29,0);
            Tree(P(-1390,s*635,13),.85,0);
            if(s>0) Tree(P(-83,s*2548,17),1.08,2);
            if(s<0) Tree(P(1471,-2620,14),1.29,1);
            else Tree(P(1431,2361,12),1.55,2);
            Tree(P(3488,s*1175,11),1.1,0);
            Tree(P(2870,s*1540,11),1.4,0);
            Tree(P(2560,s*842,11),.88,0);
            Fence(P(2250,s*520,11),P(2710,s*602,11));
            Fence(P(3090,s*641,11),P(3440,s*591,11));
            pot(P(3080,s*463,11),1.73);
            patch(P(2415,s*425,11),159,19);
            patch(P(3244,s*510,11),97,11);
            Fence(P(1281,s*409,0),P(1645,s*439,0));
            Fence(P(-657,s*809,0),P(-248,s*1095,0));
            Fence(P(1032,s*1891,15),P(1568,s*1912,15));
            pot(P(1648,s*353,0),1.7);
            pot(P(-507,s*247,0),1.31);
            patch(P(-363,s*315,0),112,11);
            patch(P(710,s*290,0),104,9);
            patch(P(1380,s*505,0),115,11);
            patch(P(157,s*698,0),112,13);
            patch(P(347,s*1214,0),87,10);
            patch(P(3711,s*418,11),82,8);
            // Sand lanes curve away from the central roundabout.
            for (int i=0;i<24;i++)
            {
                auto pt=[&](double t,double edge)
                {
                    return P(78+663*t+edge*97, s*(130+1130*t-42*edge),1.22);
                };
                const Color dirt=0xeec075;
                double a=i/24., b=(i+1)/24.;
                detail.Quad(pt(a,-1),pt(b,-1),pt(b,1),pt(a,1),dirt,dirt,Up(1),64);
                for(int v:{-1,1}) detail.Ball(pt(a,v),P(34,38,1.02),dirt,7,4);
            }
        }
        detail.Disc(Up(2),Up(1),231,0xffce75,32);
        detail.Hoop(Up(2),Up(1),205,4,0xffe899,32,5);
        for(int j=0;j<8;j++) detail.Ball(Ray(j*UE_DOUBLE_TWO_PI/8,80,3),P(59,31,1),0xf9a646,10,4,FRotator(0,45*j,0));
        detail.Disc(Up(4),Up(1),53,0xffe187,18);
    }
    if(index==0)
    {
        Tree(P(-383,-422,0),.81,0);
        Tree(P(562,-306,0),.58,0);
        Fence(P(452,235,0),P(676,205,0));
        Fence(P(-110,-522,0),P(216,-558,0));
        Fence(P(349,-302,0),P(629,-247,0));
        Fence(P(1200,313,12),P(1345,440,12));
        Tree(P(1310,-364,12),.87,0);
        Tree(P(1960,471,12),1.16,0);
        Tree(P(2152,-331,12),.71,0);
        Tree(P(2600,-1690,320),.65,0);
        Tree(P(1860,1880,506),.75,0);
        Tree(P(3730,-475,182),.82,0);
        Tree(P(3670,523,182),.91,0);
        Tree(P(5010,405,302),1.18,0);
        Tree(P(5190,-429,302),.83,0);
        pot(P(418,221,0),1.16);
        pot(P(3550,-275,182),.95);
        patch(P(-53,151,0),53,9);
        patch(P(192,-229,0),56,8);
        patch(P(257,257,0),52,9);
        patch(P(493,-167,0),42,6);
        patch(P(-156,-170,0),51,8);
        patch(P(1260,230,12),49,7);
    }
    if(index==1)
    {
        Tree(P(2150,-490,218),.77,1);
        Tree(P(2510,299,218),1,1);
        Tree(P(3460,-1690,500),.83,1);
        Tree(P(3850,-446,310),.8,1);
        Tree(P(5350,1800,1000),.89,1);
        Tree(P(6040,-410,565),1.25,1);
        Fence(P(3590,-223,310),P(3760,-399,310));
        pot(P(260,291,0),1.37);
    }
    if(index==2)
    {
        Tree(P(2380,473,95),1.05,2);
        Tree(P(2440,-352,95),.85,2);
        Tree(P(3550,-1970,814),.76,2);
        Tree(P(4050,1890,408),1.05,2);
        Tree(P(3650,292,210),.77,2);
        Tree(P(6680,-406,970),1.08,2);
        Tree(P(6880,339,970),.72,2);
    }

    for(const auto& plot : c.plots)
    {
        if(plot.kind!=G::Meadow) continue;
        P center=Vec(plot.p);
        double x=plot.extent.x, y=plot.extent.y;
        bool primary=FMath::Abs(center.Y)<50;
        if(primary)
        {
            // A slightly crooked warm ochre lane with scattered irregular flagstones.
            auto xy=[&](double t, int side)
            {
                return center+P(t*x,side*(88+14*FMath::Cos(t*7.1))+42*FMath::Sin(t*3.),.78);
            };
            double from=center.X==0?-.48:-.952;
            double to=index==garden::Hub && center.Z==0?.96:center.X>4800?.503:.952;
            Color road=index==2?0x61c19d:index==1?0xf3b955:0xf8bc66;
            int segments=x>1080?51:22;
            for (int k=0;k<segments;k++)
            {
                double a=from+(to-from)*k/segments;
                double b=from+(to-from)*(k+1)/segments;
                detail.Quad(xy(a,-1),xy(a,1),xy(b,1),xy(b,-1),road,road,Up(1),64);
                for(int side : {-1,1})
                {
                    P p=xy((a+b)*.5,side)+P(0,rng.FRandRange(-17,14),.19);
                    detail.Ball(p,P(rng.FRandRange(21,63),rng.FRandRange(12,29),.38),road,8,4);
                    P q=xy(a,side)+P(0,rng.FRandRange(-44,44),.83);
                    detail.Ball(q,P(rng.FRandRange(4,14),rng.FRandRange(4,10),.8),Blend(road,ink.rock,.32),7,3);
                }
                if(k%3==0)
                {
                    P stone=(xy(a,1)+xy(a,-1))*.5 +P(0,rng.FRandRange(-49,49),.35);
                    detail.Ball(stone,P(33,22,2.6),Blend(road,0xfffbd8,.46),8,4,FRotator(0,k*52,0),true);
                }
            }
        }
        for(int j=0;j<(index==garden::Hub?int(x*y/4020):160);j++)
        {
            P p=center+P(rng.FRandRange(-x,x),rng.FRandRange(-y,y),0);
            if ((primary && FMath::Abs(p.Y)<132) || plot.distance({float(p.X),float(p.Y)},0)>-39) continue;
            if(index==garden::Hub && p.Size2D()<235) continue;
            if(index==garden::Hub && FMath::Abs(p.Y)<1470 && FMath::Abs(p.X-35-FMath::Abs(p.Y)*.59)<133) continue;
            if(rng.FRand()<.155)
            {
                plant(p,rng.FRandRange(.55,1.23));
                if (j%3==0) plant(p+P(16,-17,0),.75);
            }
            else if(j%4==1)
            {
                double s=rng.FRandRange(6,18);
                detail.Ball(p,P(s*1.24,s,s*.66),Blend(ink.rock,0xffddcb,.42),6,3,FRotator::ZeroRotator,true);
            }
            else
            {
                double a=rng.FRandRange(0,6.284);
                for(int k=0;k<4;k++)
                {
                    P v=Ray(a+k*1.79), side=Ray(a+k*1.79+1.57,5);
                    P b=p+v*(4+k*1.27), tip=b+v*rng.FRandRange(5,17)+Up(rng.FRandRange(11,32));
                    detail.Face(b-side,b+side,tip,k%2?ink.leaf:Blend(ink.turf,ink.leaf,.48),Up(1),true);
                }
            }
        }
        if(!primary) patch(center+P(x*.51,-y*.51,0),51,6);

        // A broken surf line at the foot of the cliffs.
        for(int j=0;j<70;j++)
        {
            const double angle=j*UE_DOUBLE_TWO_PI/70.;
            P sea=Ray(angle)*P(x*.92,y*.92,0)+P(center.X,center.Y,garden::WaterZ+5);
            glints.Ball(sea,P(rng.FRandRange(18,45),rng.FRandRange(30,74),5),ink.surf,7,3,FRotator(0,FMath::RadiansToDegrees(angle),0));
        }
    }
    // Small outlying rocks frame the lagoon without creating false jump targets.
    for (int k=0;k<165;k++)
    {
        P p(rng.FRandRange(-1550,8100),rng.FRandRange(-3650,3650),garden::WaterZ-38);
        if(index==garden::Hub && p.X>3930) continue;
        if(FMath::Abs(p.Y)<2470 && p.X>-760 && p.X<7400) continue;
        double s=rng.FRandRange(48,166);
        far.Ball(p,P(s,s*.85,s*1.2),Blend(ink.rock,ink.leaf,.46),7,5,FRotator::ZeroRotator,true);
        far.Ball(p+Up(s*.84),P(s*.78,s*.77,s*.52),ink.turf,7,4,FRotator::ZeroRotator,true);
    }
}
}
