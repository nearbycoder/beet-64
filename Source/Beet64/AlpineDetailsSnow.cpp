#include "AlpineDetails.h"

namespace orchard::alpine
{
namespace snow
{
constexpr Color FirGreen=0x107477,Cocoa=0x6f3445,Pine=0x219c85,Taffy=0xed3650,Blue=0x2f71b9;
constexpr Color Drift=0xd4f7ff,Brick=0xac533c,Glow=0xffdf83;

void DriftBank(Batch& b,P base,double size)
{
    b.Ball(base,P(96,77,29)*size,Drift,8,4);
    b.Ball(base+P(36,54,11)*size,P(61,63,26)*size,Snow,8,4);
    b.Ball(base+P(40,-47,9)*size,P(76,61,21)*size,Snow,8,4);
}

void Holly(Batch& b,bool berries)
{
    b.Ball(P(0),P(32,34,9),Drift,7,4);
    for(int j=0;j<7;j++)
    {
        const double a=j*2.4;
        const P tip=Ray(a,j%2?36:28,j%2?22:38);
        Blade(b,P(0),tip,Up(1),11,6,FirGreen,j%2?0x62d5aa:0x29946d);
    }
    if(berries) for(int j=0;j<3;j++) b.Ball(Ray(2.094*j,9,24+5*j),P(9),Taffy,6,4);
    else
    {
        b.Ball(P(-3,5,29),P(17,16,30),Cocoa,7,4);
        for(int j=0;j<6;j++)
        {
            P p=P(-3,5,24)+Ray(2.094*j+.78*(j/3),12,15*(j/3));
            b.Ball(p,P(9,8,12),j%2?0xbb6934:0x91443a,6,3);
        }
        b.Ball(P(-3,5,51),P(17,18,9),Snow,7,4);
    }
}

// A woolly passenger with spotted paws, a bobble hat and ear holes.
void Hare(Batch& b,Color coat)
{
    for(int s : {-1,1})
    {
        b.Ball(P(12,14*s,9),P(22,11,9),Snow,7,4);
        b.Ball(P(-5,s*13,93),P(9,9,31),Drift,7,4,FRotator(-10,0,s*16.));
        b.Ball(P(1,s*13,94),P(5,5,22),0xf39ca9,6,4,FRotator(-10,0,s*16.));
    }
    b.Ball(P(-23,0,24),P(14),Snow,7,4);
    b.Ball(Up(30),P(26,24,28),coat,9,5);
    for(int s : {-1,1}) b.Ball(P(16,20*s,34),P(14,8,10),Drift,7,4,FRotator(-17,0,0));
    b.Ball(P(4,0,65),P(29,30,27),Snow,10,6);
    b.Hoop(Up(48),Up(1),23,6,Honey,10,4);
    b.Tube(P(3,0,78),P(1,0,99),30,12,coat,10);
    Band(b,P(3,0,0),77,84,31,Linen);
    b.Ball(P(2,0,103),P(10),Honey,7,4);
    for(int s : {-1,1})
    {
        b.Ball(P(29,12*s,67),P(4,3,5),Navy,6,4);
        b.Ball(P(26,17*s,59),P(3,6,3),0xff9ba6,6,3);
    }
    b.Ball(P(33,0,62),P(5,5,4),Cocoa,6,4);
}

void Sledge(Batch& b)
{
    for(int s : {-1,1})
    {
        const double y=27*s;
        const Bend runner[]={{{-64,y,4},4},{{57,y,4},4},{{67,y,8},4},{{73,y,18},4},{{69,y,26},4},{{57,y,31},4}};
        Carve(b,runner,6,Across(1),Taffy,Taffy,6);
        for(int j : {-1,1}) b.Link(P(37*j,y,5),P(j*37,y,24),4,Brick,5);
    }
    for(int j=-2;j<=2;j++) b.Box(P(0,j*14,26),P(56,6.5,3),j%2?0xe39043:0xffc467);
    b.Link(P(58,-29,30),P(58,29,30),5,Taffy,6);
    b.Box(P(-23,0,42),P(21,23,13),Pine);
    b.Box(P(-23,0,42),P(4,24,14),Linen);
    b.Box(P(-23,0,42),P(22,4,14),Linen);
    b.Ball(P(22,6,45),P(15,14,16),Taffy,7,4);
    b.Tube(P(23,6,51),P(24,6,67),8,6,Butter,7);
}

void Chalet(Batch& b,Color roof,Color plaster,bool balcony)
{
    // Solid gable ends and continuous eaves, including on the short side
    // seen when looking back from the downhill run.
    b.Box(Up(16),P(199,247,19),Cocoa);
    b.Box(Up(139),P(178,226,110),plaster);
    b.Box(Up(242),P(187,235,12),Cocoa);
    for(int s : {-1,1})
    {
        const double x=s*178;
        b.Face(P(x,-226,247),P(x,226,247),P(x,0,415),plaster,Forward(s));
        for(int t : {-1,1}) b.Box(P(x,219*t,133),P(11,12,114),Brick);
        b.Box(P(0,128*s,322),P(226,167,23),roof,FRotator(0,0,s*35.));
        b.Box(P(0,128*s,351),P(231,171,12),Snow,FRotator(0,0,s*35.));
        b.Link(P(224,0,419),P(224,265*s,233),10,Cocoa,6);
        for(int j=0;j<5;j++)
        {
            P eave(-185+92*j,261*s,236);
            b.Tube(eave,eave-Up(23+14*(j%3)),10,0,0x90dbf0,5);
        }
        Window(b,P(182,s*146,144),44,55,Cocoa,Glow);
        for(int j : {-1,1})
        {
            Batch side;
            Window(side,P(0),38,49,Cocoa,Glow);
            Set(b,side,P(j*87,s*228,141),s*90.);
        }
        b.Box(P(0,s*230,72),P(188,9,8),Brick);
        b.Box(P(180,s*82,140),P(10,7,106),Cocoa);
        b.Box(P(197,s*143,83),P(29,56,13),roof);
        for(int j=-1;j<=1;j++) b.Ball(P(206,s*143+32*j,99),P(19,22,13),j?Pine:Taffy,6,3);
    }
    b.Box(P(181,0,111),P(12,49,83),Cocoa);
    b.Box(P(194,0,108),P(5,39,80),roof);
    Window(b,P(199,0,144),28,29,Cocoa,Glow);
    b.Ball(P(201,27,88),P(7),Butter,6,4);
    b.Link(P(177,0,317),P(195,0,317),47,Cocoa,12);
    b.Disc(P(196,0,317),Forward(1),36,Glow,12);
    for(int s : {-1,1}) b.Link(P(198,26*s,343),P(198,-26*s,291),5,Cocoa,5);
    b.Box(P(-80,130,392),P(34,34,93),Brick);
    b.Box(P(-80,130,481),P(44,44,17),Cocoa);
    b.Box(P(-80,130,499),P(47,47,10),Snow);
    b.Box(P(211,0,13),P(30,77,14),Brick);
    if(balcony)
    {
        b.Box(P(225,0,32),P(59,242,9),Cocoa);
        for(int s : {-1,1})
        {
            b.Box(P(280,155*s,98),P(8,83,9),Brick);
            for(int j=0;j<6;j++) b.Box(P(280,(80+30*j)*s,67),P(7,7,33),Brick);
        }
    }
    Swag(b,P(205,-201,239),P(205,201,239),32,Navy,Taffy,roof,11);
}

void ChaletRow(Batch& b,P p,double yaw,double size,int key)
{
    Batch group,a,barn,hare;
    Chalet(a,key%2?Blue:Taffy,key%2?0xffc17a:0xffe6ae,true);
    Chalet(barn,key%2?Taffy:FirGreen,0xffbd69,false);
    Hare(hare,Taffy);
    Set(group,a,P(0,-104,0),-3,1.);
    Set(group,barn,P(-42,372,0),14,.76);
    Fir(group,P(-82,-488,0),key?682:530,FirGreen,true);
    Fir(group,P(108,-527,0),319,Pine,true);
    Fir(group,P(-224,80,0),547,FirGreen,true);
    Fir(group,P(126,513,0),264,FirGreen,true);
    for(int i=-3;i<=3;i++) DriftBank(group,P(267-9*i*i,i*128,0),.71+.14*(i%3));
    Set(group,hare,P(279,124,0),-20,1.14);
    Set(group,hare,P(243,264,0),41,.84);
    Ledge(b,p,410*size,714*size,yaw,0x4678a5,Drift,0x83dfed);
    Set(b,group,p,yaw,size);
}

// Twin skis on the back, a painted band under the windows, one rider
// peeking over the sill. A narrow neck meets the wheel on the wire.
void Cabin(Batch& b,Color hull,bool rider)
{
    b.Link(P(0),Up(-107),9,Navy,7);
    b.Link(P(0,-13,0),P(0,13,0),19,Navy,8);
    b.Box(Up(-107),P(143,111,16),hull);
    b.Box(Up(-87),P(145,115,10),Snow);
    b.Box(Up(-256),P(136,101,40),hull);
    b.Box(Up(-221),P(138,103,7),Linen);
    b.Box(Up(-297),P(116,87,9),Navy);
    b.Box(Up(-172),P(119,82,49),0x3878a3);
    for(int s : {-1,1})
    {
        for(int j : {-1,1})
        {
            b.Box(P(124*s,88*j,-173),P(9,9,54),Navy);
            b.Box(P(58*s,j*84,-166),P(52,5,42),0x94e8f7);
        }
        b.Box(P(120*s,0,-169),P(6,73,44),0xbef4ff);
        b.Box(P(0,s*92,-170),P(7,7,54),Navy);
        b.Link(P(s*42,103,-247),P(s*42,103,-274),5,Butter,6);
        b.Box(P(-148,33*s,-219),P(6,13,110),Honey,FRotator(-7,0,0));
    }
    if(rider)
    {
        Batch rabbit;
        Hare(rabbit,Pine);
        Set(b,rabbit,P(-43,-88,-247),-90,1.02);
        b.Box(P(-43,-111,-228),P(53,9,16),hull);
    }
}

// A scrap of pack ice at water level. The line runs all the way into
// the dark hole, with the catch already safe in a wooden bucket.
void Fishing(Batch& b,P p,double yaw)
{
    Batch angler,rabbit;
    Hare(rabbit,Blue);
    angler.Ball(Up(-51),P(243,260,64),0x6fd6f5,10,6,FRotator::ZeroRotator,true);
    angler.Ball(Up(-16),P(219,233,44),Snow,10,5,FRotator::ZeroRotator,true);
    Set(angler,rabbit,P(-14,-82,21),54,1.25);
    angler.Disc(P(85,49,27),Up(1),41,0x5083be,10);
    angler.Disc(P(85,49,28),Up(1),32,0x113b71,10);
    angler.Link(P(16,-79,45),P(87,49,168),4,Cocoa,6);
    angler.Link(P(87,49,168),P(85,49,28),1.6,Navy,5);
    angler.Ball(P(85,49,32),P(9),Taffy,6,4);
    angler.Tube(P(-4,91,18),P(-4,91,63),27,32,Brick,8);
    angler.Hoop(P(-4,91,61),Up(1),31,4,Navy,9,4);
    angler.Ball(P(-4,91,70),P(38,13,15),0x42979f,8,4,FRotator(20,27,0));
    angler.Ball(P(24,94,83),P(4),Navy,6,3);
    angler.Face(P(-26,81,64),P(-54,74,41),P(-54,74,83),Pine,Across(1),true);
    DriftBank(angler,P(-91,-28,19),.95);
    Set(b,angler,p,yaw);
}

void Lift(Batch& b)
{
    const P low(716,1810,829),high(3260,1190,2060);
    auto wire=[&](double t){return low+(high-low)*t-Up(585*t*(1-t));};
    for(int i=0;i<24;i++) b.Tube(wire(i/24.),wire((i+1)/24.),7,7,Navy,6,false);
    for(P end : {low,high})
    {
        const P base(end.X,end.Y,end.X==low.X?37:375);
        Ledge(b,base,288,322,0,0x3e70a2,Snow,0x85dfea);
        for(int s : {-1,1})
        {
            const P foot=base+Across(s*125);
            b.Tube(foot,end+Across(s*24),29,17,FirGreen,7);
            b.Link(foot,foot+Up(105),40,Taffy,8);
            b.Link(end-Up(149),end+Across(123*s),14,Navy,6);
            Fir(b,base+P(-105,s*153,0),s>0?336:252,FirGreen,true);
        }
        for(int j=0;j<7;j++)
        {
            auto at=[&](int k,int sign){return base+(end-base)*(k/7.)+Across(sign*(125-101*k/7.));};
            int s=j%2?1:-1;
            b.Link(at(j,s),at(j+1,-s),11,0x35889b,5);
        }
        b.Box(end,P(57,149,28),Taffy);
        b.Box(end+Up(33),P(61,153,12),Snow);
    }
    for(int i=0;i<3;i++)
    {
        Batch cab;
        Cabin(cab,i==1?Taffy:i==0?Blue:0x14ab96,i==1);
        Set(b,cab,wire(.225+.268*i),-9,1.02);
    }
}
} // namespace snow

void Snowcap(Landscape& land,Rims& rim)
{
    using namespace snow;
    Batch& b=land.far;
    Lift(b);
    Fishing(b,P(1480,-846,garden::WaterZ),202);
    Fishing(b,P(8790,1190,garden::WaterZ),-92);
    ChaletRow(b,P(2340,1550,-44),229,.91,0);
    ChaletRow(b,P(5330,-2260,451),111,1.04,1);
    ChaletRow(b,P(7710,-2020,344),130,1.03,2);
    ChaletRow(b,P(3470,-4010,987),72,1.18,3);

    Batch sled,bunny,berries,cone;
    Sledge(sled);
    Hare(bunny,Taffy);
    Holly(berries,true);
    Holly(cone,false);
    rim.Plant(sled,70,-322,37,.96,77);
    rim.Plant(bunny,456,218,-138,.71,36);
    rim.Plant(berries,503,-232,7,1.16,39);
    rim.Plant(cone,-202,371,46,.91,39);
    rim.Plant(bunny,2755,-1430,147,.69,36);
    rim.Plant(sled,3826,-2486,-33,.72,77);
    rim.Plant(bunny,5110,201,224,.69,36);
    rim.Plant(sled,6470,-618,56,.84,77);
    rim.Plant(bunny,7920,511,216,.72,36);
    rim.Scatter(berries,cone,39);
}
}

namespace orchard::alpine
{
namespace toys
{
using namespace snow;
constexpr Color Lacquer=0xc4284e,Aqua=0x34c3b8,Wood=0xe79741;

void Present(Batch& b,P p,double r,Color paper,Color ribbon)
{
    b.Box(p+Up(r*.88),P(1,1,.88)*r,paper);
    b.Box(p+Up(r*1.62),P(1.07,1.07,.18)*r,Blend(paper,Linen,.16));
    b.Box(p+Up(r*.92),P(.21,1.084,.92)*r,ribbon);
    b.Box(p+Up(r*.92),P(1.084,.206,.915)*r,ribbon);
    for(int s : {-1,1})
    {
        const P foot=p+Up(1.81*r);
        const Bend bow[]={{foot,.083*r},{foot+P(0,.41*s,.44)*r,.094*r},
                          {foot+P(0,.64*s,.39)*r,.091*r},{foot+P(0,.69*s,.14)*r,.09*r},
                          {foot+P(0,.21*s,.05)*r,.079*r}};
        Carve(b,bow,5,Forward(1),ribbon,ribbon,5);
    }
    b.Ball(p+Up(r*1.96),P(.16*r),ribbon,6,4);
}

void Key(Batch& b,P p,double h)
{
    b.Link(p,p+Up(.91*h),h*.093,Honey,8);
    for(int s : {-1,1})
        b.Hoop(p+P(0,.29*s,.90)*h,Forward(1),.304*h,.087*h,Honey,12,5);
}

void Bird(Batch& b,Color jacket)
{
    b.Box(Up(9),P(24,17,5),Cocoa);
    b.Ball(Up(30),P(29,21,20),jacket,9,5);
    b.Ball(P(15,0,47),P(20),Linen,9,5);
    b.Tube(P(29,0,46),P(48,0,43),9,1,0xe96d32,7);
    b.Ball(P(-25,0,40),P(17,13,7),Aqua,7,4,FRotator(-30,0,0));
    b.Tube(P(13,0,61),P(10,0,75),16,12,jacket,8);
    Band(b,P(13,0,0),60,63,19,Navy,8);
    b.Ball(P(10,0,76),P(5),Honey,6,3);
    for(int s : {-1,1})
    {
        b.Ball(P(25,s*15,51),P(3,3,4),Navy,6,4);
        b.Ball(P(-6,18*s,31),P(16,5,9),Butter,7,4,FRotator(-15,0,0));
        for(int t : {-1,1})
        {
            b.Link(P(t*15,s*16,9),P(t*15,s*23,9),9,Navy,8);
            b.Disc(P(t*15,s*23.6,9),Across(s),4,Honey,7);
        }
    }
    Key(b,P(-19,0,41),31);
}

void ToyWheels(Batch& b,P c,double reach,Color spoke)
{
    b.Box(c+Up(116),P(126,reach,30),spoke);
    b.Box(c+Up(144),P(131,reach+7,11),Honey);
    for(int s : {-1,1}) for(int i : {-1,1})
    {
        const P hub=c+P(s*116,i*(reach-68),59);
        b.Link(hub-Forward(s*19),hub+Forward(s*19),59,Navy,12);
        b.Link(hub+Forward(s*20),hub+Forward(s*26),47,spoke,12);
        b.Disc(hub+Forward(s*28),Forward(s),27,Linen,10);
        b.Ball(hub+Forward(s*31),P(12),Honey,6,4);
    }
}

void Winder(Batch& b)
{
    ToyWheels(b,P(0),276,Lacquer);
    b.Link(P(0,-254,249),P(0,56,249),98,Taffy,12);
    b.Link(P(0,-262,249),P(0,-238,249),105,Navy,12);
    for(int j=0;j<3;j++) b.Link(P(0,-236+135*j,249),P(0,-221+135*j,249),104,Honey,12);
    b.Link(P(0,-273,249),P(0,-262,249),69,Butter,12);
    b.Box(P(0,141,299),P(117,132,146),Aqua);
    b.Box(P(0,141,450),P(143,155,17),Navy);
    b.Box(P(0,141,471),P(149,151,11),Snow);
    for(int s : {-1,1})
    {
        b.Box(P(119*s,141,335),P(8,86,75),Navy);
        for(int j : {-1,1}) b.Box(P(128*s,141+38*j,335),P(5,33,59),Glow);
        b.Box(P(88*s,-285,128),P(22,25,21),Navy);
        b.Link(P(147*s,-216,53),P(147*s,212,53),9,Honey,6);
    }
    b.Tube(P(0,-139,325),P(0,-139,477),39,65,Navy,9);
    Band(b,P(0,-139,0),454,481,74,Honey);
    Key(b,P(0,138,473),151);
    // Numbered-up gift wagons with an oversized wind-up chick at the back.
    for(int j=0;j<2;j++)
    {
        const P p=Across(521+434*j);
        ToyWheels(b,p,193,j?Blue:Pine);
        b.Link(p-Across(197)+Up(107),p-Across(285)+Up(107),18,Navy,6);
        if(!j)
        {
            Present(b,p+P(6,-84,151),79,Aqua,Linen);
            Present(b,p+P(8,85,151),91,Lacquer,Butter);
        }
        else
        {
            Batch bird;
            Bird(bird,Blue);
            Set(b,bird,p+Up(156),-57,4.3);
        }
    }
}

void Railway(Batch& b)
{
    // A toy viaduct climbs out of the hillside towards the winding house.
    // Both rails are at the wheel contact plane, even under the couplers.
    Batch line,train;
    constexpr double z=619;
    for(int j=-2;j<=3;j++)
    {
        const P p(0,427*j,-z+garden::WaterZ-19);
        Band(line,p,0,151,123,Navy,8);
        line.Tube(p+Up(134),P(0,p.Y,-81),109,71,Lacquer,8);
        for(int k=0;k<4;k++) Band(line,p,173+k*109,209+k*109,107-7*k,Linen,8);
        line.Box(P(0,p.Y,-129),P(131,103,26),Wood);
        if(j!=3) for(int s : {-1,1})
        {
            const P root(89*s,p.Y,-333);
            line.Link(root,root+P(0,209,225),22,Cocoa,6);
            line.Link(root+P(0,427,0),root+P(0,218,225),22,Cocoa,6);
        }
    }
    line.Box(P(0,221,-79),P(157,1135,34),Cocoa);
    line.Box(P(0,221,-67),P(165,1137,9),Honey);
    for(int j=-9;j<=14;j++) line.Box(P(0,94*j,-33),P(159,27,14),j%2?Wood:Brick);
    for(int s : {-1,1}) line.Box(P(s*111,221,-10),P(11,1129,10),Navy);
    Winder(train);
    Set(line,train,P(0,-91,0),0,1.02);
    // The round tunnel mouth sits just in front of the mountain flank.
    line.Box(P(0,-545,164),P(205,109,233),Cocoa);
    line.Link(P(0,-656,359),P(0,-437,359),208,Cocoa,16);
    line.Box(P(0,-435,157),P(161,8,166),Navy);
    line.Link(P(0,-444,316),P(0,-425,316),162,Navy,16);
    for(int i=-5;i<=5;i++)
    {
        const double a=i*.289;
        P arch(181*FMath::Sin(a),-414,318+181*FMath::Cos(a));
        line.Box(arch,P(25,18,25),i%2?Linen:Wood,FRotator(-a*180/UE_DOUBLE_PI,0,0));
    }
    for(int s : {-1,1}) line.Box(P(s*182,-420,142),P(23,24,165),Wood);
    line.Box(P(0,-677,142),P(231,186,222),0x934959);
    line.Box(P(0,-677,388),P(244,207,26),Lacquer);
    line.Box(P(0,-677,417),P(254,212,13),Snow);
    line.Box(P(238,-677,138),P(16,98,106),Pine);
    Star(line,P(262,-677,138),86,Butter,5);
    Set(b,line,P(3700,2740,z),236);
}

void Workshop(Batch& b)
{
    // Peppermint cornices, enormous paddle gears and a gilt key. The open
    // dark recess faces the end of the line like a little train shed.
    b.Box(Up(285),P(316,347,289),0xea8161);
    b.Box(Up(39),P(331,359,41),Cocoa);
    b.Box(Up(514),P(346,379,29),Aqua);
    for(int i=-4;i<=4;i++) b.Box(P(340,78*i,472),P(9,38,17),i%2?Linen:Lacquer);
    for(int s : {-1,1})
    {
        b.Box(P(317,324*s,265),P(19,24,216),Lacquer);
        for(int j=0;j<4;j++) b.Box(P(319,324*s,113+j*99),P(20,26,19),Linen);
        Window(b,P(318,s*228,279),55,115,Cocoa,Glow);
        for(int j=-1;j<=1;j++)
        {
            Batch side;
            Window(side,P(0),67,119,Cocoa,Glow);
            Set(b,side,P(189*j,s*346,294),s*90.);
        }
    }
    b.Box(P(324,0,127),P(14,129,133),Navy);
    b.Link(P(314,0,257),P(339,0,257),129,Navy,16);
    for(int j=0;j<11;j++)
    {
        const double a=(j-5)*.287;
        b.Box(P(346,0,255)+Dial(a,140),P(21,19,17),j%2?Taffy:Linen,FRotator(0,0,a*180/UE_DOUBLE_PI));
    }
    b.Box(Up(561),P(375,396,21),Snow);
    b.Tube(Up(564),Up(773),347,192,Lacquer,8);
    Band(b,P(0),747,782,236,Drift);
    Band(b,P(0),775,981,202,Aqua,8);
    biome::Wheel(b,P(219,0,872),132,Honey,Cocoa,true);
    b.Tube(Up(978),Up(1165),286,58,Blue,8);
    b.Tube(Up(1022),Up(1179),249,52,Snow,8);
    Key(b,Up(1140),233);
    Present(b,P(366,270,0),73,Blue,Butter);
    Present(b,P(397,158,0),51,Lacquer,Snow);
    Fir(b,P(-273,-386,0),649,Pine,true);
    Fir(b,P(198,-464,0),338,FirGreen,true);
}

void MusicBox(Batch& b,P p,double scale,double yaw)
{
    Batch stand,bird;
    Bird(bird,Aqua);
    Band(stand,P(0),0,104,432,Blue,14);
    Band(stand,P(0),68,87,447,Honey,14);
    Band(stand,P(0),104,126,439,Drift,14);
    Band(stand,P(0),116,632,47,Cocoa);
    for(int i=0;i<6;i++)
    {
        const double a=i*UE_DOUBLE_PI/3;
        const P q=Ray(a,306);
        Band(stand,q,111,599,12,Honey,7);
        Set(stand,bird,q+Up(i%2?161:234),90+i*60.,2.91);
    }
    for(int j=0;j<18;j++)
    {
        P a=Ray(j*UE_DOUBLE_PI/9.,472,562),d=Ray((j+1.)*UE_DOUBLE_PI/9.,472,562);
        const Color c=j%2?Linen:Lacquer;
        stand.Face(a,d,Up(861),c,Up(1),true);
        stand.Face(a,d,(a+d)*.5-Up(78),c,a,true);
    }
    stand.Hoop(Up(562),Up(1),474,19,Honey,18,5);
    Star(stand,Up(893),92,Butter);
    Ledge(b,p,536*scale,527*scale,yaw,0x72649a,Drift,0xce95ac);
    Set(b,stand,p,yaw,scale);
}
// Painted wooden bath toy with side paddles, wound to ferry the presents.
void Ferry(Batch& b,P p,double yaw,double scale)
{
    Batch ship,bird;
    Bird(bird,Lacquer);
    ship.Ball(Up(9),P(194,101,65),Blue,12,6,FRotator::ZeroRotator,true);
    ship.Ball(Up(32),P(199,108,29),Taffy,12,5);
    ship.Box(Up(66),P(135,71,12),Linen);
    for(int s : {-1,1})
    {
        const P hub(0,108*s,57);
        ship.Link(hub-Across(s*33),hub+Across(s*14),32,Cocoa,9);
        ship.Hoop(hub,Across(s),53,9,Honey,10,5);
        for(int i=0;i<8;i++)
        {
            FRotator turn(i*45.,0,0);
            ship.Box(hub+turn.RotateVector(Forward(47)),P(23,16,6),Wood,turn);
        }
        ship.Ball(hub+Across(s*17),P(15),Aqua,6,4);
    }
    Set(ship,bird,P(68,2,78),34,1.52);
    Present(ship,P(-49,23,78),41,Aqua,Butter);
    Present(ship,P(-68,-38,78),27,Lacquer,Linen);
    Set(b,ship,p,yaw,scale);
}
} // namespace toys

void Clockwork(Landscape& land,Rims& rim)
{
    using namespace toys;
    Batch& b=land.far;
    Batch factory,bird,gift,holly,spruce;
    Railway(b);
    Ferry(b,P(1410,1040,garden::WaterZ),-124,1.08);
    Ferry(b,P(3813,-1980,garden::WaterZ),68,.88);
    Ferry(b,P(6917,1380,garden::WaterZ),-76,1.34);
    Workshop(factory);
    Ledge(b,P(5175,2140,336),622,705,161,0x855b88,Snow,0xcfa0c2);
    Set(b,factory,P(5175,2140,336),161,1.06);
    MusicBox(b,P(2800,-2920,122),.91,123);
    MusicBox(b,P(8930,2440,1010),1.21,237);
    Bird(bird,Taffy);
    Present(gift,P(0),36,Aqua,Taffy);
    Present(gift,P(-19,64,0),23,Lacquer,Butter);
    Holly(holly,true);
    Holly(spruce,false);
    rim.Plant(bird,474,247,-125,.96,46);
    rim.Plant(gift,82,333,7,.91,90);
    rim.Plant(holly,497,-235,38,.97,39);
    rim.Plant(bird,-271,-344,21,.91,48);
    rim.Plant(bird,1914,-192,-19,.79,48);
    rim.Plant(gift,5280,-894,38,.73,90);
    rim.Plant(bird,6288,703,197,.83,48);
    rim.Plant(gift,6413,-39,37,.74,90);
    rim.Scatter(holly,spruce,39);
}
}
