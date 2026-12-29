#include "AlpineDetails.h"

namespace orchard::alpine
{
namespace polar
{
constexpr Color Indigo=0x38317d, Pearl=0xdaf6ff, Mint=0x51ffe3, Iris=0xa078f8, IrisDark=0x4946a1;
constexpr Color Steel=0x3060a9, Ice=0x70c9fb, Rose=0xfe8eb1, Lucent=0xffe5ad;

void Snowdrop(Batch& b,bool night)
{
    const Color leaf=night?0x227797:0x536cb8,tip=night?Mint:Ice;
    for(int i=0;i<7;i++)
    {
        P end=Ray(i*2.4,i%2?38:29,i%2?18:28);
        Blade(b,P(0),end,Up(1),10,9,leaf,tip);
    }
    for(int j=-1;j<=1;j++)
    {
        P p(j*j*8,19*j,32+(j+1)*9);
        b.Tube(P(0),p,2.7,2.1,leaf,5,false);
        for(int i=0;i<5;i++)
        {
            const P end=p+Ray(i*1.257,13,11+4*(i%2));
            Blade(b,p,end,Up(1),6,3,night?Iris:Ice,night?Rose:Snow);
        }
        b.Ball(p+Up(9),P(5),Lucent,6,3);
    }
}

void Letter(Batch& b,P p,double w)
{
    const P a=Across(w),h=Up(w*.63);
    b.Box(p,P(.14*w,w,.63*w),Pearl);
    const P face=p+Forward(.15*w);
    b.Face(face-a+h,face+a+h,face-h*.33,0x9994e1,Forward(1));
    b.Face(face-a+h+Forward(.2),face+a+h+Forward(.2),face-h*.14+Forward(.2),Snow,Forward(1));
    b.Disc(face+Forward(.5),Forward(1),.17*w,Vermilion,8);
}

void Owlet(Batch& b)
{
    b.Ball(Up(29),P(24,29,25),Pearl,9,5);
    b.Ball(Up(53),P(25,31,24),IrisDark,9,5);
    for(int s : {-1,1})
    {
        b.Ball(P(9,12*s,6),P(14,8,6),Lucent,7,4);
        b.Ball(P(-5,25*s,34),P(14,10,23),Steel,7,4,FRotator(-25,0,0));
        b.Tube(P(0,s*17,63),P(-4,s*29,86),12,0,IrisDark,7);
        b.Ball(P(17,13*s,55),P(9,14,14),Snow,8,5);
        b.Ball(P(25,12*s,55),P(5,7,8),Navy,7,4);
        b.Ball(P(29,12*s,58),P(2.5),Snow,6,3);
    }
    b.Tube(P(23,0,51),P(33,0,43),5,1,Honey,6);
    Letter(b,P(25,0,27),17);
    b.Hoop(P(1,0,39),Up(1),24,3,Mint,10,4);
}

// An elongated lancet with a folded foil inset. The recessed indigo
// border and a raised spine keep the pattern visible in silhouette.
void Lancet(Batch& b,P p,double w,double h,Color col)
{
    for(int i=0;i<2;i++)
    {
        P c=p+Forward(i*4);
        const double f=i?.76:1;
        const Color glass=i?col:Indigo;
        for(int s : {-1,1})
        {
            P bottom=c-Up(h*f),edge=c+Across(w*f*s),top=c+Up(h*f);
            b.Face(bottom,edge,c+Forward(3),glass,Forward(1));
            b.Face(edge,top,c+Forward(3),i?Blend(glass,Snow,s>0?.42:.19):glass,Forward(1));
        }
    }
    b.Link(p+P(8,0,-h*.69),p+P(8,0,h*.69),3.5,Pearl,5);
}

void LanternSpire(Batch& b,P p,double scale,Color glass)
{
    Batch tower;
    tower.Tube(P(0),Up(630),128,97,Steel,8);
    for(int j=0;j<3;j++)
    {
        const double z=j==0?49:j==1?522:613;
        Band(tower,P(0),z,z+33,153-12*j,j==0?Indigo:Pearl,8);
        Band(tower,P(0),z+32,z+42,144-12*j,j==0?Iris:Honey,8);
    }
    for(int i=0;i<6;i++)
    {
        const double a=i*UE_DOUBLE_PI/3;
        const P q=Ray(a,86,656);
        tower.Link(q,q+Up(146),12,Indigo,6);
        tower.Tube(q+Up(116),q+Ray(a,39,221),16,2,Ice,6);
    }
    for(int i=0;i<4;i++)
    {
        Batch pane;
        Lancet(pane,Up(314),48,179,glass);
        Set(tower,pane,Ray(i*UE_DOUBLE_HALF_PI,118),90.*i);
    }
    tower.Ball(Up(731),P(61,61,98),glass,8,5);
    tower.Tube(Up(794),Up(907),172,67,IrisDark,8);
    tower.Tube(Up(829),Up(916),149,60,Pearl,8);
    Gem(tower,Up(897),Up(1108),47,Steel,glass);
    Set(b,tower,p,0,scale);
}

void Crescent(Batch& b,P p,double r)
{
    // Nested arcs taper to two sharp tips, opening on the right.
    Bend moon[15];
    for(int i=0;i<15;i++)
    {
        const double t=i/14.;
        const double a=2.38-4.76*t;
        moon[i]={p+P(0,-FMath::Cos(a),FMath::Sin(a))*r,r*(.012+.218*FMath::Sin(t*UE_DOUBLE_PI))};
    }
    Carve(b,moon,15,Forward(1),Mint,Linen,8);
    b.Link(p+P(0,.36,.91)*r,p+P(0,.36,.24)*r,.018*r,Lucent,5);
    Star(b,p+P(0,.36,.04)*r,.57*r,Lucent,4,.22);
}

void Temple(Batch& b,P p,double yaw,double scale)
{
    Batch shrine;
    for(int i=0;i<4;i++)
    {
        shrine.Box(P(68-22*i,0,19+i*39),P(333-i*17,528-i*34,20),i%2?Pearl:Steel);
        shrine.Box(P(68-22*i,0,29+i*39),P(336-i*17,531-i*34,4),Mint);
    }
    shrine.Box(P(-105,0,461),P(181,337,308),Indigo);
    for(int j=-2;j<=2;j++)
    {
        const double z=544-57*FMath::Abs(j);
        P pane(83,125*j,z);
        Lancet(shrine,pane,65,z-218,j%2?Iris:Mint);
        if(j) shrine.Link(P(105,125*j,187),P(105,125*j,761),15,Steel,6);
    }
    for(int s : {-1,1})
    {
        LanternSpire(shrine,P(-4,512*s,0),s<0?.82:.71,s<0?Mint:Iris);
        for(int j=0;j<3;j++)
        {
            const P foot(208-j*176,305*s,156);
            shrine.Tube(foot,foot+Up(515),52,35,Ice,8);
            for(int k : {3,44,447,483})
                Band(shrine,foot,k,k+25,k<100?65:54,k%2?Indigo:Honey,8);
        }
        shrine.Box(P(-14,177*s,746),P(311,200,27),Steel,FRotator(0,0,s*25.));
        shrine.Box(P(-14,177*s,778),P(315,205,15),Pearl,FRotator(0,0,s*25.));
        shrine.Face(P(293,0,824),P(293,353*s,662),P(293,0,662),Indigo,Forward(1));
        shrine.Link(P(300,0,829),P(300,353*s,659),10,Mint,7);
        for(int j=0;j<4;j++)
        {
            const P edge(297,(78+j*75)*s,651);
            shrine.Tube(edge,edge-Up(38+23*(j%3)),12,1,Ice,6);
        }
        biome::Cluster(shrine,P(183,461*s,0),339-43*s,Steel,Mint);
    }
    shrine.Box(P(1,0,657),P(318,387,18),Pearl);
    Star(shrine,P(307,0,726),75,Lucent,4);
    Band(shrine,P(0),774,874,85,IrisDark);
    Band(shrine,P(0),856,881,112,Honey);
    Crescent(shrine,Up(1043),173);
    Batch owl;
    Owlet(owl);
    for(int s : {-1,1})
    {
        const P foot(317,247*s,115);
        Band(shrine,foot,-2,51,54,Steel,8);
        Band(shrine,foot,50,65,60,Lucent,8);
        Set(shrine,owl,foot+Up(64),-23*s,1.21);
    }
    // Suspended gong with a faceted central boss.
    shrine.Link(P(208,0,638),P(208,0,565),9,Honey);
    shrine.Link(P(187,0,445),P(229,0,445),136,Steel,18);
    shrine.Hoop(P(230,0,445),Forward(1),126,14,Lucent,18,5);
    Star(shrine,P(237,0,445),93,Mint,8);
    shrine.Ball(P(268,0,445),P(29),Pearl,8,4);
    Ledge(b,p,481*scale,773*scale,yaw,0x3155a6,Ice,Mint);
    Set(b,shrine,p,yaw,scale);
}

// Winged envelope sorting towers stand where the mail route climbs
// beyond the treeline. Their horns point back down the valley.
void PostOffice(Batch& b,P p,double yaw,double scale)
{
    Batch house,owl;
    Owlet(owl);
    Band(house,P(0),0,87,353,Indigo,8);
    Band(house,P(0),73,124,332,Pearl,8);
    house.Tube(Up(124),Up(731),305,279,Steel,8);
    for(int j=0;j<8;j++)
    {
        const double a=j*UE_DOUBLE_PI/4;
        P foot=Ray(a,289,94);
        house.Tube(foot,foot+Ray(a,-27,608),26,19,Ice,6);
        if(!j) continue;
        Batch window;
        Lancet(window,P(0),69,207,j%2?Mint:Iris);
        Set(house,window,Ray(a+.393,273,402),j*45.+22.5);
    }
    house.Box(P(296,0,332),P(27,109,205),Indigo);
    house.Box(P(329,0,190),P(82,141,28),Pearl);
    Letter(house,P(338,0,457),113);
    Set(house,owl,P(370,0,216),17,1.68);
    Band(house,P(0),649,708,343,Indigo,8);
    Band(house,P(0),708,738,348,Honey,8);
    house.Tube(Up(737),Up(1037),369,39,IrisDark,8);
    house.Tube(Up(804),Up(1054),311,37,Pearl,8);
    Band(house,P(0),1034,1211,18,Honey,8);
    Letter(house,Up(1193),133);
    for(int s : {-1,1})
    {
        for(int j=0;j<3;j++)
        {
            const P root(0,s*117,1138+j*41),tip(0,s*(261+43*j),1154+72*j);
            Blade(house,root,tip,Forward(1),43,18,Ice,Snow);
        }
        const P elbow(37,s*466,436);
        const Bend horn[]={{{-48,192.*s,301},51},{{0,386.*s,261},42},
                           {elbow,59},{{82,482.*s,552},96},{{114,512.*s,646},142}};
        Carve(house,horn,5,Forward(1),Indigo,Honey);
        const P mouth=horn[4].p,axis=(mouth-horn[3].p).GetSafeNormal();
        house.Hoop(mouth,axis,143,18,Lucent,11,5);
        house.Disc(mouth+axis*2,axis,117,Indigo,11);
        biome::Cluster(house,P(14,s*361,0),276,Steel,Mint);
    }
    Ledge(b,p,535*scale,515*scale,yaw,0x464290,Ice,Iris);
    Set(b,house,p,yaw,scale);
}

void PaperBoat(Batch& b,P p,double yaw,double scale)
{
    Batch boat,owl;
    Owlet(owl);
    for(int s : {-1,1})
    {
        P left(0,-223,106),right(0,223,106),heel(81*s,-126,-27),toe(81*s,126,-27);
        boat.Quad(heel,toe,right,left,Steel,s>0?Mint:Pearl,Forward(s));
        const P ridge(106*s,0,87);
        boat.Face(left,right,ridge,Steel,Up(1),true);
        boat.Face(left,heel,ridge,Pearl,Forward(s),true);
        boat.Face(right,toe,ridge,s>0?Iris:Pearl,Forward(s),true);
        boat.Face(heel,toe,ridge,Ice,Forward(s),true);
        boat.Face(heel,toe,Up(184),Pearl,Forward(s),true);
    }
    Set(boat,owl,P(5,88,80),12,1.41);
    Set(b,boat,p,yaw,scale);
}
// Paired meridian towers along the high route. A long, flared tube in
// three draw sections sits between the two cheeks of the mounting fork.
void Observatory(Batch& b,P p,double yaw,double scale,double elevation)
{
    Batch ledge;
    Band(ledge,P(0),-6,42,392,Indigo,12);
    Band(ledge,P(0),39,57,404,Mint,12);
    ledge.Tube(Up(54),Up(286),335,299,Steel,12);
    Band(ledge,P(0),259,299,365,Pearl,12);
    for(int i=0;i<12;i++)
    {
        const double a=(i+.5)*UE_DOUBLE_PI/6;
        Batch pane;
        Lancet(pane,P(0),47,78,i%2?Mint:Iris);
        Set(ledge,pane,Ray(a,316,161),i*30.+15);
    }
    ledge.Tube(Up(297),Up(381),171,101,Indigo,10);
    ledge.Hoop(Up(379),Up(1),99,19,Lucent,12,5);
    for(int s : {-1,1})
    {
        const P a=Across(s*87)+Up(365),axle=Across(s*111)+Up(537);
        Beam(ledge,a,axle,31,27,Ice);
        ledge.Link(axle-Across(s*53),axle+Across(s*44),39,Honey,10);
    }
    Batch scope;
    scope.Tube(Across(-284),Across(341),43,128,Indigo,12);
    for(int i : {-276,-176,21,183,323})
    {
        const double r=92+.136*i;
        scope.Link(Across(i-12),Across(i+12),r,i<=0?Honey:Ice,12);
    }
    scope.Hoop(Across(341),Across(1),126,18,Lucent,12,6);
    scope.Ball(Across(345),P(113,32,113),Mint,12,6);
    scope.Ball(P(30,371,33),P(23,5,23),Snow,7,4);
    ledge.Add(scope,Up(537),FRotator(0,29,-elevation));
    Batch owl;
    Owlet(owl);
    Set(ledge,owl,P(239,-165,298),14,1.44);
    Ledge(b,p,438*scale,468*scale,yaw,0x334681,Ice,Iris);
    Set(b,ledge,p,yaw,scale);
}
} // namespace polar

void Aurora(Landscape& land,Rims& rim)
{
    using namespace polar;
    Batch& b=land.far;
    Temple(b,P(2760,2130,44),225,.96);
    Temple(b,P(5580,-3300,990),82,1.13);
    PostOffice(b,P(651,-3490,775),54,.92);
    PostOffice(b,P(8580,-1490,1050),151,1.13);
    Observatory(b,P(3430,-3990,1297),51,.93,34);
    Observatory(b,P(7810,2500,1232),252,.81,22);
    Observatory(b,P(-1380,1750,115),-33,1.1,38);
    PaperBoat(b,P(1550,986,garden::WaterZ),219,.94);
    PaperBoat(b,P(1280,-719,garden::WaterZ),115,.65);
    PaperBoat(b,P(9427,80,garden::WaterZ),138,1.12);

    Batch owl,snowdrop,prism,letters;
    Owlet(owl);
    Snowdrop(snowdrop,true);
    biome::Cluster(prism,P(0),66,Steel,Mint);
    for(int i=0;i<3;i++)
    {
        Batch note;
        Letter(note,P(0),28);
        letters.Add(note,P(i*3,4*i,4.3+8*i),FRotator(90,22*i,0));
    }
    for(int s : {-1,1})
        Blade(letters,P(5,34*s,11),P(0,53*s,48),Forward(1),11,6,Iris,Mint);
    rim.Plant(owl,475,221,-141,.93,39);
    rim.Plant(snowdrop,487,-284,11,.91,39);
    rim.Plant(letters,37,-338,27,1.,59);
    rim.Plant(owl,2053,361,148,.85,39);
    rim.Plant(letters,2708,-1970,-5,.82,59);
    rim.Plant(owl,4104,-1132,-107,.99,39);
    rim.Plant(letters,4471,-506,7,.94,59);
    rim.Plant(owl,6771,310,-172,.92,39);
    rim.Plant(owl,8354,504,228,.87,39);
    rim.Scatter(snowdrop,prism,41);
}
}

namespace orchard::alpine
{
namespace icecourt
{
using namespace polar;
constexpr Color Ultramarine=0x36499c,Fur=0x865164,Tuft=0xad625d,Blush=0xe18189,Amber=0xe6a242;

// A carved guardian wearing a pointed brow plate. Long tapering tusks bow
// out from either side of the trunk, clear of both eyes even from below.
void MammothHead(Batch& b,bool statue)
{
    const Color hair=statue?0x50519a:Fur,tip=statue?0x7888d6:Tuft;
    b.Ball(P(0),P(163,204,189),hair,14,8);
    for(int s : {-1,1})
    {
        const P ear(-42,199*s,18);
        b.Ball(ear,P(74,107,126),hair,10,6,FRotator(0,0,-s*17.));
        b.Ball(ear+Forward(33),P(58,82,95),statue?Ice:Blush,9,5);
        b.Hoop(ear+P(21,53*s,-94),Forward(1),32,8,Honey,11,5);
        b.Ball(ear+P(21,53*s,-125),P(13,13,22),Mint,7,4);
        b.Ball(P(147,s*91,15),P(26,34,44),statue?Lucent:Linen,9,5);
        b.Ball(P(169,s*86,11),P(17,19,28),Navy,8,5);
        b.Ball(P(182,s*80,24),P(8),Snow,6,4);
        b.Ball(P(136,s*121,-33),P(13,28,14),statue?Ice:Blush,8,4);
        const Bend tusk[]={{{115,88.*s,-59},38},{{174,117.*s,-112},34},
                           {{216,177.*s,-140},29},{{247,242.*s,-129},23},
                           {{261,279.*s,-94},16},{{270,297.*s,-42},8},{{265,300.*s,4},0}};
        Carve(b,tusk,7,Forward(1),0xffcd77,Snow,9);
        b.Tube(P(157,s*103,-83),P(184,s*128,-120),41,38,Honey,8);
        for(int j=0;j<5;j++)
        {
            const double y=(28+33*j)*s;
            b.Tube(P(122-8*j,y,126-j*8),P(181-15*j,y,54-j*5),41,4,j%2?hair:tip,7);
            b.Tube(P(45,132*s,14-13*j),P(82,(186-7*j)*s,-124-17*j),47,0,tip,7);
        }
    }
    const Bend trunk[]={{{132,0,0},66},{{181,0,-53},57},{{195,0,-133},48},
                        {{199,-12,-201},42},{{209,-47,-246},38},{{226,-101,-255},35},
                        {{251,-137,-231},31},{{270,-144,-190},36}};
    Carve(b,trunk,8,Forward(1),hair,tip,10);
    for(int j=1;j<=3;j++)
    {
        const P a=trunk[j-1].p,d=trunk[j].p;
        b.Hoop((a+d)*.5,d-a,trunk[j].radius+4,4,Blend(hair,tip,.28),10,4);
    }
    const P snout=trunk[7].p,n=(snout-trunk[6].p).GetSafeNormal();
    b.Disc(snout+n*1.5,n,22,Navy,10);
    b.Hoop(snout,n,30,8,statue?Honey:Blush,10,5);
    if(statue)
    {
        Band(b,P(0),96,129,187,Amber,12);
        Band(b,P(0),126,144,185,Honey,12);
        for(int j=0;j<10;j++)
        {
            const double a=j*UE_DOUBLE_PI/5;
            P v=Ray(a,186,129),t=Ray(a+UE_DOUBLE_HALF_PI,57);
            const P apex=v+Ray(a,16,j%2?58:101);
            b.Face(v-t,v+t,apex,Lucent,v,true);
            b.Ball(apex,P(14),Mint,6,4);
        }
        Lancet(b,P(192,0,106),58,79,Mint);
    }
    else
    {
        for(int i=-2;i<=2;i++)
            b.Ball(P(70,47*i,147-11*i*i),P(58,43,66),i%2?Tuft:Fur,8,5,FRotator(22,i*15.,0));
    }
}

void Calf(Batch& b)
{
    Batch head;
    MammothHead(head,false);
    b.Ball(P(-82,0,155),P(214,157,138),Fur,12,7);
    for(int s : {-1,1})
    {
        for(int j : {-1,1})
        {
            P foot(-83+j*119,83*s,0);
            b.Tube(foot,foot+Up(146),51,58,Fur,9);
            for(int i : {-1,0,1})
                b.Ball(foot+Ray(.47*i,43,11),P(12,14,15),Lucent,7,4);
        }
        for(int j=0;j<7;j++)
        {
            P p(-230+49*j,s*111,188);
            b.Tube(p,p+P(-13,23*s,-111+14*(j%3)),44,0,j%2?Tuft:Fur,7);
        }
        b.Box(P(-93,s*145,164),P(107,9,73),Ultramarine);
        b.Box(P(-93,s*154,103),P(109,7,11),Honey);
        for(int j=-2;j<=2;j++)
            b.Box(P(-93+39*j,s*158,161),P(12,5,14),j%2?Ice:Pearl,FRotator(45,0,0));
    }
    b.Ball(P(-96,0,257),P(137,148,54),Steel,11,5);
    b.Hoop(P(26,0,225),Forward(1),112,15,Ice,15,5);
    Set(b,head,P(64,0,245),0,.63);
    const Bend tail[]={{{-254,0,165},13},{{-303,0,143},10},{{-317,0,81},7},{{-344,0,59},12}};
    Carve(b,tail,4,Across(1),Tuft,Fur,7);
    b.Ball(P(-343,0,59),P(19,19,31),Fur,7,4);
}

void Arch(Batch& b,P base,double yaw,double size)
{
    Batch hall,guardian;
    MammothHead(guardian,true);
    for(int s : {-1,1})
    {
        const P foot(0,482*s,0);
        hall.Box(foot+Up(435),P(202,158,439),Steel);
        for(int j=0;j<4;j++)
        {
            const double z=28+226*j;
            hall.Box(foot+Up(z),P(223,176,24),j%3?Ultramarine:Pearl);
        }
        for(int i : {-1,1}) hall.Link(foot+P(193,117*i,64),foot+P(193,117*i,829),23,Ice,7);
        Lancet(hall,foot+P(239,0,409),92,333,Mint);
        const Bend horn[]={{{83,527.*s,37},86},{{93,682.*s,208},75},{{104,738.*s,417},54},
                           {{118,711.*s,618},33},{{153,614.*s,823},0}};
        Carve(hall,horn,5,Forward(1),Ice,Pearl,9);
        biome::Cluster(hall,foot+P(73,s*154,0),387,IrisDark,Ice);
        for(int j=0;j<8;j++)
        {
            const double a=(j+.5)*UE_DOUBLE_HALF_PI/8.;
            P v(0,378*s*FMath::Cos(a),532+378*FMath::Sin(a));
            hall.Box(v,P(195,67,39),j%2?Indigo:Steel,FRotator(0,0,-s*a*180/UE_DOUBLE_PI));
            hall.Box(v+Forward(196),P(9,56,32),j%2?Ice:Pearl,FRotator(0,0,-s*a*180/UE_DOUBLE_PI));
        }
    }
    hall.Box(Up(872),P(269,664,67),Ultramarine);
    hall.Box(Up(924),P(285,689,21),Honey);
    hall.Box(Up(963),P(295,712,24),Pearl);
    for(int j=-3;j<=3;j++)
    {
        const P toe(-111,176*j,965);
        Gem(hall,toe,toe+P(-43,26*j,981-157*FMath::Abs(j)),128,Steel,Ice);
    }
    Set(hall,guardian,P(168,0,1260),0,1.74);
    Ledge(b,base,483*size,953*size,yaw,0x5556ad,Pearl,Ice);
    Set(b,hall,base,yaw,size);
}

void Sentinels(Batch& b,P p,double yaw,double scale)
{
    Batch ledge,calf;
    Calf(calf);
    Set(ledge,calf,P(20,210,0),-42,1.);
    if(p.X<4000) Set(ledge,calf,P(172,-201,0),27,.72);
    else
    {
        const P pole(107,-252,0);
        ledge.Link(pole,pole+Up(643),13,Ultramarine,7);
        ledge.Ball(pole+Up(647),P(29),Honey,7,4);
        ledge.Box(pole+P(0,0,461),P(9,111,127),Indigo);
        Star(ledge,pole+P(11,0,471),79,Pearl,6);
        for(int i=-1;i<=1;i++)
            ledge.Face(pole+P(0,74*i-37,336),pole+P(0,74*i+37,336),pole+P(0,74*i,256),Ice,Forward(1),true);
        for(int i=0;i<3;i++) ledge.Link(pole+Up(59+32*i),pole+Up(76+32*i),22,Lucent,8);
    }
    LanternSpire(ledge,P(-231,-160,0),.93,Lucent);
    for(int i=-2;i<=2;i++)
        biome::Cluster(ledge,P(-198,226*i,0),257+127*(i%2),Ultramarine,Mint);
    Ledge(b,p,456*scale,658*scale,yaw,0x5256ae,Pearl,Ice);
    Set(b,ledge,p,yaw,scale);
}

// Long crystal barges with a carved narwhal at the rising stem.
void Voyager(Batch& b,P p,double yaw,double scale)
{
    Batch boat;
    boat.Ball(Up(-12),P(98,251,87),Indigo,11,6,FRotator::ZeroRotator,true);
    for(int s : {-1,1})
    {
        const Bend hull[]={{{0,-265,112},12},{{59.*s,-180,62},14},{{87.*s,0,56},14},
                           {{59.*s,180,62},14},{{0,273,134},11}};
        Carve(boat,hull,5,Up(1),Ice,Lucent,7);
        for(int j=-2;j<=2;j++)
        {
            const P shield(s*(103-5*j*j),68*j,33);
            boat.Link(shield-Forward(s*37),shield,33,Steel,9);
            boat.Disc(shield+Forward(s),Forward(s),27,j%2?Pearl:Ice,9);
            boat.Ball(shield+Forward(s*3),P(8),Honey,6,3);
        }
    }
    const Bend stem[]={{{0,154,24},44},{{0,239,59},36},{{0,267,118},35},{{0,293,127},39}};
    Carve(boat,stem,4,Forward(1),Ice,Pearl);
    boat.Ball(P(0,293,131),P(47,54,44),Ice,9,5);
    boat.Tube(P(0,325,142),P(0,431,188),18,0,Lucent,8);
    for(int s : {-1,1}) boat.Ball(P(42*s,299,141),P(7),Indigo,7,4);
    for(int j=-1;j<=1;j++) biome::Cluster(boat,P(0,j*97,53),j?104:168,Steel,Mint);
    const Bend tail[]={{{0,-148,22},43},{{0,-227,49},35},{{0,-248,98},27},{{0,-241,146},14}};
    Carve(boat,tail,4,Forward(1),Indigo,Ice);
    for(int s : {-1,1}) Blade(boat,P(0,-239,132),P(71*s,-240,191),Across(1),33,14,Steel,Pearl);
    Set(b,boat,p,yaw,scale);
}

void Panel(Batch& b)
{
    // Enamel relief on the outside end of the wall. Two thin sheets,
    // a fold line and the tusks are the only depth on this little panel.
    const P f=Forward(1);
    b.Box(Up(242),P(.9,142,218),Indigo);
    for(int s : {-1,1})
    {
        b.Box(P(1.5,136*s,242),P(.98,8,226),Pearl);
        b.Box(P(1.5,0,242+s*217),P(.98,148,7),Ice);
        for(int i=0;i<6;i++)
        {
            P p(2,113*s,66+i*70);
            b.Face(p-Across(s*18),p-Up(18),p+Up(18),i%2?Ice:Mint,f);
        }
        b.Face(P(2,0,65),P(2,110*s,255),P(2,0,425),s<0?IrisDark:Steel,f);
        const Bend tusk[]={{{9,17.*s,193},8},{{10,48.*s,177},8},
                           {{11,77.*s,195},6},{{10,83.*s,245},0}};
        Carve(b,tusk,4,f,Lucent,Snow,5);
        b.Disc(P(4,49*s,259),f,27,Ice,9);
    }
    b.Disc(P(5,0,250),f,57,Pearl,12);
    for(int s : {-1,1}) b.Disc(P(6,28*s,245),f,7,Indigo,7);
    b.Box(P(6,0,198),P(1,10,42),Pearl);
    Star(b,P(6,0,354),38,Mint,4);
    Star(b,P(6,0,91),24,Lucent,4);
}
} // namespace icecourt

void Glacier(Landscape& land,Rims& rim)
{
    using namespace icecourt;
    Batch& b=land.far;
    Arch(b,P(5630,2720,995),213,1.15);
    Sentinels(b,P(1260,-3080,345),125,.91);
    Voyager(b,P(1420,-817,garden::WaterZ),-43,.76);
    Voyager(b,P(1370,1020,garden::WaterZ),259,.66);
    Voyager(b,P(6200,1040,garden::WaterZ),219,.91);
    Sentinels(b,P(3090,3500,521),264,.69);
    Sentinels(b,P(5390,-2680,1057),109,.97);
    Sentinels(b,P(9650,1820,1400),232,.84);

    Batch panel,blossom,shards,calf;
    Panel(panel);
    for(const auto& plot : rim.course.plots)
    {
        if(plot.kind!=garden::Ground::Wall) continue;
        for(int side : {-1,1})
            Set(land.detail,panel,Vec(plot.p)+P((plot.extent.x+2)*side,0,-527),side>0?0:180);
    }
    Snowdrop(blossom,false);
    for(int i=-1;i<=1;i++)
    {
        const P root=Across(i*14);
        Gem(shards,root,root+P(-7,15*i,54-21*i*i),12,Indigo,Ice);
    }
    Calf(calf);
    rim.Plant(calf,68,311,-142,.17,346);
    rim.Plant(blossom,494,238,-118,1.11,39);
    rim.Plant(blossom,507,-231,43,.89,39);
    rim.Plant(calf,1985,-409,114,.16,346);
    rim.Plant(calf,4508,581,227,.17,346);
    rim.Scatter(blossom,shards,41);
}
}
