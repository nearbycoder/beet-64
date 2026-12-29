#include "AlpineDetails.h"

namespace orchard::alpine
{
namespace souk
{
constexpr Color Plum=0x5f2544,Melon=0xf04a55,Spice=0xbd522e,Clay=0xe77a3e,Cream=0xffdfa2;
constexpr Color Sage=0x24886e,Jade=0x32bc80,Sea=0x08adba,Cobalt=0x25518d,Apricot=0xff9f3b;

void Pitcher(Batch& b,P foot,double h,Color glaze)
{
    const double r=h*.43;
    auto at=[&](double z){return foot+Up(h*z);};
    b.Tube(foot,at(.47),r*.58,r,glaze,9);
    b.Tube(at(.47),at(.80),r,r*.46,glaze,9);
    b.Tube(at(.79),at(.98),r*.46,r*.53,glaze,9);
    b.Link(at(.93),at(1),r*.62,Cream,9);
    b.Link(at(.35),at(.42),r,Butter,9);
    b.Link(at(.24),at(.30),r*.88,Plum,9);
    b.Disc(at(1.004),Up(1),r*.41,Plum,9);
    b.Hoop(at(.73)+Across(r*.76),Forward(1),.42*r,.12*r,glaze,9,4);
}

void Agave(Batch& b,bool bloom)
{
    for(int j=0;j<11;j++)
    {
        const P tip=Ray(j*2.4,43-j*2.2,14+4*j);
        Blade(b,P(0),tip,Up(1),11,6,j%2?Jade:Sage,j%2?0xaadd57:0x42d398);
    }
    if(!bloom) return;
    b.Link(Up(15),P(11,-6,61),3,Sage,6);
    for(int j=0;j<7;j++)
    {
        const P p(11,-6,61);
        Blade(b,p,p+Ray(j*.898,18,15+5*(j%2)),Up(1),9,5,Melon,0xffab62);
    }
    b.Ball(P(11,-6,70),P(8),Butter,6,4);
}

void Tortoise(Batch& b)
{
    // A courier carries two rolled blankets and a strapped-on water jug.
    b.Ball(Up(19),P(41,31,14),0x9fca5c,9,5);
    for(int s : {-1,1}) for(int j : {-1,1})
        b.Ball(P(26*s,20*j,9),P(12,11,9),Sage,7,4);
    b.Ball(Up(26),P(42,33,21),Sage,10,6);
    for(int j=0;j<7;j++)
    {
        const P p=Ray(j*UE_DOUBLE_TWO_PI/7,29,34);
        b.Ball(P(p.X,p.Y*.79,p.Z),P(13,10,8),0x92bd43,6,4,Yaw(j*51.43));
    }
    b.Ball(P(41,1,24),P(16,15,15),0xa9cd4e,8,5);
    for(int s : {-1,1})
    {
        b.Ball(P(50,s*10,28),P(5),Linen,7,4);
        b.Ball(P(53,s*11,29),P(3),Navy,6,4);
    }
    b.Box(Up(44),P(25,21,4),Plum);
    for(int j=0;j<2;j++)
    {
        const P p(-15+j*14,0,54);
        b.Link(p-Across(23),p+Across(23),7,j?Melon:Honey,8);
        for(int s : {-1,1}) b.Link(p+Across(13*s),p+Across(16*s),8,Linen,7);
    }
    Pitcher(b,P(13,0,47),27,Sea);
}

void Rug(Batch& b,P p,double w,double h,Color cloth)
{
    b.Box(p,P(3,w,h),cloth);
    for(int s : {-1,1})
    {
        b.Box(p+P(3,s*w*.84,0),P(1,w*.055,h*.96),Linen);
        b.Box(p+P(3,0,s*h*.84),P(1,w*.9,h*.043),Butter);
    }
    const P face=p+Forward(4.1);
    for(int i=0;i<3;i++)
    {
        const P c=face+Forward(i*.81),u=Across(w*(.69-i*.195)),v=Up(h*(.71-i*.191));
        const Color dye=i==0?Cream:i==1?Plum:Honey;
        b.Quad(c-v,c+u,c+v,c-u,dye,dye,Forward(1));
    }
    for(int k=-4;k<=4;k++)
        b.Tube(p+P(0,w*.211*k,-h),p+P(0,w*.212*k,-h*1.19),w*.041,w*.077,k%2?Cream:cloth,5);
}

void Counter(Batch& b,Color stripe,int stock)
{
    b.Box(Up(57),P(61,201,53),Spice);
    b.Box(Up(103),P(71,209,14),Plum);
    for(int s : {-1,1})
    {
        const P foot(-82,192*s,0);
        b.Link(foot,foot+Up(326),9,Plum,6);
        b.Link(foot+Forward(178),foot+P(178,0,257),8,Spice,6);
        b.Ball(foot+Up(325),P(16),Honey,6,4);
    }
    b.Link(P(96,-226,253),P(96,226,253),8,Plum,6);
    for(int i=-4;i<=4;i++)
    {
        const double y=i*49;
        const Color c=i%2?Linen:stripe;
        const P a(-122,y-24.5,341),m(-14,y-24.5,279),d(113,y-24.5,257),u=Across(49);
        for(int s : {-1,1})
        {
            b.Quad(a,a+u,m+u,m,c,c,Up(s));
            b.Quad(m,m+u,d+u,d,c,Blend(c,Cream,.18),Up(s));
        }
        b.Ball(d+Across(24.5)-Up(8),P(9,25,26),c,7,4);
    }
    Rug(b,P(64,0,57),61,44,stripe);
    for(int j=-1;j<=1;j++)
    {
        const P foot(0,j*121,116);
        if(stock && j!=0)
        {
            Pitcher(b,foot+Across(-18),j<0?92:71,j<0?Sea:Melon);
            Pitcher(b,foot+P(31,24,0),54,j<0?Apricot:Cobalt);
        }
        else
        {
            b.Tube(foot,foot+Up(27),42,53,Clay,8);
            b.Hoop(foot+Up(26),Up(1),51,4,Cream,9,4);
            for(int k=0;k<10;k++)
            {
                P fruit=foot+Ray(k*2.4,k<7?37:17,k<7?29:48);
                b.Ball(fruit,P(16),j<0?0xe62f4c:j==0?0xff9625:0xa2cd40,6,4);
            }
        }
    }
}

void Onion(Batch& b,P p,double r,Color tile)
{
    constexpr double width[]={.72,.83,1.,.94,.73,.39,.14,.025};
    constexpr double level[]={0,.118,.42,.74,.931,1.12,1.34,1.57};
    for(int k=0;k<16;k++)
    {
        P u=Ray(k*UE_DOUBLE_PI/8,r),v=Ray((k+1)*UE_DOUBLE_PI/8,r);
        const Color glaze=k%2?tile:Blend(tile,Linen,.26);
        for(int j=0;j<7;j++)
        {
            const P a=p+Up(r*level[j]),d=p+Up(r*level[j+1]);
            b.Quad(a+u*width[j],a+v*width[j],d+v*width[j+1],d+u*width[j+1],glaze,
                   Blend(glaze,Linen,j*.034),u+v);
        }
    }
    b.Hoop(p+Up(r*.136),Up(1),r*.842,r*.04,Honey,16,4);
    b.Ball(p+Up(1.59*r),P(r*.099),Honey,7,4);
}

void House(Batch& b,Color tile,bool tower)
{
    const double h=tower?671:389;
    b.Box(Up(h*.5-2),P(195,226,h*.5+2),Cream);
    b.Box(Up(53),P(201,233,59),Clay);
    b.Box(Up(h-27),P(207,239,14),Spice);
    b.Box(Up(h),P(213,248,17),0xffbb69);
    for(int j=-2;j<=2;j++)
    {
        b.Box(P(0,j*105,h-49),P(233,13,14),Plum);
        b.Box(P(177,j*105,h+39),P(23,32,27),Cream);
    }
    for(int s : {-1,1})
    {
        for(int j : {-1,1})
        {
            b.Box(P(198,s*155,201),P(3,22,51),Plum);
            b.Link(P(195,s*155,252),P(201,s*155,252),22,Plum,9);
            b.Box(P(79*j,229*s,203),P(29,5,48),Plum);
            b.Link(P(79*j,225*s,251),P(79*j,234*s,251),29,Plum,10);
        }
        if(tower) Window(b,P(196,108*s,481),48,76,Spice,tile);
    }
    b.Box(P(198,0,83),P(7,69,87),Plum);
    b.Link(P(193,0,168),P(206,0,168),69,Plum,12);
    b.Box(P(207,0,81),P(4,53,82),tile);
    b.Link(P(203,0,162),P(212,0,162),53,tile,12);
    b.Ball(P(215,31,83),P(7),Honey,6,4);
    if(tower)
    {
        Rug(b,P(204,0,403),48,84,tile);
        Band(b,P(0),h+9,h+124,176,Spice,12);
        Onion(b,Up(h+102),209,tile);
    }
    else
    {
        b.Box(P(-39,0,h+81),P(100,164,64),0xffbd78);
        b.Box(P(-39,0,h+157),P(117,176,16),tile);
        Rug(b,P(201,102,h-66),42,73,tile);
    }
}

void Village(Batch& b,P p,double yaw,double scale,bool well)
{
    Batch quarter,tower,shop,stand,merchant;
    House(tower,well?Sea:Melon,true);
    House(shop,well?Melon:Sea,false);
    Counter(stand,well?Sea:Melon,well?0:1);
    Tortoise(merchant);
    Set(quarter,tower,P(-137,-96,0),-6);
    Set(quarter,shop,P(-61,329,0),16,.79);
    Set(quarter,stand,P(208,227,0),11,.93);
    Set(quarter,merchant,P(332,-14,0),-94,1.8);
    if(well)
    {
        const P c(211,-337,0);
        Band(quarter,c,-2,105,116,Spice);
        Band(quarter,c,96,134,126,Cream);
        quarter.Disc(c+Up(135),Up(1),97,Cobalt,12);
        for(int s : {-1,1}) quarter.Link(c+Across(116*s),c+P(0,116*s,353),13,Plum,7);
        quarter.Box(c+Up(349),P(24,138,18),Clay);
        quarter.Link(c+Up(223),c+Up(366),5,Plum,5);
        quarter.Tube(c+Up(188),c+Up(247),31,39,Sea,9);
        quarter.Hoop(c+Up(244),Up(1),37,6,Honey,9,4);
    }
    else
    {
        Batch stall;
        Counter(stall,Cobalt,0);
        Set(quarter,stall,P(194,-279,0),-21,.81);
    }
    biome::Palm(quarter,P(-143,-446,0),691);
    biome::Palm(quarter,P(-215,468,0),537);
    Pitcher(quarter,P(181,436,0),138,Plum);
    Pitcher(quarter,P(263,402,0),92,Spice);
    Swag(quarter,P(52,-257,514),P(152,426,308),112,Plum,Melon,Sea,11);
    Ledge(b,p,494*scale,705*scale,yaw,Spice,Cream,Apricot);
    Set(b,quarter,p,yaw,scale);
}

void Market(Batch& b,P p,double yaw,double scale)
{
    Batch stalls,fruit,glaze,seller;
    Counter(fruit,Melon,0);
    Counter(glaze,Sea,1);
    Tortoise(seller);
    Set(stalls,fruit,P(35,-194,0),-9,.89);
    Set(stalls,glaze,P(37,214,0),12,.96);
    Set(stalls,seller,P(196,71,0),-41,1.47);
    Set(stalls,seller,P(151,-212,0),-134,1.08);
    biome::Palm(stalls,P(-115,-334,0),627);
    biome::Palm(stalls,P(-165,164,0),456);
    Pitcher(stalls,P(104,397,0),112,Plum);
    Pitcher(stalls,P(182,-76,0),84,Sea);
    for(int s : {-1,1})
    {
        P pole(0,401*s,0);
        stalls.Link(pole,pole+Up(447),8,Plum,6);
        stalls.Ball(pole+Up(450),P(16),Honey,7,4);
    }
    Swag(stalls,P(0,-401,437),P(0,401,437),61,Plum,Sea,Melon,15);
    Ledge(b,p,332*scale,539*scale,yaw,Spice,Cream,Apricot);
    Set(b,stalls,p,yaw,scale);
}

void SpiceBarge(Batch& b,P p,double yaw)
{
    Batch boat;
    boat.Ball(P(0),P(213,89,72),Plum,11,5,FRotator::ZeroRotator,true);
    boat.Ball(Up(38),P(215,89,29),Clay,11,4);
    boat.Box(Up(59),P(145,65,11),Cream);
    for(int s : {-1,1})
    {
        for(int i=-1;i<=1;i++)
            Pitcher(boat,P(71*i,31*s,69),i==0?95:61,s>0?Sea:i==0?Melon:Plum);
        P oar(0,106*s,48);
        boat.Link(oar-P(120,38*s,-58),oar+P(158,64*s,-54),5,Spice,6);
        boat.Ball(oar+P(125,52*s,-43),P(41,15,8),Plum,7,4,FRotator(-19,19*s,0));
    }
    Set(b,boat,p,yaw);
}
} // namespace souk

void Caravan(Landscape& land,Rims& rim)
{
    using namespace souk;
    Batch& b=land.far;
    Village(b,P(7720,-1810,342),158,1.25,true);
    Village(b,P(3360,-3650,371),83,.86,false);
    Market(b,P(2430,2440,-21),227,.96);
    Market(b,P(9460,1610,382),226,1.06);
    SpiceBarge(b,P(1400,885,garden::WaterZ),-19);
    SpiceBarge(b,P(4690,-1420,garden::WaterZ),14);

    Batch cart,flower,aloe,ware;
    Tortoise(cart);
    Agave(flower,true);
    Agave(aloe,false);
    Pitcher(ware,P(-16,-11,0),66,Sea);
    Pitcher(ware,P(15,29,0),43,Clay);
    rim.Plant(cart,538,-259,129,.85,59);
    rim.Plant(aloe,542,201,34,.87,45);
    rim.Plant(ware,-80,-326,154,1.,57);
    rim.Plant(flower,51,295,-13,.95,45);
    rim.Plant(cart,2201,-609,152,.79,59);
    rim.Plant(ware,2601,424,-144,.96,57);
    rim.Plant(cart,5392,-434,174,.81,59);
    rim.Plant(cart,2493,-2431,-47,.72,59);
    rim.Plant(ware,4161,1325,41,.84,57);
    rim.Plant(cart,7411,67,-158,.85,59);
    rim.Scatter(flower,aloe,45);
}
}

namespace orchard::alpine
{
namespace mine
{
using namespace souk;
constexpr Color Coal=0x372343,Iron=0x443054,Russet=0x9c4732,Brass=0xe08437;
constexpr Color Turquoise=0x6dffde,Quartz=0xffbd67,Bronze=0x74373b;

void Ore(Batch& b,P p,double h,bool copper)
{
    for(int i=0;i<6;i++)
    {
        const P d=Ray(i*UE_DOUBLE_PI/3,h*.35);
        b.Ball(p+d+Up(.13*h),P(.29,.23,.24)*h,i%2?Bronze:Iron,6,3,Yaw(i*60.),true);
    }
    biome::Cluster(b,p+Up(.06*h),h,copper?Russet:Sage,copper?Quartz:Turquoise);
}

void Badge(Batch& b,bool cart)
{
    // The enamel panels are mounted on the blind ends of the mine cut.
    // Their painted relief stays inside the wall's narrow corner fillet.
    const P front=Forward(1);
    b.Box(P(1,0,0),P(1,178,290),Bronze);
    for(int j=-4;j<=4;j++) b.Box(P(2,j*38,0),P(.84,17,276),j%2?Russet:Spice);
    for(int s : {-1,1})
    {
        b.Box(P(4,173*s,0),P(3,15,291),Coal);
        b.Box(P(4,0,269*s),P(3,183,17),Iron);
        b.Box(P(5,0,251*s),P(3,161,5),Honey);
        for(int i=-2;i<=2;i++)
            b.Disc(P(8,s*173,i*128),front,6,Honey,7);
        for(int i=-3;i<=3;i++)
        {
            const P a(6,43*i,206*s);
            b.Quad(a+Across(-18),a+Across(1),a+P(0,19,33*s),a+P(0,0,33*s),Cream,Honey,front);
        }
        for(int k : {-1,1})
        {
            const P toe(4,150*s,237*k);
            b.Face(toe,toe-Across(94*s),toe-Up(87*k),Brass,front);
        }
    }
    b.Disc(P(6,0,0),front,163,Iron,12);
    b.Disc(P(7,0,0),front,148,Honey,12);
    b.Disc(P(8,0,0),front,137,Coal,12);
    if(cart)
    {
        b.Quad(P(9,-65,-53),P(9,65,-53),P(9,90,31),P(9,-90,31),Brass,Cream,front);
        b.Box(P(10,0,33),P(1,99,8),Brass);
        for(int s : {-1,1})
        {
            b.Disc(P(10,43*s,-70),front,23,Cream,10);
            b.Disc(P(11,43*s,-70),front,11,Bronze,8);
            P foot(10,s*27,45);
            b.Face(foot-Across(32),foot+Across(32),foot+P(0,16*s,s<0?62:42),Turquoise,front);
        }
    }
    else
    {
        for(int s : {-1,1})
        {
            P p(10+s,0,0);
            const P dir=Dial(.69*s,1),side=Dial(.69*s+UE_DOUBLE_HALF_PI,1);
            b.Quad(p-dir*113-side*9,p-dir*113+side*9,p+dir*101+side*9,p+dir*101-side*9,Cream,Honey,front);
            const P head=p+dir*81+Forward(2);
            for(int j : {-1,1})
                b.Face(head-dir*14,head+dir*18,head+side*(j*74)-dir*15,Turquoise,front);
        }
    }
}

void Truck(Batch& b)
{
    b.Box(Up(91),P(70,118,48),Spice);
    for(int s : {-1,1})
    {
        b.Box(Up(95+39*s),P(77,124,9),Coal);
        for(int j : {-1,1})
        {
            const P rim(s*72,77*j,32);
            b.Link(rim-Forward(s*11),rim+Forward(s*12),32,Iron,9);
            b.Disc(rim+Forward(s*13),Forward(s),19,Brass,8);
            b.Link(P(76*s,95*j,54),P(76*s,95*j,138),6,Coal,5);
        }
    }
    for(int i=-1;i<=1;i++) Ore(b,P(0,67*i,134),i==0?97:68,i!=1);
}

void Pithead(Batch& b)
{
    // A massive square shaft head with a diagonal bracing frame. The
    // return run of the rope leads down to the drum in the engine shed.
    for(int s : {-1,1})
    {
        P foot(0,204*s,0),top(0,118*s,950);
        for(int side : {-1,1})
            Beam(b,foot+Forward(132*side),top+Forward(104*side),21,21,Bronze);
        Beam(b,foot-Forward(417),top-Forward(104),23,21,Spice);
        for(int j=0;j<4;j++)
        {
            P p=foot+(top-foot)*(j*.25);
            b.Box(p+Up(35),P(168,32,19),Brass);
            Beam(b,p+P(-122,0,37),p+P(117,-21*s,238),12,14,Clay);
        }
    }
    for(int j=0;j<3;j++)
    {
        const double y=192-21*j;
        b.Box(P(142,0,188+203*j),P(23,y+33,18),Bronze);
        for(int s : {-1,1})
            Beam(b,P(138,y*s,188+203*j),P(125,-(y-17)*s,391+203*j),13,12,Russet);
    }
    b.Box(Up(949),P(161,248,34),Iron);
    b.Box(Up(986),P(170,262,12),Brass);
    b.Box(Up(1052),P(124,171,65),0xd16b33);
    for(int j=-1;j<=1;j++) Window(b,P(126,103*j,1051),38,39,Coal,Butter);
    b.Tube(Up(1116),Up(1258),297,67,Russet,6);
    b.Link(P(88,0,851),P(232,0,851),30,Coal,8);
    biome::Wheel(b,P(221,0,851),176,Brass,Butter,true);
    const P hook(245,-370,861);
    b.Link(P(0,-66,840),hook,19,Iron,6);
    b.Link(P(0,-92,1004),hook,11,Plum,6);
    b.Link(P(228,-28,991),hook,5,Coal,5);
    b.Link(hook,hook-Up(424),6,Coal,5);
    b.Link(hook-Forward(32),hook+Forward(27),39,Coal,9);
    b.Disc(hook+Forward(28),Forward(1),21,Honey,8);
    const P bucket=hook-Up(626);
    b.Tube(bucket,bucket+Up(116),63,88,Spice,9);
    b.Link(bucket+Up(105),bucket+Up(129),96,Iron,9);
    for(int s : {-1,1}) b.Link(bucket+P(0,77*s,121),bucket+Up(205),6,Coal,5);
    Ore(b,bucket+Up(118),95,false);
    for(int s : {-1,1})
    {
        b.Link(P(159,114*s,9),P(159,114*s,152),14,Iron,6);
        b.Disc(P(163,114*s,94),Forward(1),56,Coal,10);
    }
}

void Mine(Batch& b,P p,double yaw,double scale)
{
    Batch yard,cart,winch;
    Pithead(winch);
    Truck(cart);
    Set(yard,winch,P(-76,209,0),5,.92);
    for(int s : {-1,1})
    {
        P wall(-140,-371+s*202,0);
        yard.Box(wall+Up(192),P(93,44,192),Bronze);
        yard.Box(wall+P(106,0,197),P(21,27,194),Clay);
        yard.Box(wall+P(112,0,39),P(21,41,32),Iron);
        for(int j=0;j<3;j++)
            yard.Disc(wall+P(135,0,76+j*136),Forward(1),10,Honey,7);
    }
    yard.Box(P(-169,-371,136),P(63,189,139),Coal);
    yard.Link(P(-219,-371,236),P(-106,-371,236),168,Coal,14);
    yard.Box(P(-100,-371,396),P(135,272,39),Spice);
    for(int j=0;j<12;j++)
    {
        const double a=(j-5.5)*UE_DOUBLE_PI/12;
        yard.Box(P(-34,-371,211)+Dial(a,167),P(66,22,21),j%2?Clay:Russet,FRotator(0,0,a*180/UE_DOUBLE_PI));
    }
    for(int j=0;j<9;j++)
    {
        const P r(-192,-275-j*46,296+68*FMath::Cos(2.4*j));
        yard.Ball(r,P(152,142,188),j%2?Russet:Bronze,7,4,Yaw(17*j),true);
    }
    yard.Box(P(58,-371,418),P(21,206,39),Iron);
    for(int j=-3;j<=3;j++)
        yard.Box(P(81,-371+51*j,419),P(4,16,31),j%2?Honey:Linen,FRotator(0,0,23));
    for(int i=-6;i<=6;i++) yard.Box(P(273,84*i,6),P(126,24,8),Bronze);
    for(int s : {-1,1}) yard.Box(P(273+72*s,0,22),P(9,532,9),Iron);
    for(int j=0;j<2;j++) Set(yard,cart,P(273,344-j*314,31));
    for(int s : {-1,1})
        Ore(yard,P(94,s*558,0),s>0?224:184,s>0);
    Ledge(b,p,567*scale,785*scale,yaw,0x94412f,Apricot,Clay);
    Set(b,yard,p,yaw,scale);
}

void Pump(Batch& b,P p,double yaw,double scale)
{
    Batch camp;
    // Curved red roof over a boarded bunkhouse and its little pump porch.
    camp.Box(Up(171),P(173,311,171),Brass);
    for(int j=-3;j<=3;j++)
        camp.Box(P(177,99*j,174),P(7,5,172),Spice);
    for(int s : {-1,1})
    {
        camp.Box(P(87*s,0,377),P(118,367,23),Russet,FRotator(-26*s,0,0));
        camp.Face(P(-174,309*s,327),P(174,309*s,327),P(0,309*s,412),Clay,Across(s));
        Window(camp,P(188,193*s,169),61,85,Plum,Butter);
        camp.Link(P(309,253*s,0),P(309,253*s,271),11,Bronze,6);
    }
    camp.Box(P(188,0,124),P(9,64,123),Coal);
    camp.Box(P(197,0,109),P(6,49,103),Sage);
    camp.Box(P(248,0,296),P(95,294,16),Iron,FRotator(-17,0,0));
    camp.Box(P(252,0,8),P(93,314,11),Clay);
    camp.Box(P(-91,-237,390),P(32,36,119),Bronze);
    camp.Box(P(-91,-237,487),P(42,45,16),Coal);
    Swag(camp,P(312,-259,251),P(312,259,251),37,Bronze,Sea,Spice,11);
    for(int s : {-1,1})
    {
        Beam(camp,P(-28,458+s*114,0),P(-28,458,686),17,17,Bronze);
        Beam(camp,P(136*s,458,0),P(-28,458,686),15,15,Iron);
    }
    const P hub(71,458,697);
    camp.Link(hub-Forward(122),hub,26,Iron,7);
    for(int j=0;j<12;j++)
    {
        double a=j*UE_DOUBLE_PI/6;
        const P tip=hub+Dial(a,237);
        camp.Link(hub,tip,6,Iron,5);
        camp.Quad(hub+Dial(a,105),hub+Dial(a+.18,105),hub+Dial(a+.37,243),tip,
                  Linen,j%2?Sea:Honey,Forward(1));
        camp.Quad(hub+Dial(a,105),hub+Dial(a+.18,105),hub+Dial(a+.37,243),tip,
                  Spice,Cream,Forward(-1));
    }
    camp.Ball(hub,P(38),Melon,9,5);
    camp.Hoop(hub,Forward(1),121,9,Bronze,12,4);
    for(int i=-2;i<=2;i++)
    {
        const P beam(169+46*i,-463,21);
        camp.Link(beam-Across(113),beam+Across(113),23,Russet,7);
    }
    Ore(camp,P(262,335,0),121,false);
    Ore(camp,P(-38,-446,0),183,true);
    Ledge(b,p,471*scale,726*scale,yaw,Russet,Apricot,Spice);
    Set(b,camp,p,yaw,scale);
}

void Prospector(Batch& b)
{
    // One small burrowing surveyor peeking out of a ring of spoil.
    b.Ball(Up(22),P(29,22,26),Russet,8,5);
    b.Ball(P(0,0,41),P(23,26,23),Bronze,9,5);
    b.Ball(P(18,0,37),P(15,17,12),Cream,8,4);
    b.Ball(P(31,0,41),P(8,10,7),Plum,7,4);
    b.Ball(Up(58),P(27,28,15),Brass,9,5);
    b.Link(Up(52),Up(57),32,Quartz,10);
    b.Link(P(23,0,62),P(31,0,62),10,Coal,9);
    b.Disc(P(32,0,62),Forward(1),7,Linen,8);
    for(int s : {-1,1})
    {
        b.Ball(P(20,12*s,45),P(4,5,6),Navy,7,4);
        b.Ball(P(16,24*s,19),P(13,9,11),Cream,7,4);
    }
    for(int i=0;i<7;i++)
        b.Ball(Ray(i*.898,31,4),P(18,15,12-4*(i%2)),i%2?Clay:Brass,6,3,Yaw(i*51.),true);
}

// Haulage line on the outside of the upper switchbacks. The narrow
// trestles support both the ore skips and a brake wheel on the near side.
void Ropeway(Batch& b)
{
    const P heads[]={P(2030,-2850,1460),P(3210,-3970,2110),P(6220,-4460,2516),P(8850,-3620,1745)};
    for(int i=0;i<4;i++)
    {
        const P top=heads[i];
        const P base(top.X,top.Y,i==0?285:i==1?611:i==2?887:353);
        if(i>0)
        {
            Ledge(b,base,285,328,0,Russet,Brass,Clay);
            Ore(b,base+Forward(121),i==2?156:117,i==1);
            Ore(b,base-Forward(129),93,false);
        }
        const int steps=i==0?4:6;
        for(int s : {-1,1})
        {
            const P foot=base+Forward(s*118);
            Beam(b,foot,top+Forward(s*43),21,21,Bronze);
            for(int j=0;j<steps;j++)
            {
                auto at=[&](int k,int side){return base+(top-base)*(double(k)/steps)+Forward(side*(118-75.*k/steps));};
                if(s==1) Beam(b,at(j,-1),at(j,1),19,16,Iron);
                Beam(b,at(j,s),at(j+1,-s),11,11,Brass);
            }
        }
        b.Box(top-Up(57),P(163,77,41),Coal);
        b.Box(top,P(166,84,16),Spice);
        Batch wheel;
        biome::Wheel(wheel,P(0),107,Brass,Butter,true);
        Set(b,wheel,top+P(0,87,-61),104,.88);
        if(!i) continue;
        auto cable=[&](double t)
        {
            return heads[i-1]+(top-heads[i-1])*t-Up(701*t*(1-t));
        };
        for(int k=0;k<20;k++) b.Tube(cable(k*.05),cable((k+1)*.05),7,7,Coal,6,false);
        for(int k=0;k<i;k++)
        {
            const P hook=cable((k+.49)/i),p=hook-Up(362);
            b.Link(hook-Up(111),hook,9,Iron,6);
            b.Link(hook-Across(21),hook+Across(21),29,Coal,8);
            for(int s : {-1,1})
            {
                b.Link(hook-Up(107),p+P(s*93,0,88),7,Bronze,6);
                b.Box(p+Up(45+s*39),P(101,82,11),Coal);
                b.Disc(p+P(s*88,72,48),Across(1),14,Honey,7);
            }
            b.Box(p+Up(43),P(96,74,37),Spice);
            Ore(b,p+Up(91),121,(k%2)!=0);
            Ore(b,p+P(56,21,92),63,false);
        }
    }
}

void OreSkiff(Batch& b,P p,double yaw)
{
    Batch boat;
    boat.Ball(Up(2),P(217,94,61),Bronze,11,5,FRotator::ZeroRotator,true);
    for(int i=-2;i<=2;i++)
        boat.Link(P(-151,33*i,25),P(151,33*i,25),18,i%2?Spice:Clay,7);
    for(int s : {-1,1})
    {
        boat.Box(P(0,82*s,42),P(158,7,22),Iron);
        Ore(boat,Forward(83*s)+Up(33),139,s>0);
    }
    Set(b,boat,p,yaw);
}
} // namespace mine

void Canyon(Landscape& land,Rims& rim)
{
    using namespace mine;
    Batch& b=land.far;
    Mine(b,P(2370,-2730,285),109,.76);
    Ropeway(b);
    Mine(b,P(4100,2760,375),248,.76);
    Pump(b,P(5510,971,72),198,.90);
    Pump(b,P(8270,1220,339),211,.99);
    OreSkiff(b,P(916,-861,garden::WaterZ),63);
    OreSkiff(b,P(3290,2325,garden::WaterZ),-28);

    Batch surveyor,hill,crystals,aloe;
    Prospector(surveyor);
    Ore(hill,P(0),86,false);
    Ore(crystals,P(0),61,true);
    Agave(aloe,false);
    rim.Plant(surveyor,504,232,201,1.,51);
    rim.Plant(hill,-94,-331,-19,.99,58);
    rim.Plant(aloe,181,283,-50,.89,44);
    rim.Plant(crystals,1447,-645,34,.98,41);
    rim.Plant(surveyor,2273,-831,-42,.85,51);
    rim.Plant(hill,2458,741,3,1.,58);
    rim.Plant(surveyor,1890,1345,177,.92,51);
    rim.Plant(hill,4930,-766,43,.99,58);
    rim.Plant(surveyor,4910,-2710,172,.89,51);
    for(const auto& plot : rim.course.plots)
    {
        if(plot.kind!=garden::Ground::Wall) continue;
        Batch panel;
        Badge(panel,plot.p.y>0);
        for(int s : {-1,1})
            Set(land.detail,panel,Vec(plot.p)+P(s*(plot.extent.x+2),0,-341),s>0?0:180);
    }
    rim.Scatter(crystals,aloe,46);
}
}
