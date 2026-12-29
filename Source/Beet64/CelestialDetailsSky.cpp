#include "CelestialDetails.h"

namespace orchard::celestial
{
using namespace biome;

// BREEZEFLOWER BLUFFS. The millers sell the flowers under their own sails.
namespace flowers
{
constexpr Color Stem=0x148273, SpringLeaf=0x91dc4a, Pink=0xf03c76, Teal=0x136587;

void Bouquet(Batch& b,P p,double size,Color flower)
{
    Shoots(b,p,size*.76,Stem,SpringLeaf);
    for(int j=-1;j<=1;j++)
    {
        const P tip=p+P(.12,j*.54,j?1.:1.48)*size;
        Strut(b,p,tip,size*.06,Stem);
        Rosette(b,tip,P(.95,j*.39,.36),size*(j?.42:.57),j?Linen:flower,Honey);
    }
}

void FallenPetals(Batch& b)
{
    // Small curls of loose petals in front of each box. Leave the path open.
    for(int i=0;i<7;i++)
    {
        P p(42+13*FMath::Sin(i*2.43),12*i-36,1.1);
        P direction=Ray(i*2.62,i%2?10:7);
        Color petal=i%3?0xff72a5:Linen;
        Blade(b,p-direction,p+direction,Up(1),i%2?7:5,3,petal,Blend(petal,Linen,.53));
    }
}

void Planter(Batch& b)
{
    b.Box(Up(19),P(24,65,19),Bark);
    for(int j=-2;j<=2;j++)
        b.Box(P(0,j*25,19),P(27,11.5,17),j%2?Oak:0xe78d46);
    for(int j : {7,35}) b.Box(Up(j),P(31,69,4),j==7?Teal:Honey);
    b.Box(Up(38),P(23,61,2),Bark);
    for(int j=-1;j<=1;j++) Bouquet(b,P(0,j*43,39),j?26:36,j?0xf478a7:Pink);
    FallenPetals(b);
}

void Windsock(Batch& b)
{
    P eye(0,0,153);
    b.Tube(P(0),eye,6,4,Teal,7);
    b.Ball(eye,P(9),Honey,7,4);
    b.Tube(P(0),Up(19),29,22,Oak,8);
    Shoots(b,P(0),52,Stem,SpringLeaf);
    P lip(0,39,137);
    for(int s : {-1,1}) Strut(b,eye,lip+Forward(s*21),1.8,Oak);
    b.Hoop(lip,Across(1),23,3.8,Honey,10,5);
    auto point=[&](int j,int k)
    {
        const double a=k*UE_DOUBLE_PI/4;
        return lip+P(5*FMath::Sin(j*1.23),j*21,-j*j*1.23)+
               P(FMath::Cos(a),0,FMath::Sin(a))*(23-j*2.);
    };
    for(int j=0;j<4;j++) for(int k=0;k<8;k++)
    {
        const P a=point(j,k),d=point(j,k+1),e=point(j+1,k+1),f=point(j+1,k);
        const P n=a-lip-Across(j*21);
        const Color c=j%2?Linen:Pink;
        b.Quad(a,d,e,f,c,Blend(c,Butter,.14),n);
        b.Quad(a,d,e,f,Blend(c,Bark,.4),c,-n);
    }
    for(int k : {0,3,5})
        b.Face(point(4,k),point(4,k+1),point(4,k)+P(6,33,-27),Pink,Up(1),true);
}

void Florist(Batch& b,Color roof,Color accent,double turn)
{
    constexpr Color Stucco=0xffd68a;
    // A flared brick foundation and three levels of painted stucco.
    b.Tube(Up(-64),Up(230),300,245,0x685282,12,false);
    b.Tube(Up(198),Up(989),252,178,Stucco,12);
    for(int i=0;i<12;i++)
    {
        double a=i*UE_DOUBLE_PI/6;
        P dir=Ray(a);
        Strut(b,dir*250+Up(209),dir*177+Up(971),14,0xd77540);
        if(i%2)
        {
            P window=dir*212+Up(558);
            b.Ball(window,P(21,51,81),Bark,8,5,dir.Rotation());
            b.Ball(window+dir*12,P(17,38,66),0x56c6d2,8,5,dir.Rotation());
            Strut(b,window+dir*27-Up(71),window+dir*27+Up(71),6,Linen);
            P edge=Ray(a+UE_DOUBLE_HALF_PI,41);
            Strut(b,window+dir*27-edge,window+dir*27+edge,6,Linen);
        }
    }
    for(double z : {179.,207.,468.,721.,962.})
    {
        double r=z<211?269:284-.09*z;
        b.Link(Up(z-14),Up(z+12),r,z==207?Honey:Teal,12);
    }
    // Folded roof with a leaf finial.
    b.Tube(Up(931),Up(983),213,294,Teal,12);
    b.Tube(Up(983),Up(1071),294,155,roof,12);
    b.Tube(Up(1071),Up(1261),155,14,roof,12);
    b.Link(Up(980),Up(1004),298,accent,12);
    b.Ball(Up(1251),P(44),Honey,8,5);
    for(int s : {-1,1})
        Blade(b,Up(1250),P(0,151*s,1341+38*s),Forward(1),54,32,Stem,SpringLeaf);

    // Deep shop windows and a striped, scalloped awning with flower buckets.
    b.Box(P(217,0,334),P(47,181,119),Teal);
    for(int j=-2;j<=2;j++)
        b.Box(P(265,68*j,356),P(7,27,64),j%2?0x76e4df:0xb9f6f0);
    b.Box(P(302,0,266),P(61,217,19),0xd95c41);
    for(int i=-3;i<=3;i++)
    {
        Color c=i%2?Linen:roof;
        b.Box(P(315,i*65,448),P(95,32.5,11),c,FRotator(-19,0,0));
        b.Ball(P(399,i*65,418),P(14,33,29),c,8,4);
    }
    for(int i=-2;i<=2;i++)
    {
        P foot(324,i*81,281);
        b.Tube(foot,foot+Up(39),22,33,i%2?Lagoon:accent,7);
        Bouquet(b,foot+Up(32),i%2?44:49,i%2?0xff8336:Pink);
    }
    for(int s : {-1,1})
        b.Link(P(368,s*206,251),P(368,s*206,435),9,Teal,6);

    // Four offset lattice sails. A different wind angle on each roof keeps
    // the gaps between their silhouettes open from the start of the course.
    P hub(331,0,856);
    b.Link(Up(856),hub,41,Teal,10);
    for(int i=0;i<4;i++)
    {
        double a=turn+i*UE_DOUBLE_HALF_PI;
        P u=Dial(a,1),v=Dial(a+UE_DOUBLE_HALF_PI,1);
        auto point=[&](double t,double w){return hub+u*t+v*w+Forward(w*.23);};
        b.Link(hub,point(417,0),15,Teal,6);
        b.Link(point(142,66),point(400,115),10,Teal,6);
        for(int j=0;j<4;j++)
        {
            double t=141.+j*64,w=66+j*12;
            Color cloth=j%2?Linen:accent;
            P a0=point(t,0),a1=point(t,w),d0=point(t+64,0),d1=point(t+64,w+12);
            b.Quad(a0,a1,d1,d0,cloth,Blend(cloth,Linen,.26),Forward(1));
            b.Quad(a0,a1,d1,d0,cloth,cloth,Forward(-1));
            b.Link(a0,a1,7,Teal,5);
        }
        b.Link(point(397,0),point(397,115),10,Teal,5);
        Rosette(b,point(405,7)+Forward(14),Forward(1),65,roof,Honey,6);
    }
    b.Ball(hub,P(49,102,102),Teal,10,5);
    Rosette(b,hub+Forward(51),Forward(1),124,Linen,0xff9527);
}

void WaterGarden(Batch& b)
{
    for(int i=-1;i<=1;i++)
    {
        P p(0,i*182,-20),bend=p+P(0,47*i,i?203:301);
        P top=bend+P(8,i*73,i?149+47*i:244);
        b.Tube(p,bend,23,15,Stem,7,false);
        b.Tube(bend,top,16,11,Stem,7,false);
        for(int s : {-1,1})
            Blade(b,p+Up(34),bend+P(0,156*s,34*s),Forward(1),57,46,Stem,SpringLeaf);
        P face(.94,i*.39,.24);
        Rosette(b,top,face,i?101:157,i?Linen:Pink,Honey);
    }
    Shoots(b,P(0),231,Stem,0x4de690);
}

void Dress(Landscape& land,const garden::Course& course)
{
    Batch rose,mint,bed,box,mail,sock;
    Florist(rose,Pink,0xffac42,.57);
    Florist(mint,0x119b9f,0x56e7c0,.25);
    WaterGarden(bed);
    Planter(box);
    Windsock(sock);
    auto& b=land.far;
    constexpr double sea=garden::WaterZ;
    auto mill=[&](const Batch& art,double x,double y,double yaw,double scale)
    {
        b.Add(art,P(x,y,sea),Yaw(yaw),scale);
        Ripples(b,P(x,y,sea),289*scale,0xe8ffff);
    };
    mill(rose,1670,-1320,146,.72);
    mill(mint,3220,2870,214,1.02);
    mill(rose,6340,2060,241,1.49);
    mill(mint,8680,-1750,137,1.94);
    mill(rose,-1260,1650,-38,1.13);
    b.Add(bed,P(1915,-891,sea),Yaw(146),.68);
    b.Add(bed,P(2330,2760,sea),Yaw(212),1.01);
    b.Add(bed,P(4040,2180,sea),Yaw(247),.84);
    b.Add(bed,P(5590,2290,sea),Yaw(218),1.47);
    b.Add(bed,P(5070,-2250,sea),Yaw(110),1.21);
    b.Add(bed,P(8030,-1160,sea),Yaw(95),1.64);
    b.Add(bed,P(-1360,-770,sea),Yaw(62),1.18);
    Edges(land,course,box,75,{{474,-257,149,1.},{-330,319,-35,1.03},
        {3400,489,199,.83},{4796,264,-72,.92},{7554,849,-76,1.1}});
    Edges(land,course,sock,49,{{-496,-108,33,.97},{1240,1510,18,.77},
        {4422,-375,153,.91},{7410,-68,183,.96}});

    // The post boxes at the two ends of the parcel run share a wax seal.
    mail.Link(P(0),Up(88),12,Teal,7);
    mail.Tube(P(0),Up(21),37,28,Oak,8);
    mail.Box(Up(91),P(29,43,27),Pink);
    mail.Ball(Up(114),P(29,43,23),Pink,10,6);
    mail.Box(P(30,0,97),P(3,32,18),Linen);
    for(int s : {-1,1}) Strut(mail,P(34,s*31,114),P(34,0,94),2.1,Oak);
    mail.Ball(P(36,0,94),P(5,8,8),0xd82c62,7,4);
    for(int s : {-1,1}) Blade(mail,Up(115),P(0,83*s,155),Forward(1),18,9,Stem,SpringLeaf);
    Shoots(mail,P(0),55,Stem,SpringLeaf);
    FallenPetals(mail);
    Edges(land,course,mail,59,{{3517,-281,154,.96},{7290,849,-65,1.}});
}
} // namespace flowers

// ZEPHYR ARMADA. Square-rigged tenders bring supplies to the airships.
namespace armada
{
constexpr Color Hull=0x234065, Rail=0xffc65f, Rope=0xffde98, CoralRed=0xea4548;
constexpr Color Mahogany=0x753742, Peacock=0x128994;

void Barrel(Batch& b,P p,double r)
{
    auto at=[&](double h){return p+Up(h*r);};
    b.Tube(p,at(1.15),r*.81,r,Oak,10);
    b.Tube(at(1.15),at(2.21),r,r*.81,0xcd7536,10);
    for(double z : {.18,1.08,2.04})
        b.Link(at(z-.09),at(z+.09),r*(z<.5||z>1.6?.92:1.06),Hull,10);
    b.Disc(at(2.22),Up(1),r*.7,0xeea351,10);
    Strut(b,at(2.205)+Forward(.45*r),at(2.27)+Forward(.45*r),.11*r,Mahogany);
    b.Disc(at(2.27)+Forward(.45*r),Up(1),.11*r,Mahogany,6);
}

void Bunting(Batch& b,P from,P to,double drop,int n)
{
    Cable(b,from,to,drop,4.5,Mahogany,n+1);
    for(int j=1;j<=n;j++)
    {
        const P p=Sag(from,to,drop,j/(n+1.));
        const P left=Sag(from,to,drop,(j-.32)/(n+1.));
        const P right=Sag(from,to,drop,(j+.32)/(n+1.));
        Color c=j%3==0?Honey:j%3==1?CoralRed:Peacock;
        P tip=p+P(19,8,-68);
        b.Face(left,p,tip,Blend(c,Linen,.36),Forward(1),true);
        b.Face(p,right,tip,c,Forward(1),true);
    }
}

void Cutter(Batch& b,Color sails)
{
    // Cambered hull. The four bands all meet at the two swept-up stems.
    const double height[]={-74,49,161,181,210};
    const double width[]={107,175,204,213,211};
    const Color coat[]={Mahogany,Hull,Rail,sails};
    auto hull=[&](int i,int row,int sign)
    {
        const double t=i/6.;
        return P(sign*(1.-.96*t*t)*width[row],t*(485+row*18),height[row]+83*t*t);
    };
    for(int s : {-1,1})
    {
        for(int i=-6;i<6;i++)
        {
            for(int row=0;row<4;row++)
            {
                b.Quad(hull(i,row,s),hull(i+1,row,s),hull(i+1,row+1,s),hull(i,row+1,s),
                       coat[row],Blend(coat[row],Rail,.17),Forward(s));
            }
            b.Quad(hull(i,4,s),hull(i+1,4,s),hull(i+1,4,0),hull(i,4,0),Oak,0xea9654,Up(1));
            P a=hull(i,4,s),d=hull(i+1,4,s);
            Strut(b,a,d,12,Rail);
            if(i%2==0)
            {
                P end=hull(i+2,4,s);
                Strut(b,a,a+Up(51),7,Mahogany);
                Strut(b,a+Up(51),end+Up(51),6,Rope);
            }
        }
        for(int i=-3;i<=3;i++)
        {
            P p=(hull(i,1,s)+hull(i,2,s))*.5;
            P n=P(s,i*.11,0).GetSafeNormal();
            b.Tube(p-n*12,p+n*12,39,35,Rail,10);
            b.Disc(p+n*13,n,27,0x6de4f1,10);
            b.Disc(p+n*14+Up(10),n,10,Snow,7);
        }
        b.Tube(hull(s*6,0,0),hull(s*6,4,0)+Up(68),12,18,Rail,7);
    }
    b.Link(P(0,-455,231),P(0,-705,427),13,Oak);
    b.Ball(P(0,-705,427),P(26),Rail,8,4);
    b.Box(P(0,327,290),P(105,105,73),Mahogany);
    for(int s : {-1,1}) for(int k=-1;k<=1;k++)
        b.Box(P(s*107,326+58*k,308),P(5,22,32),Butter);
    b.Box(P(0,327,373),P(133,127,18),sails);
    b.Box(P(0,327,357),P(136,129,7),Rail);
    Barrel(b,P(57,-303,235),43);
    Barrel(b,P(-17,-235,225),34);
    b.Tube(Up(201),Up(1134),24,11,Mahogany,8);
    b.Tube(Up(938),Up(1027),68,91,Oak,9);
    b.Link(Up(1015),Up(1040),103,Rail,9);
    Pennant(b,Up(1050),199,sails,1);
    Bunting(b,Up(1105),P(0,571,347),92,7);
    Strut(b,Up(1057),P(0,-702,424),4,Rope);
    for(int s : {-1,1})
    {
        // Ladder shrouds between the rail and the crow's nest.
        P a(169*s,235,230),d(57*s,0,992);
        for(int t : {-1,1}) Strut(b,a+Across(65*t),d+Across(41*t),5,Mahogany);
        for(int j=1;j<13;j++)
        {
            P mid=a+(d-a)*(j/13.);
            const double r=65-24*j/13.;
            Strut(b,mid-Across(r),mid+Across(r),3.2,Rope);
        }
    }
    // The sail bows outward between the yards. The star sits on its belly.
    for(int tier=0;tier<2;tier++)
    {
        double z=tier?677:330,r=tier?197:269,h=tier?235:306;
        auto point=[&](int k,int j)
        {
            double t=j*.25,u=k*.25;
            return P(36+99*FMath::Sin(UE_DOUBLE_PI*t)+26*(1-u*u),r*u*(1-t*.14),z+h*t-26*(1-u*u));
        };
        for(int k=-4;k<4;k++) for(int j=0;j<4;j++)
        {
            Color c=k==-4||k==3||(!tier && j==0)?sails:Linen;
            P a=point(k,j),d=point(k+1,j),e=point(k+1,j+1),f=point(k,j+1);
            b.Quad(a,d,e,f,c,Blend(c,Butter,.22),Forward(1));
            b.Quad(a,d,e,f,c,c,Forward(-1));
        }
        for(int j : {0,4})
        {
            for(int k=-4;k<4;k++) Strut(b,point(k,j),point(k+1,j),9,Oak);
            Strut(b,point(0,j),point(0,j)-Forward(67),10,Mahogany);
        }
    }
    P badge(155,0,491);
    b.Ball(badge,P(19,94,94),Hull,12,6);
    Star(b,badge+Forward(22),72,Honey,5,.18);
    const P tip(0,-30,1037);
    const P hem[]={P(0,-653,430),P(13,-594,426),P(18,-508,418),P(0,-258,394)};
    for(int j=0;j<3;j++) b.Face(tip,hem[j],hem[j+1],j==1?sails:Linen,Forward(1),true);
    Strut(b,tip,Up(1057),5,Rope);
    Strut(b,hem[3],P(0,-303,244),5,Mahogany);
}

void Hoist(Batch& b)
{
    b.Tube(Up(-47),Up(319),218,163,0x71444e,10,false);
    b.Link(Up(43),Up(76),216,Hull,10);
    b.Tube(Up(319),Up(466),163,201,CoralRed,10);
    b.Link(Up(442),Up(488),218,Rail,10);
    // Open truss, offset counterweight and a pulley holding two wine casks.
    for(int s : {-1,1})
    {
        P foot(0,s*129,462),top(0,s*69,1108);
        b.Tube(foot,top,31,23,Oak,7);
        for(int k=0;k<4;k++)
        {
            P a=foot+(top-foot)*(k*.25);
            P d=foot+(top-foot)*((k+1)*.25);
            d.Y=-d.Y;
            Strut(b,a,d,14,Hull);
        }
    }
    b.Box(Up(1094),P(77,138,45),Hull);
    b.Link(Up(984),P(0,-603,1206),30,Oak);
    b.Link(Up(654),P(0,-582,1198),22,Oak);
    b.Link(Up(1037),P(0,282,1061),28,Oak);
    b.Box(P(0,218,983),P(85,91,85),Hull);
    b.Box(P(0,218,1037),P(87,94,17),Honey);
    P head(0,-600,1204);
    b.Link(head-Forward(48),head+Forward(48),56,Hull,10);
    b.Link(head-Forward(58),head+Forward(58),28,Rail,10);
    b.Link(Up(1092),Up(1349),18,Hull);
    Strut(b,head,Up(1338),9,Mahogany);
    Strut(b,P(0,282,1061),Up(1338),9,Mahogany);
    Pennant(b,Up(1285),272,CoralRed);
    P hook=head-Up(361);
    for(int s : {-1,1})
    {
        Strut(b,head+Across(45*s),hook+Across(19*s),6,Hull);
        Strut(b,hook,hook+P(0,133*s,-224),6,Rope);
        Barrel(b,hook+P(0,64*s,-221),62);
    }
    b.Ball(hook,P(32),Rail,7,4);
    b.Box(hook-Up(228),P(82,144,11),Hull);
    for(int s : {-1,1}) Barrel(b,P(68,s*58,481),55);
    b.Link(P(152,0,320),P(176,0,320),83,Rail,10);
    b.Disc(P(177,0,320),Forward(1),67,Hull,10);
    Star(b,P(185,0,320),52,Butter);
}

void Dress(Landscape& land,const garden::Course& course)
{
    Batch blue,red,crane,winch,casks;
    Cutter(blue,Peacock);
    Cutter(red,CoralRed);
    Hoist(crane);
    auto moor=[&](const Batch& art,double x,double y,double yaw,double size)
    {
        P foot(x,y,garden::WaterZ);
        land.far.Add(art,foot,Yaw(yaw),size);
        if(&art==&crane) Ripples(land.far,foot,218*size,0xfff5d0);
        else
        {
            for(int i=-1;i<=1;i++)
                Ripples(land.far,foot+Yaw(yaw).RotateVector(Across(281.*size*i)),size*(i?144:169),0xfff5d0);
        }
    };
    moor(blue,2030,1380,212,.73);
    moor(red,4750,-1740,158,.92);
    moor(blue,2170,4330,274,1.18);
    moor(red,9810,3260,196,1.31);
    moor(red,-1330,-970,56,1.1);
    moor(crane,7780,1960,260,1.32);
    moor(crane,4040,-4010,38,1.16);
    moor(crane,10410,-1570,151,1.48);
    moor(crane,-1044,1675,-61,.86);

    // A brass compass rose worked into the capstan's mounting plate.
    winch.Link(P(0),Up(4),64,Hull,16);
    for(int k=0;k<8;k++)
    {
        const double a=k*UE_DOUBLE_PI/4;
        P end=Ray(a,k%2?56:63,4.8),root=Ray(a,39,4.8);
        winch.Face(root,end,Ray(a+.2,44,4.8),k%2?Rope:Rail,Up(1));
        winch.Face(root,end,Ray(a-.2,44,4.8),k%2?Oak:CoralRed,Up(1));
        winch.Disc(Ray(a+.39,54,4.8),Up(1),3.8,Rope,6);
    }
    // Rope wound onto the drum, and a pair of casks on a slatted skid.
    winch.Tube(P(0),Up(28),46,35,Hull,10);
    winch.Link(Up(21),Up(72),22,Oak,10);
    for(int j=0;j<4;j++) winch.Hoop(Up(29+9*j),Up(1),24,5,Rope,11,5);
    winch.Link(Up(60),Up(73),36,Rail,10);
    for(int k=0;k<4;k++)
    {
        P tip=Ray(k*UE_DOUBLE_HALF_PI,59,76);
        Strut(winch,Up(72),tip,5,Mahogany);
        winch.Ball(tip,P(7),Rail,6,3);
    }
    winch.Ball(Up(75),P(19,19,12),Hull,8,4);
    for(int j=0;j<3;j++) winch.Hoop(P(5,63,5+8*j),Up(1),26-j*2,4.8,Rope,12,4);
    casks.Box(Up(2),P(36,54,2),Mahogany);
    for(int k=-2;k<=2;k++)
    {
        casks.Box(P(0,22*k,6),P(39,10,3),k%2?Oak:0xd6944b);
        for(int s : {-1,1}) casks.Disc(P(33*s,22*k,9.5),Up(1),2.8,Hull,6);
    }
    Barrel(casks,P(0,-23,9),36);
    Barrel(casks,P(9,40,9),28);
    Edges(land,course,winch,66,{{480,-205,162,.94},{1927,332,195,.9},{3072,-331,134,.84},
        {1132,-2180,80,.94},{2290,-2211,140,.85},{3440,2090,198,1.},{5984,559,168,.78}});
    Edges(land,course,casks,68,{{-287,-321,35,1.11},{1537,311,247,.94},{2018,-331,103,.84},
        {2053,-2227,109,.75},{2789,-1686,241,.84},{4003,1520,73,.86},{5105,2068,213,.94}});

    // Flags on the OUTBOARD rails only. Leave the gaps at the ends clear
    // for boarding from the port spring and the starboard propellers.
    Batch rail;
    for(int s : {-1,1})
    {
        P p=Across(s*318);
        rail.Tube(p,p+Up(277),11,7,Oak,7);
        rail.Link(p,p+Up(49),17,Hull,8);
        rail.Link(p+Up(236),p+Up(264),12,Rope,7);
        rail.Ball(p+Up(277),P(15),Rail,8,4);
        for(int j=0;j<3;j++) rail.Hoop(p+Up(53+8*j),Up(1),14,4.8,Rope,9,4);
    }
    Bunting(rail,P(0,-318,252),P(0,318,252),57,7);
    Cable(rail,P(0,-318,226),P(0,318,226),83,2,Rope);
    land.detail.Add(rail,P(2565,-2259,360),Yaw(90));
    land.detail.Add(rail,P(4100,2169,409),Yaw(-90),.98);
}
} // namespace armada

// THUNDERHEAD CIRCUIT. The raceway feeds on storms: a collector draws
// lightning out of a cloud, then ceramic pylons carry the charge away.
namespace circuit
{
constexpr Color Blue=0x30538b, Steel=0x446fae, Shell=0x70ebfa, SparkBlue=0x91ffff;
constexpr Color Dark=0x262357, Amber=0xff9937;

void Gauge(Batch& b,P p,double r,double angle)
{
    P n=Forward(1);
    b.Tube(p-n*(r*.31),p+n*(r*.08),r*.9,r,Dark,16);
    b.Disc(p+n*(r*.094),n,r*.82,Linen,16);
    b.Hoop(p+n*(r*.11),n,r*.91,r*.09,Amber,16,5);
    for(int i=-4;i<=4;i++)
    {
        P v=Dial(.49*i,r);
        Strut(b,p+v*(i%2?.6:.47)+n*(r*.12),p+v*.74+n*(r*.12),r*.047,i>=3?Vermilion:Blue);
    }
    P center=p+n*(r*.19);
    b.Tube(center,center+Dial(angle,r*.72),r*.096,r*.029,Vermilion,6);
    b.Ball(center,P(.09,.15,.15)*r,Dark,7,4);
}

void Dynamo(Batch& b,P center,double r)
{
    const P n=Forward(1);
    b.Tube(center-n*(r*.49),center,r*.79,r,Dark,16);
    b.Hoop(center,n,.927*r,.102*r,Shell,20,5);
    for(int j=0;j<8;j++)
    {
        const double angle=j*UE_DOUBLE_PI/4;
        const P inner=center+Dial(angle,r*.12), outer=center+Dial(angle+.36,r*.87);
        const P tip=center+Dial(angle+.84,r*.76)+n*(r*.09);
        b.Face(inner,outer,tip,Steel,n);
        b.Face(inner,tip,center+Dial(angle+.69,r*.17),SparkBlue,n);
        b.Ball(center+Dial(angle,.956*r)+n*(r*.064),P(.063*r),Butter,6,3);
    }
    b.Ball(center+n*(r*.057),P(.21,.27,.27)*r,Honey,9,5);
    b.Disc(center+n*(r*.26),n,r*.118,Dark,6);
}

void Capacitor(Batch& b,P p,double size)
{
    const auto at=[&](double z){return p+Up(z*size);};
    b.Link(p,at(273),63*size,Dark,9);
    for(int i=0;i<5;i++)
    {
        const double z=17+44*i;
        b.Tube(at(z),at(z+23),79*size,64*size,i%2?Shell:Steel,10);
    }
    b.Link(at(225),at(252),75*size,Amber,10);
    b.Ball(at(273),P(62*size),SparkBlue,10,5);
    b.Link(at(269),at(281),69*size,Blue,10);
}

void Collector(Batch& b,bool storm)
{
    b.Tube(Up(-37),Up(169),351,284,Dark,12,false);
    b.Tube(Up(169),Up(508),284,232,Blue,12);
    b.Link(Up(117),Up(169),323,Shell,12);
    b.Link(Up(479),Up(545),305,Dark,12);
    b.Tube(Up(533),Up(899),228,198,0x2194bf,12);
    b.Tube(Up(899),Up(1030),244,119,Blue,12);
    for(int j=0;j<12;j++)
    {
        double a=j*UE_DOUBLE_PI/6;
        P d=Ray(a);
        Strut(b,d*231+Up(518),d*202+Up(902),15,Dark);
        Strut(b,d*248+Up(305),d*224+Up(495),22,Steel);
        P lo=d*244+Up(565),hi=d*215+Up(j%3?826:733);
        P tangent=Ray(a+UE_DOUBLE_HALF_PI,15);
        b.Quad(lo-tangent,lo+tangent,hi+tangent,hi-tangent,0x3fedfc,Snow,d);
        P start=d*295+Up(167);
        Strut(b,start,start+d*25+Up(61),18,j%2?Linen:Dark);
    }
    for(int z : {547,873,906,1009})
        b.Link(Up(z-17),Up(z+14),z>999?163:z>850?261:287,z==873?Shell:Amber,12);
    Dynamo(b,P(277,0,343),196);
    Gauge(b,P(225,0,713),117,storm?.74:-.89);
    for(int s : {-1,1})
    {
        // Crooked intake pipes with a different head height on each side.
        double z=641+112*s;
        P elbow(0,s*371,291),head(0,s*371,z);
        b.Link(Up(291),elbow,76,Amber,9);
        b.Ball(elbow,P(79),0xe26732,8,5);
        b.Link(elbow,head,69,Amber,9);
        for(double t : {.22,.69})
        {
            P p=elbow+(head-elbow)*t;
            b.Link(p-Up(15),p+Up(15),83,Blue,9);
        }
        b.Tube(head-Up(55),head,71,106,Dark,10);
        b.Hoop(head,Up(1),103,13,Shell,12,4);
        for(int j=0;j<4;j++)
        {
            P puff=head+P(0,s*j*29,31+j*64);
            b.Ball(puff,P(1,1.1,1.)*(63+j*14),j%2?0xb8d7fa:0xe2eeff,8,4);
        }
    }
    if(!storm)
    {
        // Clear-weather station: a cup anemometer on the roof.
        b.Link(Up(1013),Up(1284),23,Dark,8);
        b.Ball(Up(1262),P(59),Honey,9,5);
        for(int j=0;j<3;j++)
        {
            double a=.81+j*UE_DOUBLE_TWO_PI/3;
            P cup=Ray(a,246,1248),n=Ray(a+UE_DOUBLE_HALF_PI);
            Strut(b,Up(1250),cup,13,Dark);
            b.Ball(cup,P(64,86,86),Amber,9,5,n.Rotation());
            b.Hoop(cup+n*31,n,78,12,Butter,12,5);
            b.Disc(cup+n*61,n,56,Blue,10);
        }
        return;
    }
    Capacitor(b,Up(1011),.93);
    for(int s : {-1,1})
    {
        P fork(0,146*s,1176);
        b.Link(Up(975),fork,19,Amber);
        b.Tube(fork,P(0,s*201,1375),21,4,Shell,7);
    }
    const P bolt[]={Up(1265),P(0,-98,1423),P(0,73,1425),P(0,-72,1613),P(0,81,1706)};
    for(int j=0;j<4;j++)
    {
        b.Link(bolt[j],bolt[j+1],32,Honey,5);
        Strut(b,bolt[j]+Forward(29),bolt[j+1]+Forward(29),12,Snow);
    }
    // A low, dark, scalloped shelf under the storm head.
    b.Ball(Up(1695),P(311,447,118),0x474087,10,5);
    for(int k=-2;k<=2;k++)
    {
        P p(-53+46*(k%2),177*k,1850-k*k*24);
        b.Ball(p,P(231,208,221-21*k*k),k%2?0x554b9d:0x695db4,9,5);
        b.Ball(p+P(-11,-33,112),P(169,148,114),0x8d88d8,8,4);
    }
}

void Pylon(Batch& b)
{
    b.Tube(Up(-39),Up(252),163,92,Dark,9);
    b.Link(Up(90),Up(126),166,Amber,9);
    for(int s : {-1,1})
    {
        P foot(0,83*s,208);
        b.Tube(foot,P(0,29*s,732),22,15,Steel,6);
        for(int j=0;j<4;j++)
            Strut(b,P(0,(83-j*13)*s,208+j*131),P(0,(70-j*13)*-s,339+j*131),9,Shell);
        Capacitor(b,P(0,s*173,647),.39);
    }
    b.Box(Up(638),P(37,213,16),Dark);
    Capacitor(b,Up(710),.79);
    b.Link(Up(705),Up(735),97,Amber,9);
    for(int j=-2;j<3;j++) for(int k=0;k<2;k++)
        b.Box(P(43,j*56,552+56*k),P(7,28,28),(j+k)%2?Dark:Snow);
    b.Box(P(34,0,576),P(8,149,72),Blue);
    Dynamo(b,P(98,0,308),117);
}

void Dress(Landscape& land,const garden::Course& course)
{
    Batch mill,wind,tower,meter,coils;
    Collector(mill,true);
    Collector(wind,false);
    Pylon(tower);
    auto& b=land.far;
    auto station=[&](const Batch& art,double x,double y,double yaw,double scale)
    {
        P foot(x,y,garden::WaterZ);
        b.Add(art,foot,Yaw(yaw),scale);
        Ripples(b,foot,341*scale,Shell);
    };
    station(wind,1390,-1180,134,.54);
    station(mill,3460,3460,211,1.11);
    station(mill,8760,-2150,117,1.28);
    station(wind,-1550,1690,-29,.9);
    auto grid=[&](P a,P d,P end,double size)
    {
        const P points[]={a,d,end};
        for(int k=0;k<3;k++)
        {
            P p=points[k];
            p.Z=garden::WaterZ;
            b.Add(tower,p,Yaw(p.Y<0?121:240),size);
            Ripples(b,p,156*size,Shell);
            if(k==2) break;
            for(int s : {-1,1})
            {
                P insulator=Yaw(p.Y<0?121:240).RotateVector(P(0,173*s,754)*size);
                P q=points[k+1];
                q.Z=garden::WaterZ;
                Cable(b,p+insulator,q+insulator,144*size,7*size,Dark,14);
            }
        }
    };
    grid(P(2540,-3050,0),P(3740,-3460,0),P(5250,-2810,0),1.29);
    grid(P(4870,3130,0),P(6180,1870,0),P(8110,1300,0),1.43);
    grid(P(-720,1410,0),P(449,1490,0),P(1850,2650,0),.8);

    meter.Box(Up(23),P(42,62,23),Blue);
    meter.Box(Up(8),P(47,66,8),Dark);
    meter.Box(Up(49),P(41,67,7),Shell);
    meter.Box(P(-17,0,76),P(20,61,28),Dark);
    Gauge(meter,P(7,0,91),49,.88);
    for(int j=-1;j<=1;j++) meter.Link(P(27,j*41,54),P(27,j*41,67),10,j?Amber:SparkBlue,7);
    for(int j=-3;j<=3;j++) meter.Box(P(43,13*j,29),P(2,3,9),Dark);
    Edges(land,course,meter,74,{{472,-232,150,.88},{2647,229,-122,.95},
        {5297,-678,92,.81},{8462,96,211,.97}});
    coils.Box(Up(12),P(32,65,12),Dark);
    for(int s : {-1,1}) Capacitor(coils,P(0,32*s,23),s<0?.43:.32);
    Cable(coils,P(7,-32,139),P(7,32,111),24,3,Amber,6);
    Edges(land,course,coils,67,{{-221,414,-42,1.1},{-433,-209,12,.98},{2649,-570,116,.72},
        {2670,1892,281,.81},{5198,69,-42,.87},{8245,201,-88,.79}});
}
} // namespace circuit

// STORMSPIRE. Banks of wind harps and crystal pipes flank the ascent.
namespace storm
{
constexpr Color Indigo=0x281749, Ice=0x62ebff, Violet=0x7247b9, Iris=0xad89ff, Pearl=0xffcef9;

void Chime(Batch& b,P anchor,double drop,double r)
{
    P p=anchor-Up(drop);
    Strut(b,anchor,p,r*.063,Butter);
    b.Ball(p,P(.39,.39,.47)*r,Honey,7,4);
    b.Tube(p,p-Up(r*.93),r*.31,r*.74,Violet,9);
    b.Tube(p-Up(r*.93),p-Up(r*1.22),r*.75,r,Iris,9);
    b.Hoop(p-Up(r*1.19),Up(1),r,.12*r,Ice,10,4);
    b.Disc(p-Up(r*1.23),Up(-1),.89*r,Indigo,9);
    Strut(b,p-Up(r*1.21),p-Up(r*2.12),r*.08,Honey);
    b.Ball(p-Up(r*1.94),P(.225,.225,.42)*r,Pearl,7,4);
}

void Feather(Batch& b,P p,P tip,double w,Color base,Color edge)
{
    const P n=Forward(1),v=(n^(tip-p)).GetSafeNormal();
    const P shoulder=p+(tip-p)*.38, ridge=shoulder+n*(w*.44);
    for(int s : {-1,1})
    {
        P fold=shoulder+v*(s*w),web=tip*.53+fold*.47;
        const Color dark=s>0?base:Blend(base,Indigo,.31);
        b.Face(p,fold,ridge,dark,n,true);
        b.Face(ridge,fold,web,Blend(dark,edge,.45),n,true);
        b.Face(ridge,web,tip,s<0?edge:Blend(edge,Linen,.35),n,true);
    }
    Strut(b,p,ridge,w*.09,Pearl);
    Strut(b,ridge,tip,w*.06,Pearl);
}

void Belfry(Batch& b)
{
    b.Tube(Up(-61),Up(566),291,176,Indigo,10,false);
    b.Tube(Up(552),Up(921),177,207,0x4e3183,10);
    for(int j=0;j<10;j++)
    {
        double a=j*UE_DOUBLE_PI/5;
        P p=Ray(a,261,133),tip=Ray(a,180,555),side=Ray(a+UE_DOUBLE_HALF_PI,44);
        b.Quad(p-side,p+side,tip+side*.59,tip-side*.59,0x30235d,Violet,Ray(a));
        b.Face(tip+side*.61,tip-side*.61,tip+Ray(a,27,-149),Iris,Ray(a));
        P chime=Ray(a,203,747);
        b.Ball(chime,P(32,40,112),Indigo,8,4,Yaw(j*36));
        b.Ball(chime+Ray(a,14),P(25,29,96),j%3?Ice:Pearl,8,4,Yaw(j*36));
    }
    for(int z : {130,510,552,882,936})
    {
        double r=z<200?288:z<600?218:244;
        b.Tube(Up(z-31),Up(z+19),r*.92,r,z==552||z==936?Honey:Violet,10);
    }
    b.Link(Up(944),Up(967),256,Ice,10);
}

void Harp(Batch& b)
{
    Belfry(b);
    P root=Up(940);
    b.Tube(root,root+Up(116),189,87,Indigo,10);
    b.Ball(root+Up(161),P(74,150,148),Violet,10,5);
    b.Hoop(root+P(52,0,164),Forward(1),114,16,Honey,16,5);
    Star(b,root+P(85,0,164),103,Linen,4);
    for(int j=0;j<8;j++)
        b.Ball(root+P(66,0,164)+Dial(j*UE_DOUBLE_PI/4,115),P(15),j%2?Ice:Butter,6,4);
    for(int s : {-1,1})
    {
        P elbow=root+P(0,277*s,333),bend=root+P(0,371*s,688),tip=root+P(0,318*s,921);
        b.Tube(root+Up(99),elbow,73,49,Violet,8);
        b.Tube(elbow,bend,54,39,Iris,8);
        b.Tube(bend,tip,42,19,Ice,8);
        b.Ball(elbow,P(62),Honey,8,5);
        b.Ball(bend,P(49),Honey,8,5);
        Gem(b,tip-Up(18),tip+P(0,-62*s,204),51,Violet,Pearl);
        const P shoulder=root+P(40,247*s,208);
        b.Ball(shoulder,P(77,113,142),Indigo,9,5);
        b.Ball(shoulder+Forward(36),P(57,88,111),Violet,9,5);
        b.Ball(shoulder+Forward(80),P(29,51,67),Ice,8,4);
        for(int k=0;k<5;k++)
        {
            P p=shoulder+P(5*k-17,20*s,92-k*44);
            P feather=root+P(18*k,(739-63*k)*s,756-175*k);
            Feather(b,p,feather,87-6*k,k%2?Violet:0x5748bd,k%2?Ice:Pearl);
            if(k==4) Chime(b,p+(feather-p)*.76,147,47);
        }
        Strut(b,root+P(0,343*s,775),root+P(0,268*s,587),17,Honey);
    }
    // A continuous curved soundboard connects the pegs of both arms.
    auto peg=[&](int i){return root+P(0,67*i,FMath::Abs(i)==5?684:664+94*FMath::Cos(i*.94));};
    for(int i=-5;i<=5;i++)
    {
        P pin=peg(i);
        if(i<5) b.Link(pin,peg(i+1),22,Honey,7);
        if(i==-5||i==5) continue;
        P seat=root+P(0,67*i,112+FMath::Abs(i)*55);
        Strut(b,seat,pin,6.5,i%2?Butter:Ice);
        b.Ball(pin,P(25),i%2?Ice:Pearl,7,4);
        b.Ball(seat,P(20),Honey,7,4);
    }
    Star(b,peg(0)+Up(98),99,Butter,4);
}

void Pipes(Batch& b)
{
    b.Tube(Up(-41),Up(221),221,178,Indigo,9);
    for(int i=-2;i<=2;i++)
    {
        double z=839-i*i*109;
        P foot(0,72*i,161),top(0,92*i,z);
        b.Tube(foot,top,37,47,Violet,8);
        b.Tube(top-Up(69),top,46,62,Iris,8);
        b.Link(top-Up(17),top+Up(9),65,Honey,8);
        b.Disc(top+Up(10),Up(1),49,Indigo,8);
        Gem(b,top,top+P(0,i*28,141),34,Ice,Pearl);
        b.Box(top+P(47,0,-116),P(6,15,28),Indigo);
    }
    b.Link(P(0,-186,351),P(0,186,351),24,Ice,8);
    for(int s : {-1,1}) Feather(b,P(0,124*s,203),P(0,379*s,682),59,Indigo,Ice);
    Star(b,P(46,0,344),93,Butter,4);
    for(int k=0;k<3;k++)
        b.Link(Up(40+53*k),Up(59+53*k),221-11*k,k==1?Ice:Violet,9);
}

void Dress(Landscape& land,const garden::Course& course)
{
    WallPanels(land,course,false);
    Batch harp,pipes,feathers;
    Harp(harp);
    Pipes(pipes);
    auto place=[&](const Batch& art,double x,double y,double yaw,double size)
    {
        P p(x,y,garden::WaterZ);
        land.far.Add(art,p,Yaw(yaw),size);
        Ripples(land.far,p,(&art==&harp?279:212)*size,0x8fbdff);
        return p+Up((&art==&harp?852:735)*size);
    };
    place(harp,1570,-1240,138,.52);
    place(harp,4550,3440,221,1.22);
    const P belfry=place(harp,10140,2060,216,1.76);
    place(harp,-1310,1540,-47,.95);
    const P inlet=place(pipes,2730,-2390,108,.87);
    const P bend=place(pipes,6110,-2350,103,1.39);
    place(pipes,2960,3030,267,1.33);
    const P east=place(pipes,7770,2310,242,1.97);
    const P west=place(pipes,10060,-2150,150,2.28);
    place(pipes,-1140,-1210,39,1.09);

    // Lines of resonators run along the remote shore, behind both branches.
    auto carillon=[&](P a,P d,double drop)
    {
        Cable(land.far,a,d,drop,7,Butter,16);
        for(int i=1;i<8;i++)
        {
            const P point=Sag(a,d,drop,i*.125);
            Chime(land.far,point,i%2?93:165,i%2?43:58);
        }
    };
    carillon(inlet,bend,159);
    carillon(east,belfry,264);
    carillon(west,belfry,364);

    // A few small wind organs along the ascent, composed around the beacons.
    feathers.Tube(P(0),Up(21),57,46,Indigo,8);
    feathers.Tube(Up(19),Up(44),39,54,Violet,8);
    feathers.Link(Up(41),Up(48),56,Honey,8);
    for(int i=-2;i<=2;i++)
    {
        P p(6-i*i*3,i*14,44),tip=p+P(12,i*31,97-i*i*14);
        Feather(feathers,p,tip,17,i%2?Violet:Indigo,i%2?Ice:Pearl);
    }
    Star(feathers,P(53,0,41),18,Linen,4);
    Edges(land,course,feathers,62,{{457,237,206,.98},{-414,-296,12,1.},
        {3447,2056,201,.71},{3692,-1794,232,.72},{4960,805,-71,.83},{4059,-650,97,.86}});
    Edges(land,course,pipes,225,{{-228,428,-13,.133},{3710,1702,172,.121},
        {3551,-1726,37,.106},{3777,-422,148,.131}});
}
} // namespace storm
} // namespace orchard::celestial
