#include "BiomeArtModels.h"

namespace orchard::biome
{
namespace
{
// Every landmark is built in a local frame. A single optional rotor uses
// Scene::Animate's existing axle, so it costs no additional scene ticks.
struct Workshop
{
    Batch still, turning;
    P axle=P(0);
};

void Puffs(Batch& b,P p,double scale,Color col)
{
    for(int k=0;k<6;k++)
    {
        double radius=(73+17*k)*scale;
        b.Ball(p+P(12*k,-16*k*k,109*k)*scale,P(radius,radius*1.24,radius),Blend(col,Snow,k*.10),8,5);
    }
}

void Window(Batch& b,P p,double s,Color frame,Color pane)
{
    b.Box(p,P(13,73,107)*s,frame);
    b.Box(p+Forward(13*s),P(6,52,83)*s,pane);
    b.Box(p+Forward(20*s),P(5,62,9)*s,frame);
    b.Box(p+Forward(20*s),P(5,6,88)*s,frame);
    b.Box(p-Up(108*s),P(27,89,12)*s,frame);
}

void Ciderworks(Workshop& w)
{
    Batch& b=w.still;
    constexpr Color plum=0x63233c, ruby=0xe52435;
    b.Box(P(-55,65,382),P(347,543,382),0xffb94d);
    for(int j : {38,375,720}) b.Box(P(-55,65,j),P(374,561,26),plum);
    for(int k=-2;k<=2;k++)
    {
        b.Box(P(299,65+243*k,380),P(16,18,354),0xa23531);
        Window(b,P(314,65+k*211,549),.69,plum,Butter);
    }
    b.Box(P(-55,65,796),P(437,615,61),ruby);
    b.Box(P(-55,65,873),P(376,553,39),0xfc6046);
    for(int s : {-1,1})
    {
        P foot(-155,433*s,894);
        const double h=s>0?527.:361.;
        b.Tube(foot,foot+Up(h),98,82,plum,10);
        for(int i=0;i<3;i++) b.Link(foot+Up(h*(i+.32)/3.),foot+Up(h*(i+.76)/3.),103,0xf37832,10);
        b.Tube(foot+Up(h-30),foot+Up(h+35),117,116,Honey,10);
        Puffs(b,foot+Up(h+62),s>0?1.25:.78,0xffdfb8);
    }
    // The two lobes, pinched stem and paper-cut leaves read as an apple
    // even from the opposite shore.
    for(int s : {-1,1})
    {
        b.Ball(P(81,s*97,1160),P(247,217,267),ruby,12,8,FRotator(0,0,12*s));
        Blade(b,P(99,0,1473),P(125,s*256,1570+s*51),Forward(1),85,39,0x145736,0x8eda37);
    }
    b.Tube(P(73,0,1320),P(96,-48,1575),38,28,plum,8);
    b.Ball(P(287,125,1291),P(29,66,82),0xffaa87,8,5,FRotator(0,0,21));
    // Double rims with projecting buckets and brass nails.
    w.axle=P(487,-218,414);
    b.Link(P(253,-218,414),w.axle,69,plum,10);
    Wheel(w.turning,Forward(62),415,plum,Honey,false);
    Wheel(w.turning,Forward(-62),415,Bark,0xc0682d,false);
    for(int i=0;i<12;i++)
    {
        P v=Dial(i*UE_DOUBLE_PI/6,396);
        w.turning.Box(v,P(108,68,22),i%2?Oak:0xd4823d,FRotator(0,0,i*30));
        w.turning.Ball(Forward(111)+v,P(16),Butter,6,4);
    }
    b.Tube(P(430,400,11),P(430,400,281),174,178,Oak,12);
    for(int k : {61,222}) b.Link(P(430,400,k),P(430,400,k+24),187,plum,12);
    for(int k=0;k<6;k++) b.Ball(P(430,400,280)+Ray(k*2.4,96,19*(k%2)),P(68),ruby,8,5);
}

void Cove(Batch& b)
{
    // Two gigantic antler corals cradle a breaching, striped reef fish.
    for(int s : {-1,1})
    {
        P foot(0,s*599,0);
        Coral(b,foot,s>0?1410:1080,s>0?0xff5360:0xff8465);
        Coral(b,foot+Forward(204)+Across(130*s),625,s>0?0xefa3ff:0xd457dd);
        Palm(b,foot-Forward(268)-Across(s*196),s>0?1280:1560);
        b.Ball(foot+P(113,0,26),P(364,295,151),0xffac72,8,5,FRotator::ZeroRotator,true);
        Star(b,foot+P(228,0,321),159,Honey,5,.41*s);
    }
    const P center(369,-73,1108);
    Batch fish;
    fish.Ball(P(0),P(141,328,206),0xff6a29,14,8);
    for(int s : {-1,1})
    {
        fish.Ball(P(0,-345,s*86),P(46,139,91),0xffb72d,8,5,FRotator(0,0,29*s));
        fish.Ball(P(0,5,s*178),P(46,135,75),0xffad36,9,5);
        fish.Ball(P(0,s*114,0),P(140,58,203),Linen,10,6);
        fish.Ball(P(105*s,198,46),P(21,48,52),Navy,9,5);
        fish.Ball(P(123*s,211,61),P(7,16,16),Snow,6,4);
        fish.Ball(P(127*s,-23,-42),P(31,114,48),0xffbf34,8,5,FRotator(0,0,-29));
    }
    b.Add(fish,center,FRotator(0,0,-21));
    for(int j=0;j<5;j++)
    {
        P p=center+P(-10,379+j*21+68*FMath::Sin(j*3.42),126+109*j);
        b.Hoop(p,Forward(1),j%2?31:51,9,0xd1ffff,10,4);
    }
}

void Beacon(Batch& b)
{
    for(int i=0;i<5;i++)
    {
        b.Tube(Up(i*216),Up((i+1)*216),314-i*27,314-(i+1)*27,i%2?Linen:Vermilion,14,false);
        Window(b,P(317-i*27,0,107+i*216),.58,Navy,Butter);
    }
    b.Tube(Up(1057),Up(1155),276,299,Navy,14);
    b.Hoop(Up(1165),Up(1),286,15,Honey,18,5);
    b.Hoop(Up(1280),Up(1),272,12,Navy,18,5);
    b.Tube(Up(1156),Up(1462),158,155,0xffed7e,14);
    for(int k=0;k<12;k++)
    {
        P p=Ray(k*UE_DOUBLE_PI/6);
        b.Link(p*272+Up(1164),p*272+Up(1281),10,Navy,5);
        if(k%2) b.Link(p*165+Up(1164),p*165+Up(1468),14,Navy,6);
    }
    b.Tube(Up(1440),Up(1492),246,260,0x243459,14);
    b.Tube(Up(1492),Up(1690),262,22,Vermilion,14);
    b.Ball(Up(1696),P(41),Honey);
    Pennant(b,Up(1662),314,Lagoon,-1);
    // A small keeper's cottage, with a shingled half-hip roof.
    b.Box(P(39,-451,161),P(207,252,165),Linen);
    for(int s : {-1,1})
    {
        b.Box(P(36,-451+s*148,397),P(241,183,29),Navy,FRotator(0,0,s*30.));
        const P gable(39+207*s,-451,319);
        b.Face(gable-Across(255),gable+Across(255),gable+Up(158),Linen,Forward(s));
    }
    Window(b,P(250,-451,155),1,Navy,Butter);
    for(int j=0;j<3;j++) b.Box(P(377,48,17+j*34),P(178-39*j,139,17),j%2?Oak:Bark);
}

void Grotto(Batch& b)
{
    // Faceted stone arch with descending geodes over a ribbed oyster shell.
    for(int i=0;i<14;i++)
    {
        double a=(i-6.5)*UE_DOUBLE_PI/13;
        P p=Dial(a,925)+Up(418);
        b.Ball(p,P(391,281,359),i%2?0x454888:0x313670,7,5,FRotator(0,0,i*23.),true);
        if(i>1 && i<12)
        {
            P root=p+Forward(234)-Up(108);
            Gem(b,root,root+P(22,61,-(i%2?421:267)),86,0x7157cc,0xafecff);
        }
    }
    for(int s : {-1,1})
    {
        b.Tube(P(0,s*925,-41),P(0,s*925,548),461,327,0x253769,9);
        Cluster(b,P(259,s*825,0),s>0?861:1011,0x5655cd,0x75fffe);
        Coral(b,P(392,s*595,7),485,0xff589e);
    }
    for(int i=-4;i<=4;i++)
    {
        const double a=i*.265;
        const P d=Dial(a,704);
        b.Ball(P(-227,0,124)+d*.49,P(.53*d.Size(),106,79),i%2?0xed74ce:0xbd5fbc,9,5,d.Rotation());
        P edge=Ray(a,419);
        b.Ball(P(-85,0,84)+edge*.51,P(327,93,76),i%2?0xff95c6:0xffd2d3,10,5,edge.Rotation());
    }
    b.Ball(P(77,0,364),P(266),0xffefff,18,11);
    b.Ball(P(289,86,489),P(23,61,59),Snow,9,5);
    Spark(b,P(389,-185,576),Across(89),Up(141),0xe6ffff);
    Spark(b,P(336,219,307),Across(44),Up(69),0x83f6ff);
}

void Bastion(Batch& b)
{
    constexpr Color gunmetal=0x253255, limestone=0x7f87a1;
    b.Box(Up(437),P(347,744,437),gunmetal);
    b.Box(Up(814),P(376,765,59),Honey);
    for(int s : {-1,1})
    {
        P p(97,s*658,0);
        b.Tube(p,p+Up(1084),314,257,limestone,12);
        for(int k : {88,724,1088}) b.Link(p+Up(k-44),p+Up(k+44),319,gunmetal,12);
        for(int k=0;k<9;k++)
        {
            P v=Ray(k*UE_DOUBLE_TWO_PI/9.);
            b.Box(p+v*256+Up(1186),P(66,61,77),limestone,Yaw(k*40));
        }
        b.Link(p+P(116,0,819),p+P(499,0,937),68,gunmetal,10);
        b.Hoop(p+P(499,0,937),P(1,0,.31),72,19,Honey,12,5);
        Pennant(b,p+Up(1110),550,Vermilion,s);
    }
    for(int k=-2;k<=2;k++) b.Box(P(281,k*165,927),P(89,53,76),gunmetal);
    b.Box(P(-156,0,1074),P(224,247,274),limestone);
    b.Tube(P(-156,0,1348),P(-156,0,1692),394,34,gunmetal,8);
    Pennant(b,P(-156,0,1681),413,Honey);
    // Raised bronze anchor, with curved stock, ring and flukes.
    P anchor(399,0,412);
    b.Hoop(anchor+Up(218),Forward(1),79,27,Honey,16,5);
    b.Link(anchor+Up(151),anchor-Up(251),36,Honey,8);
    b.Link(anchor+P(0,-168,97),anchor+P(0,168,97),29,Honey,7);
    for(int s : {-1,1})
    {
        P elbow=anchor+P(0,172*s,-201), tip=anchor+P(0,277*s,-72);
        b.Link(anchor-Up(251),elbow,32,Honey,7);
        b.Link(elbow,tip,32,Honey,7);
        b.Face(tip+Across(35*s)+Up(76),tip-Across(s*84)-Up(18),tip+Across(50*s)-Up(71),Butter,Forward(1),true);
    }
}

void Snowcap(Batch& b)
{
    // A mountain-sized snow greeter. The scarf trails in the prevailing wind.
    b.Ball(Up(351),P(503,503,478),0xcfeeff,15,9);
    b.Ball(Up(884),P(354,363,354),Snow,15,9);
    for(int s : {-1,1})
    {
        b.Ball(P(321,s*116,960),P(43),Navy,10,6);
        b.Ball(P(353,s*116+9,976),P(14),Snow,7,4);
        b.Ball(P(288,s*198,842),P(32,55,34),0xff899c,9,5);
        P elbow(0,s*587,691), hand(0,s*758,s<0?839:801);
        b.Tube(P(0,s*316,491),elbow,35,27,Bark,7);
        b.Link(elbow,hand,24,Bark,7);
        for(int k=-1;k<=1;k++) b.Tube(hand,hand+P(3,82*s+77*k,115-64*k*s),21,12,Bark,6);
        Fir(b,P(-389,s*559,0),s>0?1271:891,0x147581,true);
    }
    b.Tube(P(323,0,870),P(574,51,885),62,7,0xff7723,9);
    for(int k=-2;k<=2;k++) b.Ball(P(316-k*k*2,57*k,746+10*k*k),P(19),Navy,7,4);
    b.Hoop(Up(675),Up(1),324,72,Vermilion,18,7);
    b.Hoop(Up(705),Up(1),376,19,Honey,18,5);
    b.Link(P(194,241,681),P(162,547,634),66,Vermilion);
    b.Link(P(162,547,634),P(162,743,431),58,Vermilion);
    for(int k=0;k<3;k++) b.Ball(P(486,0,249+127*k),P(39),Navy,8,5);
    b.Tube(Up(1136),Up(1469),321,87,0xe3294a,12);
    b.Hoop(Up(1163),Up(1),315,54,Linen,16);
    b.Ball(Up(1489),P(107),Snow);
}

void Chalet(Workshop& w)
{
    Batch& b=w.still;
    constexpr Color timber=0x78373c;
    b.Box(P(-76,0,397),P(387,622,397),0xffb96a);
    for(int j=-3;j<=3;j++) b.Box(P(316,j*192,394),P(27,17,398),timber);
    for(int s : {-1,1})
    {
        Window(b,P(357,s*482,557),.89,timber,0xffeb66);
        Window(b,P(357,s*482,271),.89,timber,0xffeb66);
        b.Box(P(-72,s*376,819),P(467,439,54),0xc32b3e,FRotator(0,0,s*26));
        b.Box(P(-72,s*376,891),P(486,459,35),Snow,FRotator(0,0,s*26));
        b.Link(P(373,0,1014),P(373,s*715,647),29,timber,7);
        for(int j=0;j<4;j++)
        {
            P tip(396,470*s+j*72*s,793-36*j);
            b.Tube(tip,tip-Up(84+29*(j%2)),23,0,0x9fe3ff,5);
        }
    }
    b.Box(P(91,0,935),P(263,322,401),timber);
    b.Tube(P(91,0,1339),P(91,0,1761),489,0,Vermilion,8);
    b.Tube(P(91,0,1459),P(91,0,1820),410,0,Snow,8);
    P clock(486,0,1113);
    b.Link(clock-Forward(164),clock,282,0x392948,24);
    b.Hoop(clock,Forward(1),249,27,Honey,24);
    b.Disc(clock+Forward(3),Forward(1),225,Linen,24);
    for(int k=0;k<12;k++)
    {
        double a=k*UE_DOUBLE_PI/6;
        b.Link(clock+Forward(11)+Dial(a,158),clock+Forward(11)+Dial(a,207),9,timber,5);
    }
    b.Link(clock+Forward(29),clock+P(29,-115,84),18,0x512043,6);
    b.Link(clock+Forward(29),clock+P(29,79,143),12,0x512043,6);
    b.Ball(clock+Forward(31),P(28),Vermilion);
    b.Box(P(-151,461,1087),P(91,83,295),timber);
    Puffs(b,P(-151,461,1403),.91,0xd6c7ea);
    w.axle=P(438,-89,360);
    b.Link(P(300,-89,360),w.axle,61,Navy,7);
    Wheel(w.turning,P(0),304,Honey,Linen,true);
    Wheel(b,P(399,309,178),148,0xb36032,Butter,true);
    Star(b,P(91,0,1842),124,Honey);
}

void NorthStar(Workshop& w)
{
    Batch& b=w.still;
    // A suspended compass above paired glacial tusks.
    for(int s : {-1,1})
    {
        P a(0,s*563,0), c(0,s*852,762), d(0,s*748,1331);
        b.Tube(a,c,274,175,0x458ed8,7);
        b.Tube(c,d,179,111,0x78d8ed,7);
        Gem(b,d,P(-35,s*441,1695),113,0x50c9e0,0xcfffff);
        Cluster(b,P(147,s*449,0),s<0?675:886,0x545ad8,0x7fffe8);
    }
    w.axle=Up(1197);
    b.Hoop(w.axle,Forward(1),514,33,0x4dcce4,24,5);
    b.Hoop(w.axle,P(1,.56,.28),566,14,Linen,28,5);
    Star(w.turning,P(0),417,0x5dffec,8);
    Star(w.turning,Forward(116),196,Linen,4);
    for(int i=0;i<4;i++)
    {
        P c=Dial(i*UE_DOUBLE_HALF_PI,515);
        w.turning.Ball(c,P(55),Butter,9,5);
    }
    Cluster(b,P(0),535,0x394db0,0x67edf1);
}

void Crown(Batch& b,P base,double r,Color band,Color jewel)
{
    b.Tube(base,base+Up(.34*r),r*.81,r,band,16);
    b.Hoop(base+Up(.094*r),Up(1),.888*r,.052*r,Butter,16,5);
    for(int i=0;i<8;i++)
    {
        const double a=i*UE_DOUBLE_PI*.25;
        P u=Ray(a),p=base+u*r+Up(.32*r), q=base+u*r*1.13+Up(r*(i%2?1.08:1.39));
        P l=base+Ray(a-.39,r,.32*r), d=base+Ray(a+.39,r,.32*r);
        b.Face(l,q,p,band,u,true);
        b.Face(d,p,q,Blend(band,Linen,.33),u,true);
        b.Ball(q,P(.087*r),jewel,7,4);
        b.Ball(p+u*r*.026,P(.083,.128,.151)*r,jewel,8,5,Yaw(i*45.));
    }
}

void IcePalace(Batch& b)
{
    for(int i=-2;i<=2;i++)
    {
        const double h=i==0?1240:FMath::Abs(i)==1?913:643;
        const double r=i==0?354:233;
        P p(99*FMath::Abs(i),i*375,0);
        b.Tube(p,p+Up(h),r*1.12,r,0x6494ef,8);
        b.Tube(p+Up(h*.70),p+Up(h*.77),r*1.17,r*1.22,0xb8f5ff,8);
        b.Tube(p+Up(h),p+Up(h+71),r*1.17,r*1.21,0xe6ffff,8);
        if(i)
        {
            Gem(b,p+Up(h+70),p+Up(h+697),r*1.11,0x4275d7,0xabf8ff);
            b.Ball(p+Up(h+705),P(38),Honey);
        }
        for(int j=-1;j<=1;j++)
        {
            const double a=j*.7854;
            P v=Ray(a), pane=p+v*r+Up(h*.529);
            b.Ball(pane,P(32,53,136),0x303691,8,5,v.Rotation());
            b.Ball(pane+v*10,P(33,32,105),0x7dfaff,8,5,v.Rotation());
        }
    }
    Crown(b,Up(1311),509,Honey,0x38e9fa);
    for(int i : {-1,1}) Cluster(b,P(465,552*i,0),642,0x6e68c9,0xe5fdff);
    Star(b,P(411,0,976),173,Linen,6);
}

void Caravan(Batch& b)
{
    Batch wagon;
    wagon.Box(Up(305),P(263,520,89),Bark);
    wagon.Box(Up(431),P(277,532,41),Honey);
    for(int k=-4;k<=4;k++)
    {
        const double y=k*113.;
        const Color stripe=k%2?Vermilion:Linen;
        wagon.Box(P(0,y,599),P(286,57,141),stripe);
        wagon.Link(P(0,y-57,739),P(0,y+57,739),286,stripe,12);
        wagon.Face(P(294,y-56,548),P(294,y+56,548),P(294,y,478),stripe,Forward(1));
    }
    wagon.Ball(P(0,-513,694),P(192,28,237),Navy,11,6);
    for(int s : {-1,1})
    {
        Wheel(wagon,P(306,s*348,209),219,0x823839,Honey,false);
        wagon.Link(P(-64,s*225,391),P(313,s*225,391),24,Oak);
    }
    wagon.Link(P(0,-448,306),P(0,-883,197),32,Bark);
    wagon.Ball(P(0,-867,201),P(48),Honey);
    Pennant(wagon,P(0,311,968),366,Lagoon,-1);
    b.Add(wagon,Across(-176),Yaw(7));
    b.Add(wagon,P(-299,769,0),Yaw(-16),.56);
    Cactus(b,P(-166,-957,0),1470,0x258650);
    Cactus(b,P(396,835,0),816,0x4cac60);
    Cactus(b,P(310,-902,0),429,0x51bc5e);
}

void Railroad(Batch& b)
{
    constexpr Color iron=0x373049, copper=0xdf6327;
    // A truss bridge with rails and a steam locomotive, seen broadside.
    for(int i=-2;i<=2;i++)
    {
        P p(0,534*i,0);
        b.Box(p+Up(299),P(65,44,321),Bark);
        if(i<2) for(int s : {-1,1})
            b.Link(p+P(77,0,320+271*s),p+P(77,534,320-271*s),23,Oak,6);
    }
    b.Box(Up(653),P(258,1160,48),iron);
    for(int k=-8;k<=8;k++) b.Box(P(0,k*134,710),P(252,44,16),Oak);
    for(int s : {-1,1}) b.Box(P(s*124,0,731),P(12,1160,12),0xf3943d);
    b.Box(P(0,-269,938),P(183,633,66),Vermilion);
    b.Link(P(0,-771,1169),P(0,-73,1169),181,copper,12);
    for(int j : {-711,-448,-184}) b.Link(P(0,j-13,1169),P(0,j+13,1169),194,iron,12);
    b.Tube(P(0,-614,1304),P(0,-614,1598),74,112,iron,10);
    b.Link(P(0,-614,1561),P(0,-614,1618),131,Honey,10);
    b.Ball(P(0,-804,1169),P(99,51,99),Butter);
    b.Box(P(0,117,1203),P(191,236,238),Lagoon);
    b.Box(P(0,117,1469),P(229,263,36),iron);
    Window(b,P(199,117,1247),1.29,iron,Linen);
    b.Box(P(0,691,1048),P(174,232,118),Oak);
    b.Box(P(0,691,1166),P(186,246,29),Honey);
    for(int k=-1;k<=1;k++) b.Ball(P(0,692+k*117,1215),P(128,113,109),iron,7,4,FRotator::ZeroRotator,true);
    for(int i : {-694,-393,-98,205,567,844}) Wheel(b,P(178,i,868),135,iron,Honey,false);
    b.Link(P(211,-705,831),P(211,178,831),19,Honey,6);
    Batch smoke;
    Puffs(smoke,P(0),1.61,0x776078);
    b.Add(smoke,P(0,-614,1665),Yaw(180));
}

void Furnace(Batch& b,P p,double s,Color glaze)
{
    auto at=[&](double h) {return p+Up(h*s);};
    b.Tube(p,at(516),360*s,420*s,glaze,14);
    b.Tube(at(516),at(761),420*s,191*s,glaze,14);
    b.Tube(at(761),at(1352),191*s,144*s,0x862a39,14);
    for(int i : {90,513,754,912,1117,1348})
    {
        double width=i<700?442:i<1000?216:191;
        b.Link(at(i-30),at(i+29),width*s,i==513||i==754?Honey:0x4d2340,14);
    }
    P door=at(268)+Forward(386*s);
    b.Ball(door,P(86,225,239)*s,0x351f35,12,7);
    b.Ball(door+Forward(34*s),P(73,193,188)*s,0xff4114,12,7);
    for(int j=-2;j<=2;j++)
    {
        P tongue=door+P(89,58*j,-87)*s;
        b.Tube(tongue,tongue+P(7,29,j%2?181:256)*s,55*s,0,0xffc328,6);
    }
    b.Box(door+P(69,0,-177)*s,P(113,246,39)*s,0x432841);
    for(int i=0;i<10;i++) b.Ball(at(637)+Ray(i*UE_DOUBLE_PI/5,329*s),P(34*s),Butter,6,4);
}

void Kilnside(Batch& b)
{
    Furnace(b,P(-138,-484,0),1.14,0xc64d2a);
    Furnace(b,P(41,452,0),.82,0xce5941);
    Puffs(b,P(-138,-484,1595),1.27,0xb96b6d);
    Puffs(b,P(41,452,1133),.89,0xd78772);
    b.Link(P(-138,-317,1023),P(-138,407,1023),82,Oak,9);
    for(int j=-1;j<2;j++) b.Link(P(-138,j*204,1023),P(-138,j*204+33,1023),95,Honey,9);
    // Giant glazed amphora between the two firing houses.
    b.Ball(P(464,67,241),P(189,189,213),Lagoon,11,6);
    b.Tube(P(464,67,344),P(464,67,529),104,71,0x176c75,10);
    b.Hoop(P(464,67,522),Up(1),92,28,Honey,12,5);
    for(int s : {-1,1}) b.Hoop(P(464,67+s*141,352),Forward(1),97,24,Honey,10,5);
}

void Caldera(Batch& b)
{
    constexpr double z[]={-70,341,701,1098,1340}, r[]={1220,957,650,468,378};
    constexpr Color stone[]={0x381e40,0x55203f,0x65203a,0xbc332b};
    for(int j=0;j<4;j++) b.Tube(Up(z[j]),Up(z[j+1]),r[j],r[j+1],stone[j],14,false);
    b.Hoop(Up(1340),Up(1),383,53,0xff6423,14,6);
    b.Disc(Up(1338),Up(1),389,0xffd245,14);
    for(int k=0;k<9;k++)
    {
        double angle=k*UE_DOUBLE_TWO_PI/9.;
        for(int j=0;j<4;j++)
        {
            auto point=[&](int i,double side)
            {
                double a=angle+.087*FMath::Sin(double(i*4+k));
                return Ray(a,r[i]+25,z[i])+Ray(a+UE_DOUBLE_HALF_PI,side*(i%2?39:61));
            };
            b.Quad(point(j,-1),point(j,1),point(j+1,1),point(j+1,-1),0xff3811,0xffbc23,Ray(angle));
        }
        P foot=Ray(angle,259,1293);
        b.Tube(foot,foot+Ray(angle,75,k%2?328:512),126,0,k%2?0xffbc1c:0xff5720,7);
        P rock=Ray(angle,581+90*(k%4),1446+203*(k%3));
        b.Ball(rock,P(62,68,89),k%2?0xff7522:0x661e3f,6,4,FRotator::ZeroRotator,true);
        b.Tube(rock,rock-Ray(angle,126,267),56,0,0xff4f13,6);
    }
    Puffs(b,Up(1701),2.1,0x6e3157);
}

void Windflower(Batch& b,P p,double h)
{
    P a=p+P(-.079,.092,.47)*h,d=p+Up(h);
    b.Tube(p,a,h*.074,h*.056,0x157964,9);
    b.Link(a,d,h*.056,0x259772,9);
    for(int s : {-1,1}) Blade(b,a-Up(h*.171),a+P(.01,s*.47,s<0?.23:.10)*h,Forward(1),.112*h,.078*h,0x1ca156,0xc0ed43);
}

void Bluffs(Workshop& w)
{
    Batch& b=w.still;
    Windflower(b,P(0),989);
    w.axle=P(114,0,989);
    b.Link(Up(989),w.axle,42,0x125269,8);
    constexpr Color petals[]={0xff5d91,0xffb234,0xffee65,0x95eb61,0x47d9e8,0x817afe,0xe181ff,0xff69c0};
    for(int k=0;k<8;k++)
    {
        double a=k*UE_DOUBLE_PI/4;
        P u=Dial(a,1),v=Dial(a+.47,1);
        P root=u*106,edge=v*621, mid=u*445;
        w.turning.Face(root,mid,edge,petals[k],Forward(1),true);
        w.turning.Face(root,edge,Dial(a+.68,485)+Forward(74),Blend(petals[k],Linen,.44),Forward(1),true);
        P bead=mid*.54+edge*.45;
        w.turning.Ball(bead,P(22,29,29),Blend(petals[k],Linen,.64),7,4);
    }
    w.turning.Ball(Forward(31),P(84,176,176),Honey,12,7);
    w.turning.Ball(Forward(69),P(74,107,107),0xfc6b2a,10,6);
    for(int s : {-1,1})
    {
        P p(83,653*s,0);
        double h=s<0?527:722;
        Windflower(b,p,h);
        Petals(b,p+Up(h),Forward(1),h*.407,s<0?0xff649d:Linen,Honey,7);
    }
}

void Airship(Batch& b)
{
    // The painted envelope consists of curved fabric gores. Hoops gather
    // the panels at each end, with four shrouds to the wooden gondola.
    P p=Up(920);
    auto pt=[&](double a,double lat)
    {
        return p+P(FMath::Cos(a)*FMath::Cos(lat)*403,FMath::Sin(lat)*931,FMath::Sin(a)*FMath::Cos(lat)*427);
    };
    for(int k=0;k<16;k++) for(int j=-6;j<6;j++)
    {
        const double a=k*UE_DOUBLE_PI/8,d=a+UE_DOUBLE_PI/8, lo=j*UE_DOUBLE_PI/12,hi=(j+1)*UE_DOUBLE_PI/12;
        P m=pt((a+d)*.5,(lo+hi)*.5);
        Color c=k%2?Vermilion:Linen;
        if(j==-6) b.Face(pt(a,lo),pt(d,hi),pt(a,hi),c,m-p);
        else if(j==5) b.Face(pt(a,lo),pt(d,lo),pt(a,hi),c,m-p);
        else b.Quad(pt(a,lo),pt(d,lo),pt(d,hi),pt(a,hi),c,Blend(c,Butter,.16),m-p);
    }
    for(int s : {-1,1})
    {
        b.Hoop(p+Across(639*s),Across(1),302,19,Honey,20,5);
        b.Link(p+Across(779*s),p+Across(889*s),177,0x422947,12);
        for(int v : {-1,1})
            b.Link(p+P(281*v,638*s,-37),P(137*v,340*s,323),13,Oak,6);
        b.Ball(p+Forward(394*s),P(43,239,219),0x275778,12,7);
        if(s>0) Star(b,p+Forward(438),157,Honey);
        b.Box(P(0,815,929+s*181),P(58,209,111),Vermilion,FRotator(0,0,s*39));
        b.Box(P(0,816,933+s*189),P(66,36,116),Honey,FRotator(0,0,s*39));
    }
    b.Ball(Up(234),P(181,568,157),Bark,16,8,FRotator::ZeroRotator,true);
    b.Box(Up(389),P(174,512,42),0xe19a40);
    b.Box(Up(432),P(183,521,12),Linen);
    for(int j=-2;j<=2;j++)
    {
        P q(192-7*j*j,j*156,263);
        b.Link(q-Forward(57),q,56,Oak,12);
        b.Hoop(q,Forward(1),53,14,Honey,12,5);
        b.Disc(q+Forward(7),Forward(1),47,0x64eeee,12);
    }
    b.Link(P(0,-480,337),P(0,-912,524),21,Oak);
    Pennant(b,P(0,-811,478),326,Lagoon,-1);
    b.Link(P(0,569,275),P(0,634,275),48,Navy);
    for(int k=0;k<3;k++)
    {
        P d=Ray(k*UE_DOUBLE_TWO_PI/3,173);
        P v(d.X,0,d.Y);
        b.Ball(P(0,644,275)+v,P(190,19,48),Honey,8,5,v.Rotation());
    }
}

void Thunderbolt(Batch& b,P a,P d,double width,Color edge)
{
    const P side=(Forward(1)^(d-a)).GetSafeNormal();
    P nodes[]={a,a+(d-a)*.37+side*width*2.04,a+(d-a)*.51-side*width*1.73,
               a+(d-a)*.72+side*width*.48,d};
    for(int k=0;k<4;k++)
    {
        for(int i=0;i<2;i++)
        {
            P v=side*width*(i?.32:1.), f=Forward(i*2.);
            P lo=nodes[k]+f, hi=nodes[k+1]+f;
            Color col=i?Snow:edge;
            b.Quad(lo-v,lo+v,hi+v*.85,hi-v*.85,col,col,Forward(1));
            b.Quad(lo-v,lo+v,hi+v*.85,hi-v*.85,col,col,Forward(-1));
        }
    }
}

void Thunderhead(Batch& b)
{
    for(int s : {-1,1})
    {
        P p(0,627*s,0);
        b.Tube(p,p+Up(924),193,81,0x302559,9);
        for(int j=0;j<6;j++)
        {
            const double r=186-14*j;
            b.Hoop(p+Up(161+j*109),Up(1),r,35,j%2?0x6deaf7:Honey,12,5);
        }
        b.Ball(p+Up(942),P(151),0x54eaff,11,7);
        b.Hoop(p+Up(942),Up(1),162,23,Navy,12,5);
        Pennant(b,p+P(51,154*s,68),524,Vermilion,s);
    }
    Thunderbolt(b,P(17,-548,954),P(17,548,954),48,0x71eaff);
    for(int i=-2;i<=2;i++) b.Ball(P(-129,i*271,1623-i*i*49),P(378,334,326-FMath::Abs(i)*31),i%2?0x3f3685:0x575497,10,6);
    b.Ball(P(-108,0,1449),P(442,961,148),0x3b3077,13,5);
    Thunderbolt(b,P(322,123,1471),P(249,-72,938),88,Honey);
    for(double r : {222.,341.}) b.Hoop(Up(437),Forward(1),r,26,r>300?Honey:0x57e4ff,24,5);
    Star(b,Up(437),173,Linen,4);
}

void StormSpire(Workshop& w)
{
    Batch& b=w.still;
    b.Tube(P(0),Up(1441),535,175,0x382454,10);
    for(int k=0;k<4;k++)
    {
        double radius=495-84*k, z=237+343*k;
        b.Tube(Up(z),Up(z+51),radius,radius*1.12,0x9775e8,10);
        b.Link(Up(z+51),Up(z+75),radius*1.12,0x4decff,10);
        for(int i=-2;i<=2;i++)
        {
            P v=Ray(i*.628+k*.18);
            b.Ball(v*(radius+6)+Up(z-97),P(29,42,93),0xffb7f5,8,5,v.Rotation());
        }
    }
    // Two swept bands of cloud curl around the spire.
    for(int j=0;j<2;j++) for(int i=0;i<53;i++)
    {
        auto trail=[&](double t,double side)
        {
            return Ray(j*UE_DOUBLE_PI+t*10.3,827-317*t,
                       135+1417*t+(side*72*FMath::Sin(UE_DOUBLE_PI*t)));
        };
        double lo=i/53.,hi=(i+1)/53.;
        P a=trail(lo,-1),d=trail(hi,-1),e=trail(hi,1),f=trail(lo,1);
        if(i==0) b.Face(a,d,e,0xbac3f9,a-Up(a.Z),true);
        else if(i==52) b.Face(a,d,f,0xbac3f9,a-Up(a.Z),true);
        else
        {
            b.Quad(a,d,e,f,0x8196da,0xe6efff,a-Up(a.Z));
            b.Quad(a,d,e,f,0x7963ce,0xd9cefa,-a+Up(a.Z));
        }
    }
    w.axle=Up(1733);
    b.Ball(w.axle,P(215),0xa66df8,15,8);
    b.Hoop(w.axle,Forward(1),366,29,Honey,22,5);
    for(int k=0;k<4;k++)
    {
        double a=k*UE_DOUBLE_HALF_PI;
        P p=Dial(a,352);
        w.turning.Ball(p,P(73),0x59ebff,9,5);
        Thunderbolt(w.turning,p,p*1.99,31,0xc485ff);
    }
}

void MoonTree(Batch& b)
{
    constexpr Color trunk=0x382651;
    P fork(49,-36,740);
    b.Tube(P(0),P(-83,-118,359),262,178,trunk,9);
    b.Tube(P(-83,-118,359),fork,201,147,trunk,9);
    for(int j=0;j<7;j++) b.Tube(Up(191),Ray(j*.891,483,-3),114,38,trunk,6);
    for(int s : {-1,1})
    {
        P elbow(0,s*444,911), tip(83,s*791,s<0?1308:1177);
        b.Tube(fork-Up(81),elbow,155,102,trunk,8);
        b.Tube(elbow,tip,126,58,trunk,8);
        b.Tube(elbow,elbow+P(-69,s*138,566),94,41,trunk,7);
        for(int i=0;i<4;i++)
        {
            P p=tip+P(i%2?153:-136,-181*s*i,51+(i%2)*136);
            b.Ball(p,P(313,346,232),i%2?0x25468f:0x1e6c89,9,5,FRotator::ZeroRotator,true);
            b.Ball(p+P(-39,8,169),P(241,241,179),i%2?0x448dc2:0x31b9b7,9,5,FRotator::ZeroRotator,true);
        }
        for(int k=0;k<6;k++)
        {
            P v(316,(275+k*142)*s,tip.Z+54);
            double drop=256+104*((k+1)%3);
            P n=v-Up(drop);
            b.Tube(v,n,11,5,0x61dcbb,6);
            Bellflower(b,n,k%2?79:55,k%2?0xe486fc:0x6adff7,0xffefc4);
        }
    }
    // A crescent growing from a single branch, with a star in its hollow.
    P moon(164,0,1874);
    auto edge=[&](double a,double inner)
    {
        double angle=-3.49+4.58*a;
        return moon+Dial(angle,367-176*inner*FMath::Sin(a*UE_DOUBLE_PI));
    };
    for(int i=0;i<21;i++)
    {
        const double lo=i/21., hi=(i+1)/21.;
        if(i==0) b.Face(edge(lo,0),edge(hi,0),edge(hi,1),Butter,Forward(1),true);
        else if(i==20) b.Face(edge(lo,0),edge(hi,0),edge(lo,1),Butter,Forward(1),true);
        else
        {
            b.Quad(edge(lo,0),edge(hi,0),edge(hi,1),edge(lo,1),Linen,Honey,Forward(1));
            b.Quad(edge(lo,0),edge(hi,0),edge(hi,1),edge(lo,1),Butter,Honey,Forward(-1));
        }
    }
    Star(b,moon,126,Butter,5,.2);
}

void Pagoda(Batch& b)
{
    constexpr Color lacquer=0xd72b46, slate=0x2a2144;
    for(int tier=0;tier<4;tier++)
    {
        const double h=tier*403.,r=631-111*tier;
        P base=Up(h);
        b.Box(base+Up(166),P(r*.53,r*.82,161),lacquer);
        b.Box(base+Up(59),P(r*.57,r*.858,49),0x761a41);
        for(int i=-2;i<=2;i++)
        {
            P p=base+P(r*.54,i*r*.31,188);
            b.Box(p,P(13,r*.111,87),Butter);
            b.Box(p+Forward(18),P(7,r*.117,9),slate);
            b.Box(p+Forward(18),P(7,9,89),slate);
        }
        // Upswept corners at both ends of every tiled eave.
        for(int s : {-1,1})
        {
            P c=base+P(0,s*r*.912,327);
            b.Box(c-Across(s*r*.456),P(r*.71,r*.482,38),slate);
            b.Box(c+Across(s*r*.126)+Up(32),P(r*.71,r*.162,33),slate,FRotator(0,0,-s*27.));
            b.Box(c+P(r*.71,s*r*.101,23),P(9,r*.171,14),Honey,FRotator(0,0,-s*27.));
            P lantern=c+P(r*.58,s*r*.089,-143);
            b.Link(c+Forward(r*.58),lantern,8,Honey,5);
            PaperLamp(b,lantern,65,0xff6c3b);
        }
        b.Box(base+P(r*.71,0,315),P(12,r*.91,14),Honey);
        b.Tube(base+Up(335),base+Up(448),r*.776,r*.524,slate,8);
    }
    b.Tube(Up(1591),Up(1851),244,14,slate,8);
    for(int j=0;j<4;j++) b.Ball(Up(1838+66*j),P(81-j*14,81-j*14,33),Honey,8,4);
    b.Tube(Up(2009),Up(2265),25,0,Honey,7);
}

void Orrery(Workshop& w)
{
    Batch& b=w.still;
    w.axle=Up(1091);
    b.Tube(P(0),Up(146),578,497,0x30337a,14);
    b.Tube(Up(146),Up(421),497,214,0x8154ce,14);
    b.Hoop(Up(172),Up(1),498,38,Honey,16,5);
    b.Tube(Up(385),Up(488),321,304,Honey,12);
    b.Ball(w.axle,P(287),0xb678f6,16,9);
    b.Hoop(w.axle,P(.21,.47,1),349,53,Honey,26,6);
    b.Hoop(w.axle,P(.21,.47,1),442,16,Linen,26,5);
    b.Hoop(w.axle,Forward(1),661,37,Honey,36,5);
    b.Hoop(w.axle,P(1,.64,.34),590,19,0x6bbef4,27,5);
    for(int k=0;k<8;k++)
    {
        const double a=k*UE_DOUBLE_PI/4;
        Star(b,w.axle+Dial(a,685)+Forward(33),k%2?75:118,Butter,4,a);
        P p=Dial(a+.44,517)+Forward(245*FMath::Sin(a));
        w.turning.Ball(p,P(k%3?44:81),k%2?0x5beefe:0xff99a1,9,5);
    }
    w.turning.Hoop(P(0),P(1,.48,-.29),514,11,0x9ceeff,26,4);
    for(int s : {-1,1})
    {
        P foot(0,s*808,0);
        b.Tube(foot,foot+Up(934),124,71,0x6955be,8);
        b.Link(foot+Up(897),foot+Up(969),128,Honey,8);
        Star(b,foot+Up(1119),169,Linen,4);
    }
}

void Throne(Batch& b)
{
    constexpr Color wood=0x32102f, thorns=0xb92054, gold=0xfd9234;
    // Interlocking roots form a throne, with a stained-glass eye in the back.
    for(int k=0;k<4;k++)
        b.Box(P(41*k,0,66+116*k),P(493-54*k,806-53*k,73),k%2?0x512055:wood);
    b.Box(P(-291,0,914),P(183,544,808),wood);
    b.Box(P(-96,0,1071),P(26,447,571),0x851b49);
    for(int s : {-1,1})
    {
        P p(232,s*541,285);
        b.Tube(p,p+Up(532),161,119,wood,8);
        b.Link(p+Up(541),p+Up(588),154,gold,8);
        Gem(b,p+Up(576),p+P(21,s*93,964),107,thorns,0xff4f82);
        b.Link(p+Up(341),P(-296,s*537,611),101,wood,9);
        for(int k=0;k<3;k++)
        {
            P root(-191+39*k,s*(349+173*k),54);
            P turn=root+P(67,s*102,1019-k*87);
            P spike=turn+P(-91,s*(141+k*108),994-186*k);
            b.Tube(root,turn,153,119,wood,8);
            b.Tube(turn,spike,124,0,wood,8);
            for(int j=0;j<3;j++)
            {
                P start=turn+(spike-turn)*(.16+j*.23);
                b.Tube(start,start+P(67,s*216,148),78-j*14,0,thorns,6);
            }
        }
        for(int j=0;j<4;j++)
        {
            P root(123-j*126,s*371,371);
            P bend=root+P(241,s*(224+j*83),-84);
            b.Tube(root,bend,103,78,0x611843,8);
            b.Tube(bend,bend+P(191,s*201,-303),83,0,wood,6);
        }
    }
    P eye(45,0,1182);
    b.Hoop(eye,Forward(1),363,39,gold,24,6);
    for(int k=0;k<12;k++)
    {
        double a=k*UE_DOUBLE_PI/6.;
        b.Tube(eye+Dial(a,334),eye+Dial(a+.16,531),57,0,thorns,6);
    }
    b.Ball(eye,P(94,312,184),0xfee55b,15,8);
    b.Ball(eye+Forward(84),P(52,101,168),0xd53265,12,7);
    b.Ball(eye+Forward(132),P(27,39,133),0x270c35,10,6);
    b.Ball(eye+P(151,38,92),P(24),Linen,7,5);
    Crown(b,P(-249,0,1663),489,gold,0xff2876);
}
} // namespace

void Landmark(Landscape& land,P base,double scale,double yaw)
{
    Workshop w;
    switch(land.index)
    {
    case 3:  Ciderworks(w); break;
    case 4:  Cove(w.still); break;
    case 5:  Beacon(w.still); break;
    case 6:  Grotto(w.still); break;
    case 7:  Bastion(w.still); break;
    case 8:  Snowcap(w.still); break;
    case 9:  Chalet(w); break;
    case 10: NorthStar(w); break;
    case 11: IcePalace(w.still); break;
    case 12: Caravan(w.still); break;
    case 13: Railroad(w.still); break;
    case 14: Kilnside(w.still); break;
    case 15: Caldera(w.still); break;
    case 16: Bluffs(w); break;
    case 17: Airship(w.still); break;
    case 18: Thunderhead(w.still); break;
    case 19: StormSpire(w); break;
    case 20: MoonTree(w.still); break;
    case 21: Pagoda(w.still); break;
    case 22: Orrery(w); break;
    case 23: Throne(w.still); break;
    default: return;
    }
    if(!w.turning.pos.IsEmpty())
    {
        yaw=160;
        land.mill=base+Yaw(yaw).RotateVector(w.axle*scale);
        land.rotors.Add(w.turning,P(0),FRotator::ZeroRotator,scale);
    }
    land.far.Add(w.still,base,Yaw(yaw),scale);
}
}
