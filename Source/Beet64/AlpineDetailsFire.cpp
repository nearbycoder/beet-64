#include "AlpineDetails.h"

namespace orchard::alpine
{
namespace foundry
{
constexpr Color Coke=0x381a3a,Copper=0xc25c37,Clay=0xae3941,Iron=0x613144,Orange=0xfa651c;
constexpr Color Glaze=0x18b6bb,Gold=0xffae37,Hot=0xffcf39,Ember=0xf73315,Teal=0x117984;

void Flame(Batch& b,P p,double h)
{
    for(int j=0;j<5;j++)
    {
        const double a=j*UE_DOUBLE_TWO_PI/5;
        const P foot=p+Ray(a,.17*h);
        const P tip=p+Ray(a+.37,.24*h,(j%2?.67:.91)*h);
        Gem(b,foot,tip,.118*h,Ember,j%2?Hot:Orange);
    }
    Gem(b,p+Up(.03*h),p+P(.08,-.06,1.09)*h,.166*h,Orange,Butter);
}

// Enameled amphora. The plump shoulder narrows into a turned foot. Small
// stamped lozenges alternate with the leaves painted around its waist.
void Jug(Batch& b,P p,double h,Color glaze)
{
    constexpr double r[]={.17,.24,.22,.34,.32,.168,.139,.20};
    constexpr double z[]={0,.06,.13,.507,.683,.835,.927,1};
    for(int j=0;j<7;j++)
    {
        const Color c=j==0||j==6?Gold:j==1?Iron:glaze;
        b.Tube(p+Up(z[j]*h),p+Up(z[j+1]*h),r[j]*h,r[j+1]*h,c,12,false);
    }
    b.Disc(p+Up(h),Up(1),.199*h,Coke,12);
    b.Hoop(p+Up(h),Up(1),.195*h,h*.026,Hot,12,4);
    for(int i=0;i<2;i++)
        b.Hoop(p+Up((.466+.23*i)*h),Up(1),h*(.333-.021*i),.017*h,i?Gold:Linen,12,4);
    for(int i=0;i<6;i++)
    {
        const double a=i*UE_DOUBLE_PI/3;
        const P c=p+Ray(a,h*.342,h*.58),u=Ray(a+UE_DOUBLE_HALF_PI,.071*h),v=Up(.081*h);
        b.Quad(c-u,c-v,c+u,c+v,i%2?Gold:Linen,i%2?Linen:Gold,c-p);
    }
    for(int s : {-1,1})
        b.Hoop(p+P(0,.302*s,.794)*h,Forward(1),h*.107,h*.036,Gold,9,4);
}

void Potling(Batch& b)
{
    // A shy kiln sprite hiding inside an unfinished pot.
    b.Tube(P(0),Up(38),22,37,Teal,10);
    b.Hoop(Up(39),Up(1),35,4,Gold,10,4);
    b.Hoop(Up(16),Up(1),28,2,Linen,10,4);
    b.Ball(Up(48),P(29,29,27),Clay,10,6);
    for(int s : {-1,1})
    {
        b.Ball(P(25,11*s,53),P(5,6,8),Coke,7,4);
        b.Ball(P(29,10*s,56),P(2.5),Linen,6,4);
        b.Ball(P(23,24*s,42),P(9,8,7),Orange,7,4);
        b.Hoop(P(0,s*39,31),Forward(1),10,4,Gold,8,4);
    }
    b.Tube(Up(68),Up(78),30,16,Copper,9);
    b.Ball(Up(79),P(9,9,7),Glaze,7,4);
}

void EmberLily(Batch& b,bool bloom)
{
    for(int i=0;i<9;i++)
    {
        const P tip=Ray(i*2.4,42-i*2.5,15+3*i);
        Blade(b,P(0),tip,Up(1),13,8,bloom?Teal:Iron,bloom?Glaze:0xe07c56);
    }
    if(bloom)
    {
        b.Link(Up(8),Up(42),3,Teal,6);
        for(int i=0;i<6;i++) Blade(b,Up(36),Ray(i*1.047,19,57),Up(1),10,5,Ember,0xff9561);
        b.Ball(Up(51),P(7),Butter,6,4);
    }
    else Gem(b,Up(13),Up(56),14,Clay,Orange);
}

void Stack(Batch& b,P p,double h)
{
    b.Tube(p,p+Up(h),h*.148,h*.105,Clay,10);
    for(int i=0;i<5;i++)
    {
        const double t=i*.237+.038;
        Band(b,p,h*(t-.033),h*t,h*(.161-i*.009),i%2?Copper:Iron);
    }
    Band(b,p,.98*h,1.021*h,.126*h,Coke);
    b.Disc(p+Up(h*1.023),Up(1),h*.102,Orange,10);
    for(int i=0;i<10;i++)
    {
        const P q=p+Ray(i*UE_DOUBLE_PI/5,.136*h,.55*h);
        b.Link(q,q+Up(.116*h),.018*h,Gold,5);
    }
}

void Ladle(Batch& b,P p,double yaw,double scale)
{
    Batch works,pot;
    // Bowed spout aims at the mould. Start the pour at the transformed
    // lip, then let the stream fall vertically in the yard's frame.
    const P pivot(-29,-138,862);
    const FRotator tilt(0,0,24);
    const P mouth(0,544,228);
    pot.Ball(P(0),P(238,299,231),Teal,14,8);
    for(int i : {-1,1})
    {
        for(int j=0;j<14;j++)
        {
            auto ring=[&](int k,double z)
            {
                const double f=FMath::Sqrt(1.-z*z/(231.*231.));
                return Ray(k*UE_DOUBLE_TWO_PI/14,f)*P(243,305,1)+Up(i*z);
            };
            const P a=ring(j,81),d=ring(j+1,81);
            pot.Quad(a,d,ring(j+1,107),ring(j,107),Gold,Butter,a+d);
        }
        pot.Link(P(194*i,0,0),P(268*i,0,0),83,Iron,10);
        pot.Link(P(263*i,0,0),P(282*i,0,0),62,Gold,10);
        pot.Ball(P(283*i,0,0),P(14,39,39),Coke,8,4);
    }
    const Bend spout[]={{{0,212,-29},87},{{0,351,13},78},{{0,431,135},59},
                        {{0,475,216},54},{mouth,62}};
    Carve(pot,spout,5,Forward(1),Glaze,Teal,10);
    pot.Hoop(mouth,mouth-spout[3].p,61,12,Gold,12,5);
    pot.Hoop(P(0,-266,27),Forward(1),156,37,Gold,14,6);
    pot.Tube(Up(171),Up(243),221,127,Copper,12);
    Band(pot,P(0),176,203,226,Gold,12);
    pot.Ball(Up(258),P(54,54,41),Iron,10,5);
    for(int i=0;i<9;i++)
    {
        const P q=P(177,0,0)+Dial(i*UE_DOUBLE_TWO_PI/9,154);
        pot.Ball(q,P(24,25,24),i%2?Gold:Linen,7,4);
    }
    works.Add(pot,pivot,tilt);
    for(int s : {-1,1})
    {
        const P foot(pivot.X+s*285,pivot.Y,0);
        works.Tube(foot,foot+Up(896),67,29,Iron,8);
        for(int j=0;j<5;j++)
            Band(works,foot,j*151+53,j*151+82,84-j*9,j%2?Gold:Copper,8);
        Beam(works,foot-Across(245),foot+Up(613),31,26,Iron);
        works.Link(foot+Up(862),foot+P(94*s,0,862),53,Coke,9);
    }
    biome::Wheel(works,pivot+Forward(373),133,Gold,Butter,true);
    const P lip=pivot+tilt.RotateVector(mouth),base(lip.X,lip.Y+98,0);
    const Bend pour[]={{lip,47},{lip+P(0,73,-32),43},{lip+P(0,94,-118),36},
                       {base+Up(424),31},{base+Up(203),49}};
    Carve(works,pour,5,Forward(1),Orange,Hot,10);
    for(int i=-1;i<=1;i++)
    {
        const P off(31,i*12,0);
        works.Tube(pour[2].p+off,pour[4].p+off,6,9,i==0?Butter:Orange,5,false);
    }
    works.Tube(base,base+Up(199),142,219,Iron,12);
    Band(works,base,34,68,177,Copper,12);
    Band(works,base,168,215,244,Coke,12);
    works.Disc(base+Up(217),Up(1),204,Orange,12);
    works.Disc(base+Up(218),Up(1),156,Hot,12);
    for(int j=0;j<12;j++)
    {
        const double a=j*UE_DOUBLE_PI/6;
        works.Tube(base+Ray(a,87,215),base+Ray(a,179,286+21*(j%4)),19,2,Hot,6);
        works.Ball(base+Ray(a,196,172),P(21),Gold,6,4);
    }
    Stack(works,P(-245,-490,0),919);
    Stack(works,P(104,-550,0),638);
    for(int i=0;i<3;i++) Jug(works,P(266,136+128*i,0),i==1?187:134,i%2?Glaze:Clay);
    Ledge(b,p,487*scale,786*scale,yaw,Iron,Copper,Gold);
    Set(b,works,p,yaw,scale);
}

void Workshop(Batch& b,P p,double yaw,double scale)
{
    Batch yard,sprite;
    Potling(sprite);
    // A kiln mouth with pale voussoirs and a bank of firing shelves.
    const P kiln(-83,-174,0);
    yard.Tube(kiln,kiln+Up(533),265,222,Clay,12);
    for(int i=0;i<6;i++)
    {
        const double h=49+91*i;
        Band(yard,kiln,h,h+21,273-8*i,i%2?Copper:Iron,12);
    }
    yard.Tube(kiln+Up(526),kiln+Up(705),237,92,Copper,12);
    Band(yard,kiln,689,778,106,Iron);
    Band(yard,kiln,773,817,123,Gold);
    const P door=kiln+P(244,0,61);
    yard.Box(door+Up(83),P(17,126,91),Coke);
    yard.Link(door+P(-61,0,174),door+P(19,0,174),126,Coke,15);
    for(int i=-4;i<=4;i++)
    {
        const double a=i*UE_DOUBLE_PI/9;
        yard.Box(door+P(23,0,174)+Dial(a,137),P(26,23,16),i%2?Gold:Copper,FRotator(0,0,i*20.));
    }
    for(int j=-1;j<=1;j++)
        Flame(yard,door+P(43,62*j,0),j==0?182:121);
    yard.Box(door+P(33,0,-31),P(103,161,29),Iron);
    for(int s : {-1,1})
    {
        P post(-12,278+219*s,0);
        yard.Box(post+Up(233),P(17,17,237),Iron);
        yard.Ball(post+Up(471),P(23),Gold,8,4);
    }
    for(int i=0;i<3;i++)
    {
        const P shelf(32,279,18+152*i);
        yard.Box(shelf,P(89,234,18),Coke);
        yard.Box(shelf+P(87,0,4),P(6,223,9),Copper);
        for(int j=-1;j<=1;j++)
        {
            const P foot=shelf+P(4,133*j,17);
            if(i==1 && j==0) Set(yard,sprite,foot,6,1.26);
            else Jug(yard,foot,99+((i+j+3)%3)*10,(j+i)%2?Clay:Glaze);
        }
    }
    Stack(yard,P(-275,226,0),1027);
    for(int j=0;j<3;j++)
    {
        const P line(-248,6,716+48*j);
        yard.Link(line-Across(158),line+Across(194),19,j%2?Gold:Iron,7);
    }
    Jug(yard,P(214,203,0),232,Glaze);
    Jug(yard,P(269,33,0),149,Clay);
    Set(yard,sprite,P(105,-423,0),19,1.86);
    Ledge(b,p,465*scale,648*scale,yaw,Coke,Copper,Gold);
    Set(b,yard,p,yaw,scale);
}

void Flume(Batch& b,P a,P d,double height)
{
    const P dir=(d-a).GetSafeNormal(),side=(Up(1)^dir).GetSafeNormal();
    const double length=(d-a).Size();
    const int n=FMath::Max(2,FMath::RoundToInt(length/510));
    for(int j=0;j<=n;j++)
    {
        const P p=a+(d-a)*(double(j)/n),base(p.X,p.Y,garden::WaterZ-16);
        b.Tube(base,p,118,77,Iron,8);
        Band(b,base,77,121,127,Orange,8);
        Band(b,p,-151,-94,110,Copper,8);
        Band(b,p,-27,8,124,Coke,8);
        if(j==n) continue;
        for(int s : {-1,1})
        {
            const P toe=p+side*(63*s)-Up(234);
            Beam(b,toe,toe+dir*(length*.5/n)+Up(208),19,24,Copper);
            Beam(b,toe+dir*(length/n),toe+dir*(length*.5/n)+Up(208),19,24,Copper);
        }
    }
    for(int s : {-1,1})
    {
        const P edge=side*(s*85)+Up(28);
        Beam(b,a+edge,d+edge,16,41,Iron);
        Beam(b,a+edge+Up(38),d+edge+Up(38),20,8,Gold);
    }
    Beam(b,a+Up(29),d+Up(29),74,28,Orange);
    Beam(b,a+Up(56),d+Up(56),46,7,Hot);
    // A molten curtain with a bright core descends from the end trough.
    for(int i=-2;i<=2;i++)
    {
        const P top=d+dir*41+side*(i*31)+Up(37);
        const P toe=top+dir*73-Up(height);
        const Color c=i%2?Hot:Orange;
        const Bend flow[]={{top-dir*46,22},{top,24},{top+dir*53-Up(55),21},{toe,21}};
        Carve(b,flow,4,side,c,Blend(c,Ember,.43),6);
        b.Ball(toe,P(105,101,33),c,7,4);
    }
}

void PottersWheel(Batch& b)
{
    b.Tube(P(0),Up(27),39,27,Iron,10);
    Band(b,P(0),26,34,49,Copper,10);
    Jug(b,Up(33),66,Clay);
    for(int j=0;j<3;j++) b.Ball(Ray(1.77*j,43,5),P(11,16,7),Copper,6,3,Yaw(101*j));
}
} // namespace foundry

void Kiln(Landscape& land,Rims& rim)
{
    using namespace foundry;
    Batch& b=land.far;
    Ladle(b,P(3205,2600,106),239,.99);
    Workshop(b,P(4575,-2855,411),131,1.02);
    Workshop(b,P(8140,-1960,619),147,1.09);
    Workshop(b,P(6990,3260,261),248,.83);
    Flume(b,P(3550,2770,215),P(5540,2740,215),483);
    Flume(b,P(4178,-3078,403),P(1644,-3613,403),671);
    Batch flower,ash,spirit,wheel;
    Potling(spirit);
    PottersWheel(wheel);
    EmberLily(flower,true);
    EmberLily(ash,false);
    rim.Plant(spirit,529,-235,139,1.,51);
    rim.Plant(flower,552,228,0,.89,44);
    rim.Plant(wheel,8,-311,24,.96,57);
    rim.Plant(spirit,2229,462,197,.87,51);
    rim.Plant(wheel,5302,731,3,.96,57);
    rim.Plant(spirit,5805,811,231,.83,51);
    rim.Plant(spirit,1966,-2409,-31,.82,51);
    rim.Plant(wheel,7042,1298,142,.81,57);
    rim.Plant(spirit,8400,-45,-108,.88,51);
    rim.Scatter(flower,ash,45);
}
}

namespace orchard::alpine
{
namespace caldera
{
using foundry::Flame;
using foundry::Copper;
using foundry::Coke;
using foundry::Gold;
using foundry::Hot;
using foundry::Ember;
using foundry::Orange;
constexpr Color Flint=0x302037,Basalt=0x51304b,Slate=0x77405b,Ochre=0xaa4640,Fire=0xff4f14;

void Chain(Batch& b,P a,P d,double drop,int links)
{
    const double w=(d-a).Size()/links;
    auto at=[&](double t){return a+(d-a)*t-Up(drop*4*t*(1-t));};
    for(int j=0;j<links;j++)
    {
        const double t=(j+.5)/links;
        const P tangent=(at(t+.01)-at(t-.01)).GetSafeNormal();
        const P side=(Up(1)^tangent).GetSafeNormal(),v=side^tangent;
        const P axis=side+(j%2?v:-v)*.67;
        b.Hoop(at(t),axis,.62*w,.139*w,j%2?Copper:Ochre,8,4);
    }
}

void Tooth(Batch& b,P root,double length,int s)
{
    const Bend horn[]={{root,length*.18},{root+P(.021,.192*s,.214)*length,.15*length},
                       {root+P(.027,.274*s,.53)*length,.109*length},
                       {root+P(-.09,.238*s,.83)*length,.056*length},
                       {root+P(-.22,.157*s,1)*length,0}};
    Carve(b,horn,5,Forward(1),Orange,Butter,9);
}

void Watchtower(Batch& b,P p,double scale,bool brazier)
{
    Batch tower;
    tower.Tube(P(0),Up(558),164,126,Basalt,8);
    for(int i=0;i<4;i++)
    {
        const double h=i*170+15;
        Band(tower,P(0),h,h+32,184-i*12,Flint,8);
        Band(tower,P(0),h+33,h+41,172-i*12,i%2?Copper:Orange,8);
    }
    for(int i=0;i<8;i++)
    {
        const double a=i*UE_DOUBLE_PI/4;
        const P c=Ray(a,144,270);
        tower.Tube(c-Up(151),c+Up(104),17,10,Ochre,6);
        tower.Tube(c+Up(96),c+Up(173),15,0,Fire,6);
    }
    tower.Tube(Up(552),Up(651),141,213,Flint,8);
    Band(tower,P(0),639,674,221,Copper,8);
    Band(tower,P(0),674,722,199,Flint,8);
    if(brazier)
    {
        tower.Disc(Up(723),Up(1),181,Orange,10);
        Flame(tower,Up(721),262);
        for(int i=0;i<7;i++)
        {
            const P v=Ray(i*UE_DOUBLE_TWO_PI/7);
            tower.Tube(v*181+Up(681),v*210+Up(807),31,0,Slate,6);
        }
    }
    else
    {
        for(int i=0;i<6;i++)
        {
            const P q=Ray(i*UE_DOUBLE_PI/3,122,715);
            tower.Tube(q,q+Up(72+i*28),65,56,i%2?Slate:Basalt,6);
        }
    }
    Set(b,tower,p,0,scale);
}

// The mouth is a separate recessed bowl. The cascade appears through
// the space between its teeth and clears the lip of the shrine below.
void DragonSpout(Batch& b)
{
    b.Ball(P(-33,0,176),P(302,422,353),Basalt,12,7,FRotator::ZeroRotator,true);
    b.Ball(P(206,0,-28),P(168,344,254),Flint,12,6,FRotator::ZeroRotator,true);
    b.Ball(P(289,0,-37),P(144,282,195),0x190e2a,12,6);
    b.Ball(P(327,0,-55),P(126,225,142),Ember,12,6);
    b.Ball(P(363,0,-63),P(109,173,108),Hot,12,6);
    b.Ball(P(219,0,141),P(262,329,122),Slate,12,6,FRotator::ZeroRotator,true);
    for(int s : {-1,1})
    {
        Tooth(b,P(-57,303*s,351),532,s);
        b.Tube(P(-63,275*s,311),P(-32,351*s,429),126,101,Ochre,9);
        const P eye(212,215*s,271);
        b.Ball(eye,P(79,137,82),Flint,10,5,FRotator(0,0,-s*19.));
        b.Ball(eye+Forward(33),P(54,111,62),Hot,10,5,FRotator(0,0,-s*19.));
        b.Ball(eye+Forward(83),P(12,17,44),Coke,7,4);
        b.Tube(eye+P(61,-131*s,22),eye+P(6,183*s,113),38,69,Ochre,6);
        b.Ball(P(445,112*s,157),P(38,68,41),Flint,8,5,FRotator(0,0,s*22.));
        b.Ball(P(467,112*s,159),P(25,48,21),Fire,8,4);
        for(int i=0;i<4;i++)
        {
            P root(46,343*s,191-i*93);
            b.Tube(root,root+P(-84,(276-i*33)*s,161-i*52),99,0,i%2?Ochre:Slate,7);
        }
        for(int j=0;j<3;j++)
        {
            P root(425-39*j,(112+62*j)*s,81);
            b.Tube(root,root+P(24,12*s,-94-38*j),37,0,j==2?Gold:Linen,7);
        }
        b.Tube(P(319,243*s,-221),P(412,258*s,-75),55,0,Gold,7);
        b.Hoop(P(104,409*s,43),Forward(1),91,24,Copper,14,6);
        b.Ball(P(109,411*s,-51),P(31,37,52),Fire,8,4);
    }
    for(int i=-2;i<=2;i++)
    {
        const P base(-66,116*i,487-28*i*i);
        b.Tube(base,base+P(-44,41*i,214-i*i*23),88,0,i%2?Orange:Ochre,7);
    }
    const P gem(251,0,387);
    for(int i=0;i<4;i++)
    {
        const P a=gem+Dial(i*UE_DOUBLE_HALF_PI,i%2?91:142);
        const P d=gem+Dial((i+1)*UE_DOUBLE_HALF_PI,i%2?142:91);
        b.Face(a,d,gem+Forward(74),i%2?Orange:Hot,Forward(1));
    }
}

void Shrine(Batch& b,P base,double yaw,double size)
{
    Batch throne,mask;
    throne.Box(P(-142,0,632),P(274,494,636),Basalt);
    for(int i=0;i<5;i++)
    {
        const double z=i*284;
        throne.Box(P(-101,0,z+35),P(323,552,38),Flint);
        throne.Box(P(-102,0,z+67),P(328,559,9),i==0?Fire:Copper);
    }
    for(int s : {-1,1})
    {
        Watchtower(throne,P(14,629*s,0),1.28,s>0);
        Chain(throne,P(74,609*s,807),P(171,373*s,1145),206,9);
        for(int i=0;i<4;i++)
            throne.Box(P(143,344*s,167+259*i),P(31,47,77),Ochre,FRotator(0,0,32*s));
        const Bend claw[]={{{185,284.*s,2},92},{{265,338.*s,219},71},
                           {{312,329.*s,406},43},{{354,274.*s,578},0}};
        Carve(throne,claw,4,Forward(1),Flint,Orange,8);
    }
    DragonSpout(mask);
    Set(throne,mask,P(132,0,1231));
    const double water=(base.Z-garden::WaterZ)/size;
    for(int i=-2;i<=2;i++)
    {
        const P lip(571,i*51,1139),toe(786-11*i*i,i*71,-water);
        const Bend stream[]={{lip,46},{lip+P(91,6*i,-46),47},
                             {lip+P(162-5*i*i,12*i,-186),43},{toe+Up(597),47},{toe,71}};
        Carve(throne,stream,5,Across(1),i%2?Hot:Orange,i==0?Hot:Ember,8);
        if(i!=-2)
        {
            const P vein=toe+P(49,-28,0);
            throne.Tube(vein+Up(1237+136*i),vein+Up(153),7,14,i%2?Hot:Orange,5,false);
        }
        for(int j=0;j<3;j++)
            throne.Ball(toe+P(46*j,23*i,8-j*3),P(161,119,42),j%2?Orange:Gold,8,4);
    }
    for(int i=0;i<9;i++)
    {
        P v=Ray(i*UE_DOUBLE_TWO_PI/9,206),p=P(803,0,-water)+v;
        throne.Tube(p,p+v*.44+Up(83+73*(i%3)),33,0,i%2?Fire:Hot,6);
    }
    Ledge(b,base,529*size,952*size,yaw,Flint,Slate,Orange);
    Set(b,throne,base,yaw,size);
}

void Ruin(Batch& b,P p,double yaw,double scale,bool intact)
{
    Batch ruin;
    for(int i=-1;i<=1;i++)
    {
        const P q(-92,451*i,0);
        Watchtower(ruin,q,i==0?.74:i>0?1.12:.96,i==0);
        for(int j=0;j<3;j++)
        {
            const P col(108+44*(j%2),i*395+j*84-91,0);
            const double h=129+47*j-35*i;
            ruin.Tube(col,col+Up(h),61,58,j==0?Coke:Basalt,6);
            if(j==1) ruin.Link(col+Up(h),col+Up(h+16),57,Orange,6);
        }
    }
    for(int s : {-1,1})
    {
        const P root(36,441*s,741+64*s);
        for(int j=0;j<(s<0||intact?4:2);j++)
        {
            const double a=(j+.5)*UE_DOUBLE_PI/8;
            const P top(-64,s*427*FMath::Cos(a),734+417*FMath::Sin(a));
            ruin.Box(top,P(119,79,85),j%2?Slate:Basalt,FRotator(0,0,-s*(a*180/UE_DOUBLE_PI)));
            ruin.Box(top+Forward(119),P(7,44,47),Copper,FRotator(0,0,-s*(a*180/UE_DOUBLE_PI)));
        }
        if(intact || s<0) Chain(ruin,root,P(36,0,1082),227,12);
        else Chain(ruin,root,P(41,-383,759),333,17);
    }
    if(intact)
    {
        ruin.Box(P(-61,0,1151),P(139,104,121),Flint);
        Tooth(ruin,P(0,28,1262),228,1);
        Tooth(ruin,P(0,-28,1262),228,-1);
        Star(ruin,P(81,0,1143),89,Gold,6);
    }
    Ledge(b,p,377*scale,741*scale,yaw,Basalt,Slate,Fire);
    Set(b,ruin,p,yaw,scale);
}

void Salamander(Batch& b)
{
    const Bend tail[]={{{-26,0,13},14},{{-45,-10,9},10},{{-56,-28,7},7},
                       {{-46,-46,9},5},{{-28,-46,16},3},{{-19,-38,26},0}};
    Carve(b,tail,6,Up(1),Ochre,Hot,7);
    b.Ball(Up(17),P(37,24,18),Basalt,10,6);
    b.Ball(P(26,0,24),P(26,26,19),Ochre,9,5);
    for(int s : {-1,1})
    {
        b.Ball(P(32,15*s,38),P(10),Gold,7,4);
        b.Ball(P(39,17*s,39),P(5,5,7),Flint,6,4);
        b.Ball(P(43,17*s,42),P(2),Linen,5,3);
        b.Ball(P(48,s*6,28),P(3),Coke,6,3);
        for(int i : {-1,1})
        {
            const P foot(i*21,28*s,6);
            b.Link(P(i*17,11*s,17),foot,7,Ochre,6);
            b.Ball(foot,P(12,7,5),Orange,7,4);
        }
    }
    for(int j=0;j<4;j++)
    {
        P root(-33+12*j,0,24+2*j);
        b.Tube(root,root+P(-9,0,16+3*j),8,1,j%2?Orange:Fire,6);
    }
}

// The immersed guardians echo the shape of the little lizards basking
// up on the lip. Only the face and the plated back break the surface.
void Bath(Batch& b,P p,double yaw,double scale)
{
    Batch sleeper;
    sleeper.Ball(P(0),P(181,119,75),Basalt,12,7,FRotator::ZeroRotator,true);
    sleeper.Ball(P(138,0,39),P(131,114,74),Ochre,12,6,FRotator::ZeroRotator,true);
    sleeper.Ball(P(222,0,19),P(89,96,42),Flint,10,6);
    for(int s : {-1,1})
    {
        const P eye(181,69*s,92);
        sleeper.Ball(eye,P(53,43,34),Copper,8,5);
        sleeper.Ball(eye+P(17,7*s,1),P(39,38,26),Hot,8,5);
        sleeper.Ball(eye+P(45,13*s,3),P(12,14,21),Flint,7,4);
        sleeper.Ball(P(262,s*32,49),P(19,12,11),Ember,7,4);
        Tooth(sleeper,P(88,s*77,57),118,s);
    }
    for(int j=0;j<5;j++)
    {
        const P root(-181+56*j,0,33);
        sleeper.Tube(root,root+P(-58,0,66+j*19),37,0,j%2?Copper:Orange,7);
    }
    for(int i=0;i<13;i++)
    {
        const double a=i*UE_DOUBLE_TWO_PI/13;
        const P q=Forward(58)+Ray(a)*P(254,126,1);
        sleeper.Ball(q,P(14,49,9),i%2?Orange:Hot,7,4,Yaw(i*360./13));
    }
    Set(b,sleeper,p,yaw,scale);
}

void Egg(Batch& b)
{
    for(int j=0;j<9;j++)
    {
        const P base=Ray(j*UE_DOUBLE_TWO_PI/9,38);
        b.Ball(base+Up(6),P(14,13,11),j%2?Slate:Flint,6,3,Yaw(j*40.),true);
    }
    for(int j=0;j<3;j++)
    {
        const P p=Ray(j*UE_DOUBLE_TWO_PI/3,18,j==0?27:20);
        b.Ball(p,P(17,17,j==0?28:21),j==0?Ochre:Basalt,8,5);
        b.Hoop(p,Up(1),16.5,2.6,Fire,8,4);
        b.Ball(p+P(11,3,12),P(5),Orange,6,3);
    }
}
} // namespace caldera

void Crucible(Landscape& land,Rims& rim)
{
    using namespace caldera;
    Batch& b=land.far;
    Shrine(b,P(6620,-2560,698),141,1.05);
    Ruin(b,P(3090,-3650,132),123,.94,true);
    Ruin(b,P(4140,3670,276),238,.86,false);
    Ruin(b,P(10540,787,1034),198,.91,true);
    Bath(b,P(1310,-1040,garden::WaterZ),112,.91);
    Bath(b,P(1430,1140,garden::WaterZ),-156,1.09);
    Bath(b,P(6340,1460,garden::WaterZ),-98,1.25);
    Batch lizard,ember,coal,nest;
    Salamander(lizard);
    foundry::EmberLily(ember,false);
    Egg(nest);
    for(int j=0;j<5;j++)
    {
        P root=Ray(j*1.257,19);
        coal.Tube(root,root+Up(21+8*(j%3)),15,13,Basalt,6);
        coal.Link(root+Up(21+8*(j%3)),root+Up(26+8*(j%3)),12,Orange,6);
    }
    rim.Plant(lizard,471,201,209,.93,67);
    rim.Plant(ember,518,-194,52,1.01,44);
    rim.Plant(nest,-83,313,9,1.06,51);
    rim.Plant(lizard,2203,455,-104,.78,67);
    rim.Plant(nest,2822,-1854,14,.88,51);
    rim.Plant(lizard,4458,-1766,-93,.89,67);
    rim.Plant(nest,3460,1645,-24,.83,51);
    rim.Plant(lizard,5163,1855,153,.82,67);
    rim.Plant(nest,5710,-354,0,.92,51);
    rim.Scatter(ember,coal,44);
}
}
