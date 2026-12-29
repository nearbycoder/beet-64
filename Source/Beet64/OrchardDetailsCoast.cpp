#include "OrchardDetails.h"

namespace orchard::banks
{
namespace
{
constexpr Color ReefRed=0xee455a, Peach=0xffab72, Blush=0xff8aaa, Ocean=0x177fa6,
                Kelp=0x098362, Jade=0x42ddbb, Pearl=0xfff0d7, InkBlue=0x182044;

void Scallop(Batch& b,P p,double r,double turn,Color shell)
{
    // A single closed fan shell with a fluted lip and a darker hinge.
    for(int k=0;k<14;k++)
    {
        auto rim=[&](int i)
        {
            return p+Ray(turn+(i-7)*.153,1.64,i%2?.07:.22)*r;
        };
        P a=rim(k),d=rim(k+1),mid=p+(a-p)*.57+Up(.21*r),end=p+(d-p)*.57+Up(.21*r);
        Color light=k%2?shell:Blend(shell,Pearl,.51);
        b.Face(p,mid,end,light,Up(1));
        b.Quad(mid,end,d,a,light,Blend(light,Pearl,.28),Up(1));
        b.Quad(a,d,P(d.X,d.Y,p.Z),P(a.X,a.Y,p.Z),shell,Peach,Ray(turn));
        if(k==0 || k==13)
        {
            P side=k?d:a;
            b.Face(p,k?end:mid,side,shell,Ray(turn),true);
        }
    }
    b.Ball(p+Up(.06*r),P(.39,.25,.16)*r,shell,7,4,Yaw(FMath::RadiansToDegrees(turn)+90));
}

void TubeSponge(Batch& b,P root,P tip,double width,Color flesh,Color rim)
{
    const int sides=7;
    const P a=(tip-root).GetSafeNormal();
    P u,v;
    a.FindBestAxisVectors(u,v);
    const P shoulder=tip-a*(width*.30);
    for(int j=0;j<sides;j++)
    {
        auto r=[&](int k){double t=k*UE_DOUBLE_TWO_PI/sides;return (u*FMath::Cos(t)+v*FMath::Sin(t))*width;};
        P s=r(j),d=r(j+1);
        b.Quad(root+s*.59,root+d*.59,shoulder+d*.92,shoulder+s*.92,
               Blend(flesh,InkBlue,.31),flesh,s+d);
        b.Quad(shoulder+s*.92,shoulder+d*.92,tip+d,tip+s,flesh,rim,s+d);
        b.Quad(tip+s,tip+d,tip+d*.64,tip+s*.64,rim,Blend(rim,Linen,.44),a);
        b.Quad(tip+s*.64,tip+d*.64,shoulder+d*.48,shoulder+s*.48,Blend(flesh,InkBlue,.41),InkBlue,-s-d);
    }
    b.Disc(shoulder,a,width*.49,InkBlue,sides);
}

void Sponges(Batch& b,P p,double h,Color flesh,Color rim)
{
    for(int j=0;j<4;j++)
    {
        double a=.3+j*2.4;
        P base=p+Ray(a,.16*h);
        TubeSponge(b,base,p+Ray(a,.39*h,h*(1.-j*.146)),.167*h,flesh,rim);
    }
}

void SeaFan(Batch& b,P p,double h,double yaw,Color coral)
{
    // Fine lateral ribs grow off a branching fan. Broad flattened faces
    // connect the veins and catch the light from either side of the route.
    Batch fan;
    const Color rim=Blend(coral,Peach,.61);
    auto rib=[&](int j,double t)
    {
        const double bend=FMath::Sin(j*2.36+yaw*.31), curl=FMath::Cos(j*4.62+yaw*.26);
        return P(.096*bend*t,.16*j*t*(1.29-.29*t)+.033*curl*t*t,
                 t*(1.-.019*j*j)+(.063*bend+.037*curl)*t*t)*h;
    };
    for(int k=-4;k<=4;k++)
    {
        P foot=rib(k,.22);
        for(int j=0;j<3;j++)
        {
            double t=.22+.26*j;
            P a=rib(k,t),d=rib(k,t+.26);
            Color hue=Blend(coral,rim,j*.25);
            if(k<4)
            {
                const P left=rib(k+1,t),right=rib(k+1,t+.26);
                const Color low=Blend(coral,InkBlue,.29-.075*j);
                if(j==2)
                {
                    // Split the outer edge into two uneven lobes.
                    const P notch=(right+d)*.5-Up(h*(k%2?.14:.069));
                    fan.Face(a,left,notch,hue,Forward(1),true);
                    fan.Face(a,notch,d,Blend(hue,rim,.31),Forward(1),true);
                    fan.Face(left,notch,right,Blend(hue,rim,.54),Forward(1),true);
                    fan.Tube(a,notch,h*.013,h*.007,rim,5,false);
                }
                else
                {
                    fan.Quad(a,left,right,d,low,hue,Forward(1));
                    fan.Quad(a,left,right,d,low,hue,Forward(-1));
                }
            }
            fan.Tube(a,d,h*(.027-.006*j),h*(.021-.006*j),Blend(rim,Linen,.17),5,false);
            if(j==2) fan.Ball(d,P(h*.021),Blend(rim,Linen,.41),6,3);
        }
        fan.Tube(P(0),foot,h*.047,h*.024,coral,6,false);
    }
    b.Add(fan,p,Yaw(yaw));
}

enum class ReefBed { Fan, Pair, Sponge, Fronds };

void TideGarden(Batch& b,P p,double scale,ReefBed bed,Color body)
{
    Batch garden;
    const Color stone=bed==ReefBed::Sponge || bed==ReefBed::Pair?0xe29069:0xb96c69;
    Boulder(garden,P(0,0,-18),P(222,257,143),stone,23);
    Boulder(garden,P(49,154,1),P(119,169,104),Blend(stone,Peach,.42),-8);
    Boulder(garden,P(83,-137,1),P(121,137,87),Blend(stone,Ocean,.16),43);
    switch(bed)
    {
    case ReefBed::Fan:
        SeaFan(garden,P(-31,21,86),331,5,body);
        Sponges(garden,P(76,149,75),169,0xda4a88,Peach);
        break;
    case ReefBed::Pair:
        SeaFan(garden,P(-69,-60,73),258,-31,body);
        SeaFan(garden,P(22,146,77),193,23,0xff753f);
        Rosette(garden,P(95,182,69),95,1.7,Kelp,0xb9f64b,7);
        break;
    case ReefBed::Sponge:
        Sponges(garden,P(-57,-8,76),292,body,0xffcd6a);
        Sponges(garden,P(76,149,75),132,0xc6397c,Blush);
        Rosette(garden,P(6,162,75),172,2.4,0x178da2,Jade,9);
        break;
    case ReefBed::Fronds:
        Rosette(garden,P(-68,27,84),238,.64,0x126b98,Jade,10);
        Sponges(garden,P(76,149,75),193,body,0xffea8b);
        SeaFan(garden,P(39,-71,91),156,21,Blush);
        break;
    }
    Sponges(garden,P(101,-109,49),125,0xf66528,0xffdf66);
    Rosette(garden,P(18,-143,58),184,.8,Kelp,Jade,9);
    Rosette(garden,P(152,31,47),107,1.2,0x169d9e,0xb9f64b,7);
    Scallop(garden,P(132,78,51),41,-.47,0xfdd69d);
    const double angle=p.Y>0?211:128;
    b.Add(garden,p,Yaw(angle),scale);
    Wake(b,p,276*scale,0xc3ffff);
}

void Turtle(Batch& b,P water,double yaw,double size)
{
    Batch t;
    const Color green=0x3aba77,dark=0x165f5a;
    t.Ball(Up(18),P(151,180,63),0xffd976,12,5);
    t.Ball(Up(42),P(147,178,91),dark,12,6);
    // Dark rim, a raised central scute and two rows of paler scales.
    for(int j=-1;j<=1;j++)
    {
        P p(0,91*j,128-13*j*j);
        t.Ball(p,P(57,56,12),j?0x3ab968:0x85cd46,6,4,FRotator(0,0,19*j),true);
    }
    for(int s : {-1,1})
    {
        for(int j=-1;j<=1;j++)
            t.Ball(P(84*s,85*j,110-15*j*j),P(48,45,12),j?0x278a58:0x4cad56,6,4,FRotator(-27*s,0,18*j),true);
        t.Ball(P(146*s,61,17),P(111,47,22),green,9,5,FRotator(-8*s,-31*s,0));
        t.Ball(P(107*s,-125,14),P(74,38,22),green,8,4,FRotator(-6*s,26*s,0));
        t.Ball(P(193*s,34,31),P(17,11,6),0x8cda55,6,4);
    }
    t.Tube(P(0,137,16),P(0,204,69),57,46,green,8);
    t.Ball(P(0,220,81),P(64,70,58),green,11,6);
    t.Ball(P(0,239,61),P(59,59,36),0xf9db78,10,5);
    for(int s : {-1,1})
    {
        t.Ball(P(47*s,250,103),P(16,14,19),InkBlue,8,5);
        t.Ball(P(57*s,254,112),P(5),Linen,6,4);
        t.Ball(P(18*s,283,88),P(5,5,4),dark,6,4);
        t.Ball(P(58*s,220,83),P(7,13,8),0xff9979,7,4);
    }
    t.Tube(P(0,-151,21),P(0,-216,34),21,0,green,7);
    b.Add(t,water,Yaw(yaw),size);
    Wake(b,water,238*size,0xc8ffff);
}

void Porpoise(Batch& b,P water,double yaw,double s)
{
    Batch dolphin;
    // The arched back, white belly and pointed beak are one continuous skin.
    struct Section {double y,z,w,h;};
    constexpr Section spine[]={{-264,84,13,18},{-212,165,24,27},{-140,224,42,56},
        {-49,268,62,79},{49,277,74,80},{132,264,63,64},{174,246,48,42},
        {191,233,33,22},{251,228,24,14},{264,229,8,6}};
    auto point=[&](int i,int j)
    {
        const auto& ring=spine[i];
        double a=j*UE_DOUBLE_PI/6;
        return P(FMath::Sin(a)*ring.w,ring.y,ring.z+ring.h*FMath::Cos(a));
    };
    for(int i=0;i<9;i++) for(int j=0;j<12;j++)
    {
        Color skin=j>=4 && j<=7?0xe8fffe:j==3 || j==8?0x6bd7e0:0x207cb8;
        const double angle=(j+.5)*UE_DOUBLE_PI/6;
        P out(FMath::Sin(angle),0,FMath::Cos(angle));
        dolphin.Quad(point(i,j),point(i,j+1),point(i+1,j+1),point(i+1,j),skin,
                     Blend(skin,Linen,.105),out);
    }
    dolphin.Ball(P(0,263,229),P(9,5,6),0x64c4ce,7,4);
    for(int side : {-1,1})
    {
        P a(0,-246,107),d(121*side,-307,133),e(0,-281,79),f(65*side,-271,109);
        dolphin.Face(a,d,f,Ocean,Up(1),true);
        dolphin.Face(f,d,e,0x60c5db,Up(1),true);
        dolphin.Face(a,f,e,0x2488bf,Up(1),true);
        P q(51*side,28,246),r(133*side,-105,181),t(36*side,-63,238);
        dolphin.Face(q,r,t,Ocean,Up(1),true);
        dolphin.Face(q,r,P(24*side,12,218),0x78d4e6,Forward(side),true);
        dolphin.Ball(P(53*side,159,268),P(10,14,15),InkBlue,8,5);
        dolphin.Ball(P(60*side,164,275),P(4.3),Linen,6,4);
    }
    P front(0,36,338),back(0,-124,282),dorsal(0,-104,437);
    for(int sgn : {-1,1})
    {
        const P mid(12*sgn,-44,339);
        dolphin.Face(front,mid,dorsal,Ocean,Forward(sgn));
        dolphin.Face(mid,back,dorsal,0x145694,Forward(sgn));
    }
    for(int j=0;j<11;j++)
    {
        const P splash(0,-287,5);
        P tip=splash+Ray(j*2.4,79+j*7,58+23*(j%4));
        dolphin.Tube(splash,tip,22,4,0x78e4ed,6,false);
        dolphin.Ball(tip,P(11,11,19),0xe4fffb,6,4);
        dolphin.Ball(splash+Ray(j*2.4,85,14),P(62,48,36),0xb4faff,8,4);
    }
    b.Add(dolphin,water,Yaw(yaw),s);
    Wake(b,water+Yaw(yaw).RotateVector(Across(-287*s)),181*s,0xecffff);
}

void Reef(Landscape& land)
{
    Batch& b=land.far;
    // A pair of porpoises leap beyond the castaway's bluff. A second pair
    // and a family of green turtles follow the race back around the lagoon.
    Porpoise(b,P(5320,2190,Sea),193,2.39);
    Porpoise(b,P(4416,2840,Sea),203,1.42);
    Porpoise(b,P(7290,-672,Sea),174,2.95);
    Porpoise(b,P(8170,-1691,Sea),142,1.86);
    Turtle(b,P(1520,-845,Sea),28,.95);
    Turtle(b,P(3140,860,Sea),151,.80);
    Turtle(b,P(3506,740,Sea),170,.49);
    Turtle(b,P(5695,-668,Sea),-24,1.16);
    Turtle(b,P(7960,2236,Sea),112,1.48);
    TideGarden(b,P(1169,716,Sea),.92,ReefBed::Fan,ReefRed);
    TideGarden(b,P(1720,-1510,Sea),.93,ReefBed::Sponge,0xa052d9);
    TideGarden(b,P(2673,-2234,Sea),1.09,ReefBed::Pair,0xf55885);
    TideGarden(b,P(3925,-2310,Sea),1.27,ReefBed::Fronds,0xeb5073);
    TideGarden(b,P(3806,784,Sea),.55,ReefBed::Sponge,0xff663d);
    TideGarden(b,P(1490,2050,Sea),1.47,ReefBed::Fronds,0x9d6bff);
    TideGarden(b,P(2390,2510,Sea),1.04,ReefBed::Sponge,0xff8952);
    TideGarden(b,P(4740,1956,Sea),1.21,ReefBed::Pair,0x9d6bff);
    TideGarden(b,P(6230,-948,Sea),1.37,ReefBed::Fan,0xb34ac3);
    TideGarden(b,P(6774,2568,Sea),.86,ReefBed::Fronds,0xdb3774);
    TideGarden(b,P(7443,2304,Sea),.91,ReefBed::Pair,ReefRed);
    TideGarden(b,P(8724,112,Sea),1.27,ReefBed::Sponge,0xba4cbc);
    TideGarden(b,P(-909,707,Sea),.88,ReefBed::Sponge,0xff713d);
    TideGarden(b,P(-1250,-572,Sea),1.31,ReefBed::Pair,0xbe52f9);
    TideGarden(b,P(-251,-1330,Sea),1.03,ReefBed::Fan,ReefRed);
    // Shells and sponge clusters sit in the sand, with no extra flat tops.
    for(P p : {P(-71,-309,0),P(-75,324,0),P(451,-246,0),P(2007,354,68),
               P(3930,1963,780),P(4310,-348,108),P(6314,1409,276),P(8430,751,563)})
    {
        Boulder(land.detail,p+Up(7),P(43,38,22),0xe18e67,14);
        Sponges(land.detail,p+Up(17),57,ReefRed,0xffcb67);
        Scallop(land.detail,p+P(0,42,2),26,2.24,Blush);
        Rosette(land.detail,p-Forward(35),36,.8,0x0d876e,0x8de64c,6);
        land.soft.Shade(p+Up(1),64,54,63);
    }
}


constexpr Color Teak=0xa85132, Rail=0xffbc56, HullBlue=0x183a58, Sailcloth=0xfff5cf;

void Fish(Batch& b,Color back,Color fin)
{
    // A silver-sided mackerel. All the fins have two faces so the fish
    // work on the signboards as well as lying on either side in a tray.
    b.Ball(P(0),P(10,29,14),back,8,5);
    b.Ball(P(0,2,-3),P(10.1,25,10),0xc5ebdc,8,4);
    b.Face(P(0,-23,0),P(0,-39,15),P(0,-37,-12),fin,Forward(1),true);
    b.Face(P(0,-11,5),P(0,-13,22),P(0,7,10),fin,Forward(1),true);
    for(int s : {-1,1})
    {
        b.Ball(P(7*s,17,3),P(2.8,4,4),Sailcloth,6,4);
        b.Ball(P(9*s,18,3),P(2,2.7,2.7),InkBlue,6,4);
        b.Face(P(9*s,6,0),P(15*s,-9,-8),P(9*s,-7,4),fin,Forward(s),true);
    }
}

void FishTray(Batch& b,int choice,bool distant=false)
{
    Batch fish;
    if(distant)
    {
        fish.Ball(P(0),P(11,29,13),choice?Ocean:ReefRed,6,3);
        fish.Face(P(0,-18,0),P(0,-37,12),P(0,-37,-12),Rail,Forward(1),true);
    }
    else Fish(fish,choice?Ocean:0xe85455,choice?0xff9932:Peach);
    b.Box(Up(4),P(38,68,5),Teak);
    b.Box(Up(14),P(35,65,8),0xc0efef);
    for(int s : {-1,1})
    {
        b.Box(P(s*37,0,16),P(4,70,14),0xdf8a48);
        b.Box(P(0,s*65,17),P(39,4,15),0xc87032);
        for(int j : {-1,1})
            b.Disc(P(41.2*s,58*j,14),Forward(s),3.1,InkBlue,6);
    }
    for(int j=0;j<4;j++)
    {
        const P p(0,29*j-43,23);
        b.Add(fish,p,FRotator(90,j%2?-91:86,0),.87);
        if(!distant) for(int i : {-1,1}) Boulder(b,p+Forward(27*i),P(7,8,6),i<0?0x9ee0ec:Linen,15*j);
    }
}

void Net(Batch& b,P a,P d,double drop,int n)
{
    // A slack diamond mesh with deep scallops and cork floats.
    auto knot=[&](int i,int j)
    {
        const double t=(i+.5*(j%2))/n;
        P q=a+(d-a)*t;
        const double sag=4*t*(1-t);
        return q+Forward(drop*.23*sag)+Up(-drop*(j/6.+.21*sag));
    };
    for(int j=0;j<6;j++) for(int i=0;i<n;i++)
    {
        for(int k=0;k<2;k++)
        {
            P u=knot(j%2?i:i+k,j),v=knot(j%2?i+k:i,j+1);
            Strut(b,u,v,2.2,j%3?0xd2b578:0x928475);
        }
        if(!j)
        {
            Strut(b,knot(i,0),knot(i+1,0),4.5,HullBlue);
            b.Ball(knot(i,0),P(9,14,9),i%2?ReefRed:Sailcloth,6,4);
        }
    }
}

void MarketStall(Batch& b,Color canvas,Color sign)
{
    for(int s : {-1,1}) for(int t : {-1,1})
    {
        P p(108*s,196*t,0);
        b.Box(p+Up(160),P(12,12,162),Teak);
        b.Box(p+Up(74),P(14,14,13),Rail);
        Timber(b,p+Up(183),p+P(0,-67*t,254),7,10,Teak);
    }
    for(int s : {-1,1})
    {
        b.Box(P(116*s,0,262),P(13,226,11),HullBlue);
        b.Box(P(0,194*s,292),P(163,9,11),Teak);
    }
    b.Box(Up(354),P(15,246,13),Rail);
    // Individual wide stripes turn down into a scalloped fabric valance.
    for(int j=0;j<9;j++)
    {
        double y=(j-4)*54;
        Color color=j%2?Sailcloth:canvas;
        for(int s : {-1,1})
        {
            Timber(b,P(0,y,362),P(s*157,y,266),27,6,color);
            b.Box(P(157*s,y,249),P(6,27,18),color);
            b.Ball(P(157*s,y,232),P(6,26.9,18),color,8,4);
        }
    }
    b.Box(P(69,0,54),P(63,199,54),HullBlue);
    b.Box(P(69,0,115),P(82,219,9),Rail);
    for(int j=-3;j<=3;j++)
        b.Box(P(136,j*53,57),P(6,24,47),j%2?canvas:Blend(canvas,InkBlue,.22));
    for(int j=-1;j<=1;j++)
    {
        Batch tray;
        FishTray(tray,j!=0,true);
        b.Add(tray,P(79,131*j,124),Yaw(0),.946);
    }
    b.Box(P(4,0,404),P(24,124,49),HullBlue);
    b.Box(P(23,0,404),P(9,116,43),Sailcloth);
    Batch fish;
    Fish(fish,sign,0xf78822);
    b.Add(fish,P(47,0,407),FRotator(0,0,-8),3.38);
    for(int side : {-1,1})
    {
        const P eye(139,188*side,205);
        Strut(b,eye+Up(51),eye,4,HullBlue);
        b.Ball(eye,P(14,15,26),Peach,8,5);
        b.Tube(eye+Up(17),eye+Up(29),19,12,HullBlue,7);
    }
    Net(b,P(-112,-187,214),P(-112,187,214),149,7);
}

void FishPier(Batch& b,P p,double yaw,double scale,Color stripe,Color sign,bool wide)
{
    const double width=wide?541:302;
    Batch pier;
    for(int i=-1;i<=1;i++)
    {
        const P post(179*i,0,0);
        pier.Box(post-Up(39),P(16,width,15),Teak);
        for(int j=-2;j<=2;j++)
        {
            double y=(width-17)*j*.5;
            pier.Tube(P(post.X,y,(Sea-p.Z-58)/scale),P(post.X,y,-25),19,15,0x65373c,7);
            if(j!=2 && i!=0)
                Timber(pier,P(post.X,y,(Sea-p.Z+53)/scale),P(post.X,y+width*.47,-41),7,9,Bark);
        }
    }
    const int n=wide?22:13;
    for(int j=0;j<n;j++)
        pier.Box(P(0,width*(2.*(j+.5)/n-1),-13),P(218,width/n-1,13),j%3?0xc46d3d:0xe69148);
    for(int s : {-1,1})
    {
        for(int t : {-1,1})
        {
            P post(s*206,t*(width-18),0);
            pier.Tube(post-Up(51),post+Up(102),13,11,Bark,7);
            pier.Tube(post+Up(74),post+Up(98),14,13,Sailcloth,7);
            pier.Ball(post+Up(99),P(13,13,8),ReefRed,6,4);
        }
        pier.Hoop(P(226,s*width*.476,-42),Forward(1),49,12,HullBlue,12,5);
    }
    Batch seller;
    MarketStall(seller,stripe,sign);
    pier.Add(seller,P(-26,wide?-263:0,0));
    if(wide)
    {
        Batch second;
        MarketStall(second,0xda4851,Ocean);
        pier.Add(second,P(-26,263,0));
    }
    for(int s : {-1,1}) Strut(pier,P(143,s*width,0),P(143,s*width,615),8,HullBlue);
    P a(143,-width,612),d(143,width,612);
    Cords(pier,a,d,97,3,InkBlue,16);
    const Color flag[]={Rail,ReefRed,Jade,Sailcloth};
    const int flags=wide?17:9;
    for(int j=0;j<flags;j++)
    {
        P mid=Arc(a,d,97,(j+.5)/flags);
        pier.Face(mid-Across(25),mid+Across(25),mid+P(8,6,-57),flag[j%4],Forward(1),true);
    }
    b.Add(pier,p,Yaw(yaw),scale);
}

// Tapered laid strakes meet at the stem. The sheer rises at the bow and
// stern, with an inset deck, thick gunwales, a waterline and brass portholes.
void Hull(Batch& b,Color paint,Color trim)
{
    constexpr double y[]={-421,-343,-181,76,258,368,467};
    constexpr double widths[]={91,146,158,154,122,75,4};
    constexpr double lift[]={35,11,0,0,13,44,89};
    constexpr double beam[]={.64,.84,.93,1.,1.04,1.02};
    constexpr double z[]={-56,12,32,125,141,163};
    const Color wood[]={0x663445,Sailcloth,paint,InkBlue,trim};
    auto at=[&](int i,int j,int side)
    {
        return P(side*widths[i]*beam[j],y[i]*(.82+.036*j),z[j]+lift[i]*j*.2);
    };
    for(int side : {-1,1}) for(int i=0;i<6;i++)
    {
        for(int j=0;j<5;j++)
        {
            P a=at(i,j,side),d=at(i+1,j,side),e=at(i+1,j+1,side),f=at(i,j+1,side);
            b.Quad(a,d,e,f,Blend(wood[j],InkBlue,.16),wood[j],Forward(side));
            if(side<0 && (i==0 || i==5))
            {
                int k=i?6:0;
                b.Quad(at(k,j,-1),at(k,j,1),at(k,j+1,1),at(k,j+1,-1),paint,paint,Across(i?1:-1));
            }
        }
        P a=at(i,5,side),d=at(i+1,5,side);
        Timber(b,a,d,10,9,trim);
        if(side<0) b.Quad(a,d,at(i+1,5,1),at(i,5,1),Teak,0xda9146,Up(1));
        if(i==2 || i==3)
            for(int k=0;k<3;k++)
            {
                double t=(k+.5)/3.;
                P port=a+(d-a)*t-Up(70);
                b.Tube(port-Forward(18*side),port+Forward(side*4),21,21,trim,10);
                b.Disc(port+Forward(4.6*side),Forward(side),15,InkBlue,10);
            }
    }
}

void Trawler(Batch& b)
{
    Hull(b,0x23899b,0xffa34d);
    b.Box(P(0,52,226),P(111,149,66),0xd0373d);
    b.Box(P(0,52,300),P(122,152,11),HullBlue);
    for(int i=-1;i<=1;i++)
    {
        b.Box(P(0,52+i*87,361),P(108,41,61),Sailcloth);
        b.Box(P(0,52+i*87,363),P(112,33,39),0x1c5d79);
        b.Box(P(0,52+i*87,392),P(115,33,6),0x67ced8);
    }
    for(int s : {-1,1}) for(int k : {-1,1})
        b.Box(P(53*s,52+127*k,360),P(43,6,38),Ocean);
    b.Box(P(0,52,429),P(137,157,14),HullBlue);
    b.Tube(P(0,51,437),P(0,51,685),12,9,Sailcloth,8);
    b.Box(P(0,51,611),P(9,119,9),Teak);
    b.Tube(P(0,51,670),P(0,51,701),23,21,ReefRed,8);
    for(int s : {-1,1})
    {
        P tip(0,51+108*s,613);
        Strut(b,tip,P(0,51+106*s,438),2.8,InkBlue);
        b.Ball(tip,P(18),s<0?ReefRed:Jade,8,4);
        b.Tube(P(116*s,51,229),P(116*s,51,277),19,13,Sailcloth,8);
        b.Hoop(P(151*s,51,218),Forward(1),38,10,ReefRed,14,5);
        for(int j=0;j<4;j++) b.Ball(P(151*s,51,218)+Dial(j*UE_DOUBLE_HALF_PI,38),P(11),Sailcloth,6,4);
    }
    // A trawl net hangs off the A-frame above a stern piled with fish.
    for(int s : {-1,1})
    {
        P post=Forward(s*118);
        Strut(b,post+P(0,-169,161),post+P(0,-299,471),12,Rail);
        Strut(b,post+P(0,-363,183),post+P(0,-299,471),12,Rail);
    }
    b.Link(P(-131,-299,471),P(131,-299,471),15,Bark,8);
    Batch net;
    Net(net,P(0,-118,0),P(0,118,0),198,7);
    b.Add(net,P(0,-299,470),Yaw(90));
    for(int side : {-1,1})
    {
        Batch basket;
        FishTray(basket,side>0,true);
        b.Add(basket,P(side*61,-198,166),Yaw(0),1.39);
        for(int k=0;k<3;k++)
            b.Ball(P(145*side,-117-73*k,184),P(23),k%2?Sailcloth:ReefRed,7,4);
    }
    biome::Pennant(b,P(0,51,685),160,ReefRed);
    Cords(b,P(0,52,657),P(0,-299,471),41,4,HullBlue,10);
    Cords(b,P(0,52,657),P(0,388,218),69,4,HullBlue,10);
}

void FloatLine(Batch& b,P p,double s,Color cap)
{
    Batch buoy;
    buoy.Tube(Up(-29),Up(28),31,46,cap,10);
    buoy.Tube(Up(28),Up(59),46,29,Linen,10);
    buoy.Tube(Up(59),Up(99),29,16,cap,10);
    buoy.Tube(Up(94),Up(117),17,15,HullBlue,8);
    buoy.Hoop(Up(130),Forward(1),14,4,HullBlue,8,4);
    b.Add(buoy,p,Yaw(146.),s);
    Wake(b,p,71*s,0xc4fbfa);
}

void PotTrap(Batch& b)
{
    // Half-cylinder willow crab pot with bent ribs and a woven, recessed end.
    constexpr Color willow=0xd28a43;
    b.Box(Up(4),P(39,48,5),Bark);
    for(int k=0;k<=8;k++)
    {
        auto arc=[&](int i,double y)
        {
            double a=i*UE_DOUBLE_PI/8;
            return P(39*FMath::Cos(a),y,7+48*FMath::Sin(a));
        };
        Strut(b,arc(k,-47),arc(k,47),2.7,willow);
        if(k<8)
        {
            for(int j=-2;j<=2;j++) Strut(b,arc(k,j*23),arc(k+1,j*23),2.8,j%2?Bark:Rail);
            for(int s : {-1,1}) b.Face(arc(k,46*s),arc(k+1,46*s),P(0,46*s,7),willow,Across(s));
        }
    }
    for(int s : {-1,1})
    {
        P face(0,48*s,26);
        b.Disc(face,Across(s),15,Bark,9);
        b.Hoop(face,Across(s),15,2.3,Butter,9,4);
    }
    for(int j=0;j<3;j++) b.Hoop(P(0,0,55+4*j),Up(1),18+j,2.9,Linen,10,4);
}

void Harbor(Landscape& land)
{
    Batch& b=land.far;
    FishPier(b,P(3460,2858,103),225,1.44,Lagoon,ReefRed,true);
    FishPier(b,P(3680,-2880,211),130,1.28,0x305a9b,ReefRed,true);
    FishPier(b,P(1175,-2213,29),119,.96,0xe46034,Ocean,false);
    FishPier(b,P(-1390,509,17),-22,1.08,Lagoon,ReefRed,false);
    Batch boat;
    Trawler(boat);
    for(P p : {P(5830,-1490,1.78),P(1980,2415,1.13),P(8290,1610,1.23)})
    {
        P water(p.X,p.Y,Sea);
        b.Add(boat,water,Yaw(p.Y>0?248:127),p.Z);
        Wake(b,water,321*p.Z,0xcdffff);
    }
    for(P p : {P(942,-811,.87),P(904,838,.78),P(2689,632,1.01),P(3740,-693,.89),
               P(5274,-1234,.97),P(6674,1447,1.15),P(7446,-1520,1.13),P(4816,1997,1.22)})
        FloatLine(b,P(p.X,p.Y,Sea),p.Z,p.Y>0?ReefRed:Lagoon);
    Batch trap,fish[2];
    PotTrap(trap);
    for(int i=0;i<2;i++) FishTray(fish[i],i);
    int j=0;
    for(P p : {P(-94,-314,0),P(54,296,0),P(377,-226,0),P(1265,345,14),
               P(2357,-1932,284),P(2827,-1287,284),P(4526,-1410,305),
               P(3376,1235,63),P(4687,717,96),P(5266,117,96)})
    {
        const double yaw=p.Y>0?73.:-60.;
        land.detail.Add(j%3==2?trap:fish[j%2],p,Yaw(yaw),.91);
        land.soft.Shade(p+Up(1.4),77,52,67);
        ++j;
    }
    for(P p : {P(111,-323,0),P(-151,337,0),P(2537,-1918,284),P(3510,1201,63)})
    {
        land.detail.Add(trap,p,Yaw(-28));
        land.soft.Shade(p+Up(1.3),61,57,64);
    }
}


constexpr Color Basalt=0x302956, Amethyst=0x7453ca, Lapis=0x205a99, Glacier=0x86fff6, Orchid=0xff76e5;

void Geode(Batch& b,P p,double r,double yaw,Color heart,Color rim)
{
    // A real concave cut in the rock. The crystal tips lean into a deep,
    // uneven pocket, with bands of agate following the cut's silhouette.
    Batch stone;
    constexpr int n=23;
    constexpr double radius[]={.17,.75,1.,.96,.87,.81,.785,.731,.693,.62,.49,.35};
    constexpr double offset[]={-.91,-.69,-.29,-.042,.11,.165,.187,.183,.159,.091,-.14,-.29};
    const Color bands[]={Basalt,0x40366e,0x563e7c,0x68539b,0x423368,rim,Glacier,heart,
                         Blend(heart,rim,.49),Blend(heart,Basalt,.32),Blend(heart,Basalt,.68)};
    auto ring=[&](int j,int layer)
    {
        double t=j*UE_DOUBLE_TWO_PI/n;
        double f=radius[layer]*(1.+.036*FMath::Sin(5*t)+.049*FMath::Cos(3*t)+.03*FMath::Cos(8*t));
        P v=Dial(t,f)*P(1,.88,1.16);
        return (P(offset[layer]+.043*FMath::Cos(t*6),.11*v.Z,.87)+v)*r;
    };
    for(int j=0;j<n;j++)
    {
        P side=Dial((j+.5)*UE_DOUBLE_TWO_PI/n,1);
        for(int k=0;k<11;k++)
        {
            P normal=k<2?side-Forward(.33):k<5?side+Forward(.67):k<9?Forward(1):Forward(.7)-side;
            Color low=Blend(bands[k],Basalt,(j%3)*.068),high=Blend(low,Glacier,k==6?.37:.073);
            stone.Quad(ring(j,k),ring(j+1,k),ring(j+1,k+1),ring(j,k+1),low,high,normal);
        }
        stone.Face(ring(j,0),ring(j+1,0),P(-.99,0,.87)*r,Basalt,Forward(-1));
        stone.Face(ring(j,11),ring(j+1,11),P(-.38,0,.87)*r,0x201a45,Forward(1));
        const P a=ring(j,9);
        const double length=.30+.08*FMath::Cos(2.43*j);
        const P end=a+Forward(.074*r)-side*(r*length);
        // The local axis of these cut prisms follows the geode wall.
        P u,v;
        (end-a).GetSafeNormal().FindBestAxisVectors(u,v);
        for(int k=0;k<5;k++)
        {
            auto edge=[&](int i)
            {
                const double t=i*UE_DOUBLE_TWO_PI/5;
                return (u*FMath::Cos(t)+v*FMath::Sin(t))*.092*r;
            };
            P left=edge(k),right=edge(k+1),shoulder=a+(end-a)*.66;
            const Color color=j%3?rim:heart;
            stone.Quad(a+left,a+right,shoulder+right*.69,shoulder+left*.69,
                       Blend(color,Basalt,.41),color,left+right);
            stone.Face(shoulder+left*.69,shoulder+right*.69,end,Blend(color,0xdffcff,.38+.1*(k%3)),left+right);
        }
        if(j%3==0 && a.Z>r*.84)
        {
            P root=ring(j,4);
            P drop=root+P(.08,.047,.26+.08*(j%4))*r;
            biome::Gem(stone,root-P(.048,0,.077)*r,drop,r*.063,Amethyst,heart);
        }
    }
    for(int side : {-1,1})
    {
        P bank(.03*r,side*.57*r,.041*r);
        Boulder(stone,bank,P(.51,.43,.42)*r,0x392e6c,side*19.);
        biome::Cluster(stone,bank+P(.14,0,.23)*r,r*(side<0?.55:.68),Basalt,side<0?heart:rim);
        Rosette(stone,bank+P(.36,0,.16)*r,.199*r,.384,0x334395,Glacier);
    }
    b.Add(stone,p,Yaw(yaw));
    Wake(b,p,r*.92,0x95d3f9);
}

void GlowMedusa(Batch& b,P center,double size,double yaw,Color bell)
{
    Batch jelly;
    constexpr int count=12;
    const Color low=Blend(bell,Lapis,.31);
    for(int j=0;j<count;j++)
    {
        auto rim=[&](int i,int k)
        {
            constexpr double radii[]={109,94,84,59,23},z[]={-12,24,61,91,103};
            return Ray(i*UE_DOUBLE_TWO_PI/count,radii[k],z[k]+(i%2 && k==0?13:0));
        };
        const P n=Ray(j*UE_DOUBLE_TWO_PI/count);
        for(int k=0;k<4;k++)
            jelly.Quad(rim(j,k),rim(j+1,k),rim(j+1,k+1),rim(j,k+1),
                       Blend(low,bell,k*.23),Blend(bell,0xf1ffff,.11*k+.09*(j%2)),n+Up(.36));
        jelly.Face(rim(j,4),rim(j+1,4),Up(107),0xd6ffff,Up(1));
        jelly.Face(rim(j,0),rim(j+1,0),Up(9),0x3060bd,Up(-1));
        Strut(jelly,rim(j,0),rim(j+1,0),6,0xcaffff);
        if(j%2==0)
        {
            const P base=rim(j,0)*.73;
            auto tendril=[&](int k)
            {
                return base+P(11*FMath::Sin(j+k*1.163),19*FMath::Sin(j+k*1.76),-k*(22+4*(j%5)));
            };
            for(int k=0;k<6;k++)
                jelly.Tube(tendril(k),tendril(k+1),6-k*.47,5.6-k*.47,Blend(Glacier,bell,k*.14),5,false);
            jelly.Ball(tendril(6),P(7,7,12),0x95fff9,6,3);
        }
        jelly.Ball(rim(j,2),P(6,6,8),0xdbfffd,6,3);
    }
    b.Add(jelly,center,Yaw(yaw),size);
}

void StalactiteFalls(Batch& b,P p,double yaw)
{
    Batch cave;
    // A horseshoe of basalt columns forms an open sea cave. Side flutes
    // of water pour from the dark shelf beneath the mineral overhang.
    for(int j=-4;j<=4;j++)
    {
        double h=1960+121*FMath::Cos(j*1.18)-24*j*j;
        P base(49*j*j-385,208*j,-66);
        cave.Tube(base,base+Up(h*.83),273,209,j%2?0x30285c:0x382e6b,7);
        cave.Tube(base+Up(h*.83),base+Up(h),234,184,0x504195,7);
        Boulder(cave,base+Up(h),P(204,223,171),0x6751b3,11.*j);
        biome::Cluster(cave,base+Up(h+55),315+67*(j%3),0x6049a9,j%2?Glacier:Orchid);
        if(j>=-3 && j<=3)
        {
            P ceiling=base+P(312,0,h-301);
            Boulder(cave,ceiling,P(378,202,238),0x35275d,17.*j);
            for(int k=-1;k<=1;k++)
            {
                P root=ceiling+P(188,k*103,-98);
                const double width=49+18*(k+1);
                biome::Gem(cave,root,root+P(-55,22,-291-96*FMath::Sin(j*3.1+k)),width,
                           0x504aa8,j%2?0x6ac8ff:0x9dedff);
            }
        }
    }
    for(int s : {-1,1})
    {
        for(int j=0;j<5;j++)
        {
            P top(191,399*s+58*(j-2),1443+51*FMath::Cos(j*1.77));
            auto at=[&](int k,double side)
            {
                const double t=k/7.;
                return P(top.X+163*t+51*FMath::Sin(t*2.7),top.Y+side*(32+t*6),top.Z*(1-t)-17*t);
            };
            for(int k=0;k<7;k++)
                cave.Quad(at(k,-1),at(k,1),at(k+1,1),at(k+1,-1),j%2?0x2fc1ef:0x55e3fa,
                          k>4?0xf7fffa:0x769bff,Forward(1));
            if(j%2==0) for(int k=0;k<7;k++) Strut(cave,at(k,1),at(k+1,1),9,Glacier);
            P pool=at(7,0);
            for(int k=0;k<3;k++)
                cave.Ball(pool+P(k*57,29*(k%2),21),P(91,65,64-k*11),0x80f1ff,7,4);
        }
        Boulder(cave,P(452,734*s,17),P(327,273,286),Basalt,14.);
        biome::Cluster(cave,P(501,796*s,200),701,0x5442b3,Orchid);
    }
    b.Add(cave,p,Yaw(yaw));
    Wake(b,p,930,Glacier);
}

void Anemone(Batch& b,P p,double s,Color hue)
{
    Boulder(b,p+Up(3*s),P(39,36,23)*s,0x554885,4);
    for(int j=0;j<9;j++)
    {
        const double a=j*2.4;
        P foot=p+Ray(a,13,17)*s,elbow=p+Ray(a,j%2?21:31,36-j%3*3)*s;
        P tip=elbow+Ray(a+1.2,j%2?12:8,17+5*(j%4))*s;
        b.Tube(foot,elbow,6*s,5*s,Amethyst,5,false);
        b.Tube(elbow,tip,5*s,3*s,hue,5,false);
        b.Ball(tip,P(6,6,8)*s,j%2?Glacier:0xffcaef,6,3);
    }
}

void Caves(Landscape& land)
{
    Batch& b=land.far;
    Geode(b,P(3160,-3020,Sea),813,112,0xce70eb,0x7385fa);
    Geode(b,P(1540,1740,Sea),628,220,0x24d6e1,0x8df2ff);
    Geode(b,P(4690,2160,Sea),717,230,0x9663f4,0xf28df4);
    Geode(b,P(-1770,355,Sea),917,0,0xdf8eff,0x6bd6fe);
    StalactiteFalls(b,P(7000,-2710,Sea),112);
    for(P p : {P(1074,-948,1.18),P(1336,851,.91),P(1861,-1850,1.73),P(2993,2404,1.45),
               P(4198,-1803,1.38),P(5336,-2135,1.76),P(5528,1238,1.07),
               P(7202,1523,1.66),P(8099,-1443,1.85),P(-395,-1328,1.18)})
    {
        const double s=p.Z;
        P foot(p.X,p.Y,Sea+7);
        Boulder(b,foot,P(177,184,146)*s,Basalt,34.);
        biome::Cluster(b,foot+Up(61*s),375*s,Lapis,p.Y<0?Glacier:Orchid);
        Anemone(b,foot+P(-81,32,93)*s,2.43*s,Orchid);
        Anemone(b,foot+P(-18,-103,85)*s,1.83*s,Glacier);
        Wake(b,foot,201*s,0x83fcff);
    }
    // Bell and tentacles share the existing low-amplitude lagoon drift.
    for(P p : {P(1650,1007,383),P(2350,2320,652),P(1780,-1010,236),
               P(3850,-2216,982),P(4480,-2424,671),P(5080,1375,911),
               P(7051,1265,1679),P(7770,-1470,1325),P(6868,-1716,873)})
    {
        const double s=.91+.37*FMath::Cos(p.X*.006);
        GlowMedusa(land.glints,p,s,31.,p.Y>0?0x52c4ee:0xf985ef);
        GlowMedusa(land.glints,p+P(-219,p.Y>0?109:-109,159),s*.61,93.,0x8ce7e9);
    }
    for(P p : {P(23,312,0),P(48,-331,0),P(416,201,0),P(432,-242,0),
               P(2082,544,250),P(2787,-713,250),P(3138,743,250),
               P(3514,1420,905),P(4470,372,947),P(7819,-394,1580)})
    {
        Anemone(land.detail,p,1.18,p.Y>0?Orchid:Glacier);
        Scallop(land.detail,p+P(19,38,2),19,.45,0x8cc5f6);
        land.soft.Shade(p+Up(1.2),56,52,73);
    }
}


constexpr Color NavyStone=0x2c3454, Slate=0x63708f, Flint=0x97a0ba, Standard=0xe83448;

void Sail(Batch& b,P spar,double width,double height,Color stripe)
{
    // Broad strips bow toward the wind, taper at the yard and rise at
    // the clews. The reverse faces keep their own cool reflected colour.
    auto at=[&](int k,int j)
    {
        double v=k/5.,u=j/4.-1.;
        double billow=FMath::Sin(UE_DOUBLE_PI*v)*FMath::Min(.29*width,.191*height);
        return spar+P(9+billow+width*(.059-.047*u*u),u*width*(.78+.22*v),
                      -height*v+v*.11*height*(1-u*u));
    };
    for(int j=0;j<8;j++) for(int k=0;k<5;k++)
    {
        Color band=j==0 || j==7 || k==4?stripe:(j%2?Sailcloth:0xffe7c2);
        P a=at(k,j),d=at(k,j+1),e=at(k+1,j+1),f=at(k+1,j);
        b.Quad(a,d,e,f,Blend(band,HullBlue,.07),band,Forward(1));
        b.Quad(a,d,e,f,Blend(band,HullBlue,.28),Blend(band,HullBlue,.1),Forward(-1));
        if(j==0 || j==7) Strut(b,j?d:a,j?e:f,3.3,Teak);
    }
    const P yard=spar+Forward(11);
    b.Link(yard-Across(width*.96),yard+Across(width*.96),10,Teak,7);
    for(int s : {-1,1})
    {
        b.Ball(yard+Across(s*width*.96),P(13),Rail,7,4);
        Cords(b,yard+Across(s*width*.94),spar+Up(76),12,3,InkBlue,5);
    }
    if(height<100) return;
    P emblem=at(2,4)+Forward(4);
    // A four-point compass rose cut in the livery colours.
    for(int k=0;k<8;k++)
    {
        auto ray=[&](int j){return Dial(j*UE_DOUBLE_PI/4.,width*(j%2?.098:.29));};
        b.Face(emblem+Forward(9),emblem+ray(k),emblem+ray(k+1),k%2?stripe:HullBlue,Forward(1));
    }
}

void Brig(Batch& b,Color trim)
{
    Hull(b,0x793c35,Rail);
    // Raised transom, quarterdeck gallery and brass-trimmed stern lights.
    b.Box(P(0,-313,208),P(117,86,44),0x713337);
    b.Box(P(0,-313,258),P(124,94,11),Rail);
    for(int j=-2;j<=2;j++)
    {
        b.Box(P(44*j,-402,214),P(18,6,27),HullBlue);
        b.Box(P(44*j,-410,214),P(12,4,19),Butter);
    }
    for(int s : {-1,1})
    {
        for(int j=0;j<3;j++)
        {
            P gun(134*s,-151+119*j,188);
            b.Tube(gun-Forward(63*s),gun+Forward(71*s),23,17,InkBlue,9);
            b.Tube(gun+Forward(64*s),gun+Forward(75*s),22,22,Rail,9);
            b.Disc(gun+Forward(75.7*s),Forward(s),14,InkBlue,9);
            b.Box(gun-Forward(37*s)-Up(16),P(41,29,11),Teak);
        }
        for(int j=0;j<4;j++)
        {
            P foot(114*s,-390+56*j,267);
            Strut(b,foot,foot+Up(57),5,Teak);
        }
        Strut(b,P(114*s,-390,321),P(114*s,-220,321),7,Rail);
        P lantern(114*s,-389,345);
        b.Tube(lantern-Up(19),lantern+Up(18),15,20,0xffbc43,8);
        b.Tube(lantern+Up(18),lantern+Up(37),27,5,HullBlue,8);
    }
    const P stem(0,702,357);
    Timber(b,P(0,309,201),stem,10,12,Teak);
    Cords(b,stem,P(0,407,148),34,4,Bark);
    for(int mast=0;mast<2;mast++)
    {
        const double y=mast?192:-132,h=mast?807:982,w=mast?138:166;
        const P tip(0,y,h);
        b.Tube(P(0,y,162),tip,19,11,Teak,9);
        b.Tube(tip-Up(112),tip-Up(67),48,69,Teak,10);
        b.Tube(tip-Up(72),tip-Up(59),74,74,Rail,10);
        biome::Pennant(b,tip-Up(44),181,trim,-1);
        const double length=mast?242:291;
        Sail(b,P(0,y,h-192),w,length,trim);
        Sail(b,P(0,y,h-111),w*.72,79,trim);
        // Belay the shrouds to a collar just beneath the lower sail.
        const P high(0,y,h-204-length);
        b.Tube(high-Up(11),high+Up(11),24,24,Rail,9);
        for(int side : {-1,1})
        {
            const P low(118*side,y,161);
            for(int s : {-1,1}) Strut(b,low+Across(55*s),high+Across(13*s),3,InkBlue);
            const int rungs=mast?7:10;
            for(int k=0;k<rungs;k++)
            {
                const double t=(k+.4)/rungs;
                P center=low+(high-low)*t,edge=Across(55-42*t);
                Strut(b,center-edge,center+edge,2.6,Bark);
            }
        }
    }
    Cords(b,P(0,-390,288),P(0,-132,940),25,4,InkBlue,9);
    Cords(b,P(0,-132,940),P(0,192,783),52,3.5,InkBlue,9);
    const P stay(0,192,797);
    Strut(b,stay,stem,4,InkBlue);
    P tack=stay+(stem-stay)*.951,head=stay+(stem-stay)*.30,clew(0,356,322),mid(43,432,431);
    b.Face(tack,head,mid,Sailcloth,Forward(1),true);
    b.Face(head,mid,clew,0xffe2af,Forward(1),true);
    b.Face(tack,clew,mid,trim,Forward(1),true);
    for(int side : {-1,1}) Strut(b,clew,P(75*side,291,188),3,Bark);
}

void Banner(Batch& b,P p,double w,double length,Color cloth)
{
    const P rod=Across(w*1.24);
    b.Link(p-rod,p+rod,w*.083,Rail,7);
    const P edge=Across(w),hem=p-Up(length*.81)+Forward(w*.18),tail=p-Up(length)+Forward(w*.23);
    b.Quad(p-edge,p+edge,hem+edge,hem-edge,cloth,Blend(cloth,InkBlue,.16),Forward(1));
    b.Face(hem+edge,hem-edge,tail,cloth,Forward(1));
    for(int s : {-1,1}) Strut(b,p+edge*s,hem+edge*s,w*.046,Rail);
    biome::Star(b,p-Up(length*.393)+Forward(w*.16),w*.69,Butter,4);
}

void SeaGate(Batch& b,P p,double scale,double yaw)
{
    Batch wall;
    // A real arched sluice opening between battered bastions. All of the
    // stones and iron bars start below the water, including the gate sill.
    for(int s : {-1,1})
    {
        wall.Box(P(0,406*s,232),P(115,205,276),Slate);
        for(int j=0;j<7;j++) for(int k=0;k<3;k++)
        {
            double y=256+132*k+26*(j%2);
            wall.Box(P(115,y*s,19+j*67),P(9,62,31),Blend(Slate,Flint,.18*((k+j)%3)));
        }
        for(int j=0;j<4;j++) wall.Box(P(126,220*s,36+74*j),P(32,36,34),j%2?Flint:0x7a8ea5);
        // Alternating quoins around the round watch towers.
        const P tower(38,688*s,0);
        double h=s>0?812:681;
        wall.Tube(tower-Up(69),tower+Up(h),231,184,Slate,10);
        for(int j=0;j<8;j++)
        {
            const double z=(j+.5)*h/8;
            const double width=221-42*z/h;
            for(int k=-3;k<=3;k++)
            {
                double a=(k+(j%2)*.5)*UE_DOUBLE_PI/6;
                wall.Box(tower+Ray(a,width,z),P(9,width*.254,h*.058),
                         Blend(Slate,Flint,.09+.12*((j+k+6)%3)),Yaw(FMath::RadiansToDegrees(a)));
            }
        }
        for(double f : {.08,.49,.91,1.})
        {
            P base=tower+Up(f*h);
            wall.Tube(base-Up(22),base+Up(23),254-40*f,252-40*f,NavyStone,12);
            wall.Tube(base+Up(23),base+Up(30),254-40*f,252-40*f,Rail,12,false);
        }
        for(int j=0;j<10;j++)
        {
            double a=j*UE_DOUBLE_PI/5;
            wall.Box(tower+Ray(a,177,h+69),P(29,39,43),Flint,Yaw(36.*j));
            if(j%2==0)
            {
                P slit=tower+Ray(a,207,h*.693);
                wall.Box(slit,P(12,19,81),NavyStone,Yaw(36.*j));
                wall.Box(slit+Ray(a,11),P(4,9,62),j==0?Butter:InkBlue,Yaw(36.*j));
            }
        }
        Banner(wall,tower+P(242,0,h*.465),57,212,s>0?Standard:0x28658f);
        if(s>0)
        {
            wall.Tube(tower+Up(h+12),tower+Up(h+238),193,9,NavyStone,10);
            for(int k=0;k<10;k++)
                Strut(wall,tower+Ray(k*UE_DOUBLE_PI/5,192,h+12),tower+Up(h+238),5,Slate);
        }
        biome::Pennant(wall,tower+Up(h+(s>0?208:0)),225,Standard,s);
    }
    wall.Box(P(0,0,533),P(137,654,68),Slate);
    for(int j=0;j<13;j++)
    {
        auto pt=[&](int k,double radius,double depth)
        {
            return P(depth,0,287)+Dial((k/13.-.5)*UE_DOUBLE_PI,radius);
        };
        const Color color=j%2?0xa3acbf:0x8797af;
        wall.Quad(pt(j,185,145),pt(j+1,185,145),pt(j+1,257,145),pt(j,257,145),color,color,Forward(1));
        wall.Quad(pt(j,185,-118),pt(j+1,185,-118),pt(j+1,185,145),pt(j,185,145),NavyStone,Slate,-Dial((j/13.-.5)*UE_DOUBLE_PI,1));
        // The brick backing follows the curved lintel down to its spring.
        wall.Quad(pt(j,248,116),pt(j+1,248,116),P(116,pt(j+1,248,116).Y,568),
                  P(116,pt(j,248,116).Y,568),NavyStone,Slate,Forward(1));
    }
    for(int j=-4;j<=4;j++)
    {
        const double y=j*40.;
        wall.Box(P(73,y,221),P(9,8,242),InkBlue);
        wall.Box(P(71,y,135),P(12,22,9),NavyStone);
        wall.Box(P(71,y,273),P(12,22,9),NavyStone);
    }
    wall.Box(P(0,0,598),P(156,567,19),NavyStone);
    for(int j=-4;j<=4;j++) wall.Box(P(101,j*109,653),P(49,34,37),Flint);
    for(int j=-1;j<=1;j++) wall.Box(P(150,j*31,517),P(15,16,34-6*j*j),Rail);
    b.Add(wall,p,Yaw(yaw),scale);
    for(int s : {-1,1}) Wake(b,p+Yaw(yaw).RotateVector(Across(688*s*scale)),251*scale,0x97dcf9);
}

void PowderStack(Batch& b)
{
    b.Box(Up(5),P(58,53,5),Teak);
    for(int s : {-1,1})
    {
        b.Box(P(0,52*s,13),P(61,6,14),Bark);
        b.Box(P(54*s,0,13),P(6,45,14),0xcf7939);
    }
    for(int k=0;k<3;k++) for(int x=k-2;x<=2-k;x+=2) for(int y=k-2;y<=2-k;y+=2)
    {
        P p(x*16,y*16,26+23*k);
        b.Ball(p,P(16),0x293350,7,4);
        b.Ball(p+P(-10,-5,11),P(3,4,2),0x9293a6,5,3);
    }
}

void Capstan(Batch& b)
{
    b.Tube(P(0),Up(16),57,51,Teak,10);
    b.Tube(Up(16),Up(67),29,29,Bark,10);
    for(int j=0;j<5;j++) b.Hoop(Up(21+8*j),Up(1),31,4.4,0xf5c07a,10,4);
    b.Tube(Up(67),Up(81),45,39,InkBlue,10);
    b.Tube(Up(81),Up(88),35,25,Rail,10);
    for(int j=0;j<3;j++)
    {
        P d=Ray(j*UE_DOUBLE_PI/3.,68);
        b.Link(Up(73)-d,Up(73)+d,4.6,Teak,6);
    }
}

void ChainCrane(Batch& b,P foot,double yaw,double scale)
{
    Batch crane;
    crane.Tube(Up(-57),Up(181),179,128,Slate,9);
    for(int h : {15,166}) crane.Tube(Up(h),Up(h+27),185-h*.22,180-h*.22,NavyStone,9);
    for(int s : {-1,1})
    {
        P v=Forward(s*68);
        crane.Box(v+Up(381),P(27,24,197),Teak);
        Timber(crane,v+P(0,-104,184),v+Up(407),14,14,Bark);
        Timber(crane,v+Up(369),v+P(0,142,563),14,11,Teak);
        crane.Box(v+P(0,108,573),P(31,212,21),Teak);
        crane.Box(v+P(0,292,573),P(36,17,26),Rail);
    }
    crane.Link(P(-83,265,563),P(83,265,563),26,NavyStone,10);
    crane.Link(P(-117,0,355),P(117,0,355),36,Bark,10);
    biome::Wheel(crane,P(113,0,355),111,NavyStone,Rail,false);
    for(int j=0;j<9;j++) crane.Hoop(P(0,265,526-j*23),j%2?Across(1):Forward(1),16,5,NavyStone,8,4);
    // A short anchor suspended from the winch and clear of the water.
    const P eye(0,265,316);
    crane.Hoop(eye,Forward(1),33,9,Rail,12,4);
    crane.Link(eye-Up(28),eye-Up(179),11,NavyStone,8);
    crane.Link(eye+P(0,-61,-54),eye+P(0,61,-54),10,Rail,7);
    for(int s : {-1,1})
    {
        P tip=eye+P(0,86*s,-124);
        crane.Link(eye-Up(174),tip,12,NavyStone,7);
        crane.Face(tip+Up(36),tip+P(0,31*s,-7),tip+P(0,-36*s,-21),Rail,Forward(1),true);
    }
    b.Add(crane,foot,Yaw(yaw),scale);
    Wake(b,foot,184*scale,0xb2f0ff);
}

void Admiralty(Landscape& land)
{
    Batch& b=land.far;
    Batch red,blue;
    Brig(red,Standard);
    Brig(blue,0x176e9e);
    b.Add(red,P(2040,1120,Sea),Yaw(211),1.02);
    b.Add(blue,P(2190,-3590,Sea),Yaw(111),1.17);
    b.Add(blue,P(6325,2260,Sea),Yaw(245),.91);
    b.Add(red,P(-1440,271,Sea),Yaw(-25),1.19);
    for(P p : {P(2040,1120,308),P(2190,-3590,343),P(6325,2260,294),P(-1440,271,351)})
        Wake(b,p,p.Z,0xc5f9ff);
    SeaGate(b,P(4320,-3540,Sea),1.26,103);
    SeaGate(b,P(4770,3380,Sea),1.08,253);
    ChainCrane(b,P(1690,-851,Sea),149,.97);
    ChainCrane(b,P(6020,-1539,Sea),107,1.34);
    Batch ammo,capstan;
    PowderStack(ammo);
    Capstan(capstan);
    int j=0;
    for(P p : {P(59,-317,0),P(-26,335,0),P(402,277,0),P(2840,-433,54),
               P(3526,462,54),P(3403,-2471,588),P(3716,-2424,588),
               P(4291,1792,749),P(5363,416,461)})
    {
        land.detail.Add(j%3==1?capstan:ammo,p,Yaw(7.+13*j),.88);
        land.soft.Shade(p+Up(.89),69,57,78);
        ++j;
    }
}


} // namespace

void BeachPatch(Batch& b,int course,int variant)
{
    if(course==4)
    {
        Rosette(b,P(0),31,1.33,0x087c6a,0x70dc67,6);
        if(variant==0) Scallop(b,P(14,-22,1.4),21,1.17,Blush);
        if(variant==1) TubeSponge(b,P(0,16,0),P(11,24,38),11,ReefRed,Peach);
        if(variant==2)
        {
            Scallop(b,P(0,18,1),15,.38,0xffb675);
            Scallop(b,P(22,-18,1),14,-.79,0xed8ea8);
        }
    }
    else if(course==5)
    {
        Rosette(b,P(0),33,1.6,0x115665,0x8edc72,7);
        for(int j=-1;j<=1;j++)
        {
            P a(0,j*14,0),d(3,j*21,55+8*j);
            Strut(b,a,d,1.8,Kelp);
            b.Tube(d-Up(17),d+Up(3),5,3,variant==1?0xff8d52:0xffedb3,5);
        }
        if(variant==0) Scallop(b,P(7,-18,1),17,.91,0xfbc8a1);
    }
    else if(course==6)
    {
        const Color low=variant==0?0x613ba6:0x087b9a;
        Rosette(b,P(0),38,.9,low,variant==1?0xfda5ff:0x45f7ea);
        for(int j=-1;j<=1;j++)
        {
            P tip=Ray(2.4*j,24,j?22:46);
            b.Tube(P(0),tip,3,2,0x4b8ba6,5,false);
            b.Ball(tip,P(7,7,11),j?0x8ffff8:0xff86db,6,4);
        }
    }
    else
    {
        Rosette(b,P(0),29,.81,0x14546b,0x36bb90,8);
        Boulder(b,P(11,17,1),P(17,21,13),variant?0x667493:0x497683,33);
        Boulder(b,P(-7,-19,0),P(14,11,9),0x737da1,8);
        if(variant!=2) Rosette(b,Across(-31),21,.33,0x14546b,0x9ddb5b,5);
    }
}

void Coast(Landscape& land)
{
    switch(land.index)
    {
    case 4: Reef(land); break;
    case 5: Harbor(land); break;
    case 6: Caves(land); break;
    case 7: Admiralty(land); break;
    }
}
} // namespace orchard::banks
