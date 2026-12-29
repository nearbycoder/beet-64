#include "BiomeArtModels.h"

namespace orchard
{
namespace arena
{
using namespace biome;
constexpr Color Plum=0x54284d, Brass=0xe8902c, Jade=0x189978, Iron=0x303556,
    Grape=0x802f88, Cherry=0xd93350, Deep=0x201739, Ice=0x74d7fb;

void Mosaics(Batch& b,P origin,int id,const Palette& ink)
{
    // The player's shadow is at +3 and a warning marker is at +8 cm.
    // Keep the entire inlay below both and avoid the red hazard palette.
    const Color line=Blend(ink.turf,ink.loam,.26), shadow=Blend(line,Navy,.14);
    const Color glint=Blend(ink.turf,Butter,.46), pale=Blend(ink.edge,ink.turf,.47);
    const double turn=UE_DOUBLE_TWO_PI;
    const int rays=id<2?6:id<4?8:id<6?12:id<8?10:id<10?5:7;
    auto at=[&](double angle,double r,double z=1.4){return origin+Ray(angle,r,z);};
    for(int k=0;k<rays*6;k++)
    {
        double a=k*turn/(rays*6),d=a+turn/(rays*6);
        auto strip=[&](double r,double w,Color inner,Color outer)
        {
            b.Quad(at(a,r),at(d,r),at(d,r+w),at(a,r+w),inner,outer,Up(1));
        };
        strip(678,8,shadow,line);
        strip(688,37,k%2?pale:line,k%2?glint:pale);
        strip(728,7,line,shadow);
        strip(637,6,pale,glint);
        strip(232,9,pale,line);
        strip(182,4,line,glint);
        if(k%2==0)
        {
            const double u=a+.5*turn/(rays*6);
            const double r=k%6==0?505:595;
            b.Face(at(a,634),at(d,634),at(u,r),k%6==0?line:pale,Up(1));
        }
    }
    // A different tile repeat in every arena. The inner field remains quiet.
    for(int k=0;k<rays;k++)
    {
        double a=turn*k/rays;
        P v=at(a,343),w=at(a,489),n=Ray(a+turn*.25,43);
        b.Quad(at(a,246),v+n,w,v-n,glint,pale,Up(1));
        b.Quad(v-n*.56,v+Ray(a,66),v+n*.56,v-Ray(a,55),line,pale,Up(1));
        b.Face(at(a,167),at(a+turn/rays*.5,80),origin+Up(1.45),pale,Up(1));
        b.Face(at(a,167),at(a-turn/rays*.5,80),origin+Up(1.45),line,Up(1));
    }
}

// All facades face local +X. Their nearest support is beyond the last
// island. The side of the bell that the player approaches is always clear.
void Base(Batch& b,P p,double r,Color body,Color edge)
{
    b.Tube(p-Up(2420),p-Up(38),r*.69,r*.91,body,12);
    b.Tube(p-Up(97),p-Up(32),r*.87,r,edge,12);
    b.Link(p-Up(33),p,r,body,12);
    b.Hoop(p-Up(7),Up(1),r,8,edge,12);
}
void Hive(Batch& b,P p,int side)
{
    Base(b,p,238,Bark,Honey);
    for(int j=-1;j<=1;j++)
    {
        P v=p+Across(j*149)+Up(29);
        for(int k=0;k<(j==0?4:3);k++)
        {
            P o=v+Up((j?94:0)+k*174);
            b.Link(o-Forward(86),o,96,Brass,6);
            b.Disc(o+Forward(1),Forward(1),80,k%2?0xff9320:0xc96723,6);
            b.Hoop(o+Forward(7),Forward(1),91,11,Honey,6,5);
            b.Hoop(o+Forward(11),Forward(1),82,3,Butter,6,4);
            if(k==1 && j==side) b.Model(Part::Hive,o+P(36,0,-53),P(1.91),0xd47920,0xffdb65);
        }
    }
    for(int s:{-1,1})
    {
        P stem=p+P(62,183*s,10),flower=stem+P(0,71*s,s==side?503:336);
        b.Link(stem,flower,10,Jade);
        Blade(b,stem+Up(109),stem+P(21,103*s,203),Forward(1),36,25,Jade,0xb0ef57);
        Petals(b,flower,Forward(1),77,Honey,Bark,9);
    }
}

void Press(Batch& b,P p,int side)
{
    Base(b,p,245,Bark,Brass);
    for(int j=-1;j<=1;j++) b.Box(p+P(-44,j*137,296),P(26,26,315),Oak);
    for(int j=0;j<16;j++)
    {
        P v=Ray(j*UE_DOUBLE_TWO_PI/16,177);
        b.Box(p+v+Up(192),P(14,35,191),j%2?Oak:0xd9793c,Yaw(j*22.5));
    }
    for(int j:{17,95,311,369})
    {
        b.Hoop(p+Up(j),Up(1),189,14,Iron,16);
        b.Hoop(p+Up(j+9),Up(1),191,6,Brass,16);
    }
    b.Disc(p+Up(364),Up(1),173,0xa72241);
    for(int j=0;j<7;j++)
    {
        P apple=p+Ray(j*2.4,j?123:0,j==0?468:388);
        b.Ball(apple,P(62,64,60),j%2?Cherry:0xf24c33,10,6,FRotator::ZeroRotator,true);
        b.Link(apple+Up(44),apple+P(0,12*side,88),6,Bark);
        Blade(b,apple+Up(63),apple+P(11,63*side,91),Forward(1),18,7,0x227444,0x83d533);
    }
    b.Box(p+Up(583),P(73,241,23),Oak);
    b.Box(p+Up(612),P(77,246,8),Honey);
    b.Link(p+P(0,-212,584),p+P(0,-212,360),13,Bark);
    Wheel(b,p+P(203,0,189),93,Plum,Honey,false);
    Pennant(b,p+Up(614),215,Cherry,side);
}

void Pier(Batch& b,P p,int side,bool fort)
{
    Base(b,p,219,fort?0x5a647d:Oak,fort?Iron:Brass);
    const Color sail=fort?Navy:Linen;
    const Color stripe=fort?Honey:Vermilion;
    double top=side==1?724:637;
    b.Tube(p,p+Up(top),29,13,Oak,8);
    b.Link(p+P(0,-241,top-105),p+P(0,241,top-105),14,Bark);
    for(int j=0;j<7;j++)
    {
        double z0=top-108-j*54,z1=z0-54;
        auto at=[&](double z,int s){return p+P(29+56*FMath::Sin((top-108-z)/378*UE_DOUBLE_PI),s*(177.+.093*(top-z)),z);};
        Color c=(j==0||j==6)?stripe:sail;
        b.Quad(at(z0,-1),at(z0,1),at(z1,1),at(z1,-1),c,Blend(c,Ice,.09),Forward(1));
        for(int s:{-1,1}) b.Link(at(z0,s),at(z1,s),5,Brass,5);
    }
    for(int s:{-1,1}) b.Link(p+Up(top),p+P(0,s*205,13),4,Linen,5);
    P o=p+P(94,0,top-297);
    if(fort)
    {
        b.Hoop(o+Up(66),Forward(1),23,8,Honey,12);
        b.Link(o+Up(48),o-Up(76),10,Honey);
        b.Link(o+P(0,-33,15),o+P(0,33,15),9,Honey);
        for(int s:{-1,1})
        {
            b.Link(o-Up(76),o+P(0,s*69,-31),11,Honey);
            b.Face(o+P(0,s*82,-9),o+P(0,s*40,-29),o+P(0,s*78,-60),Honey,Forward(1),true);
        }
        for(int j=-2;j<=2;j++) b.Box(p+P(143,72*j,48),P(59,25,50),0x798aa5);
    }
    else
    {
        b.Hoop(o,Forward(1),73,20,Vermilion);
        for(int s:{-1,1}) for(int k:{-1,1})
            b.Ball(o+P(2,53*s,k*53),P(23),Linen,7,4);
        b.Box(p+P(85,0,39),P(75,162,39),Oak);
        for(int j=-2;j<=2;j++) b.Ball(p+P(88,62*j,103),P(32,31,63),j%2?Vermilion:Ice,9,5);
    }
    Pennant(b,p+Up(top-49),167,stripe,side);
}
void IcePalace(Batch& b,P p,int side,bool clock)
{
    Base(b,p,213,0x4565a1,Ice);
    if(clock)
    {
        P dial=p+Up(331);
        b.Box(p+Up(195),P(113,156,208),Bark);
        b.Box(p+P(109,0,197),P(16,131,195),0xab5e33);
        for(int j:{-1,1})
        {
            b.Link(p+P(112,j*146,0),p+P(112,j*146,435),21,Brass);
            Fir(b,p+P(-13,j*243,0),j==side?457:326,0x217991,true);
        }
        b.Tube(p+Up(407),p+Up(670),285,0,Cherry,4);
        b.Tube(p+Up(436),p+Up(679),274,0,Snow,4);
        b.Ball(p+Up(679),P(19),Honey);
        P face=dial+Forward(144);
        b.Link(face-Forward(37),face,141,Navy,24);
        b.Hoop(face,Forward(1),130,11,Honey,24);
        b.Disc(face+Forward(2),Forward(1),117,Linen,24);
        for(int k=0;k<12;k++) b.Ball(face+Dial(k*UE_DOUBLE_PI/6,99)+Forward(4),P(7),Bark,6,4);
        b.Link(face+Forward(6),face+Forward(6)+Dial(1.1*side,78),7,Cherry);
        b.Link(face+Forward(9),face+Forward(9)+Dial(-.42*side,95),6,Navy);
        Wheel(b,p+P(134,0,87),66,Brass,Butter,true);
    }
    else
    {
        Cluster(b,p+P(-23,0,0),672,0x2943ab,0xabfaff);
        for(int j=-1;j<=1;j++)
            Gem(b,p+P(131,j*144,0),p+P(121+24*j,j*228,j==side?470:j?334:253),68,0x4998ec,Snow);
        P o=p+P(212,0,236);
        for(int j=0;j<6;j++)
        {
            const double a=UE_DOUBLE_PI*j/3;
            b.Link(o,o+Dial(a,134),7,Snow,5);
            for(int s:{-1,1}) b.Link(o+Dial(a,67),o+Dial(a,67)+Dial(a+s*.9,43),6,Ice,5);
        }
        b.Ball(o,P(20),Honey);
    }
}
void Foundry(Batch& b,P p,int side,bool lava)
{
    Base(b,p,202,Iron,Brass);
    if(lava)
    {
        for(int k=-2;k<=2;k++)
        {
            double h=k==0?390:k==side?455:237;
            P pt=p+P(-83*FMath::Abs(k),k*107,0);
            b.Tube(pt,pt+Up(h),93,78,k%2?Deep:Iron,6);
            b.Link(pt+Up(h-37),pt+Up(h-18),81,0xff6731,6);
            b.Tube(pt+Up(h),pt+P(-77,side*54,h+154),68,0,Plum,6);
        }
        P o=p+P(135,0,199);
        b.Link(o-Up(200),o+Up(45),78,0x8a2433,8);
        b.Tube(o+Up(22),o+Up(134),67,107,Iron,8);
        b.Hoop(o+Up(129),Up(1),107,13,Brass,8);
        for(int k=0;k<9;k++)
        {
            auto q=o+Ray(k*2.4,k?53:0,137);
            Gem(b,q,q+P(-32,21*FMath::Sin(4.*k),k?108+54*FMath::Cos(3.*k):206),29,0xe93c1c,Butter);
        }
    }
    else
    {
        for(int j:{-1,1})
        {
            P foot=p+Across(j*129),top=p+P(0,j*75,594);
            b.Link(foot,top,22,Oak,6);
            b.Link(foot,top-Across(150*j),12,Bark,6);
            b.Link(top,p+P(0,j*166,269),14,Iron,6);
            b.Box(top,P(81,92,19),Brass);
        }
        Wheel(b,p+P(38,0,435),153,0xac5626,Honey,true);
        Wheel(b,p+P(78,side*102,196),95,Iron,Brass,true);
        b.Link(p+P(-105,0,0),p+P(-105,0,786),64,Iron,10);
        for(int j=0;j<5;j++) b.Link(p+P(-105,0,131+j*156),p+P(-105,0,163+j*156),73,Brass,10);
        Pennant(b,p+Up(589),207,Jade,side);
    }
}
void Airship(Batch& b,P p,int side,bool storm)
{
    if(storm)
    {
        Base(b,p,178,Deep,0x459dbb);
        b.Tube(p,p+Up(508),131,87,0x453277,8);
        for(int j=0;j<5;j++)
            b.Link(p+Up(j*100+45),p+Up(j*100+61),134-8*j,j%2?Ice:Honey,8);
        P o=p+Up(408);
        for(int s:{-1,1}) for(int j=0;j<5;j++)
        {
            P root=o+P(0,s*(47+j*21),-j*29);
            Gem(b,root,root+P(-28,s*(275-j*47),232-j*29),39,0x6573d7,Linen);
        }
        Gem(b,o+Up(20),o+Up(304),66,0x4d4db5,Ice);
        b.Disc(o+Forward(109),Forward(1),106,Deep,16);
        b.Hoop(o+Forward(112),Forward(1),101,10,Honey,16);
        Star(b,o+Forward(119),81,Ice,4);
    }
    else
    {
        P o=p+Up(side==1?433:556);
        for(int j=0;j<14;j++)
        {
            double a=j*UE_DOUBLE_TWO_PI/14,d=(j+1)*UE_DOUBLE_TWO_PI/14;
            for(int k=-3;k<3;k++)
            {
                auto node=[&](double angle,int lane)
                {
                    double t=lane*.44;
                    return o+Ray(angle,208*FMath::Cos(t),268*FMath::Sin(t));
                };
                b.Quad(node(a,k),node(d,k),node(d,k+1),node(a,k+1),j%2?Vermilion:Linen,
                    j%2?Cherry:Butter,Ray(a));
            }
        }
        for(int s:{-1,1})
        {
            b.Link(o+Up(s*264),o+Up(s*245),62,Brass,12);
            b.Link(o+P(0,s*91,-313),o+P(0,s*133,-175),6,Bark,6);
        }
        b.Box(o-Up(341),P(74,98,46),Oak);
        b.Box(o-Up(295),P(76,104,11),Brass);
        Wheel(b,o+P(66,0,-346),42,Navy,Butter,false);
        Pennant(b,o+Up(248),146,Navy,side);
    }
}
void Court(Batch& b,P p,int side,bool throne)
{
    Base(b,p,196,Deep,Brass);
    if(throne)
    {
        P last=p;
        for(int j=1;j<=8;j++)
        {
            P q=p+P(0,side*87*FMath::Sin(j*.69),j*77);
            b.Tube(last,q,61-j*4,57-j*4,0x432047,8);
            b.Tube(last,last+P(26,side*(j%2?-125:125),54),28,0,0xab2a59,6);
            last=q;
        }
        for(int j=0;j<9;j++)
        {
            double a=j*UE_DOUBLE_TWO_PI/9;
            Blade(b,last+Dial(a,58),last+Dial(a,207)+Forward(63),Forward(1),64,44,Plum,j%2?Cherry:0x832558);
        }
        b.Ball(last,P(87,116,93),0xe36929,10,6);
        b.Ball(last+Forward(48),P(51,86,61),Butter);
        b.Ball(last+Forward(91),P(16,17,49),Deep,7,4);
        for(int j:{-1,1}) Blade(b,p+Up(150),p+P(0,223*j,398),Forward(1),70,37,Deep,Grape);
    }
    else
    {
        b.Tube(p,p+Up(574),46,31,Cherry,9);
        for(int j:{37,476,541}) b.Link(p+Up(j),p+Up(j+21),56,Honey,10);
        b.Box(p+Up(546),P(39,261,19),Plum);
        b.Box(p+Up(571),P(42,267,6),Brass);
        for(int j=-2;j<=2;j++)
        {
            P q=p+P(44,113*j,524);
            double d=156+71*FMath::Sin(j*side*2.3);
            b.Link(q,q-Up(d),3,Honey);
            PaperLamp(b,q-Up(d),j?43:59,j%2?0xff9050:0xf74772);
            b.Box(q-Up(d+122),P(4,13,43),Linen);
        }
        Star(b,p+Up(628),81,Honey,6);
        for(int j=0;j<3;j++) PaperLamp(b,p+P(39,(j-1)*141,96),55,j==1?0xf4ac4f:Cherry);
    }
}
}

void Landscape::Arena(const garden::Course& c)
{
    using namespace arena;
    if(c.jobs[3].kind!=garden::Job::Boss) return;
    const P center=Vec(c.jobs[3].p);
    const int id=index/2;
    int floorId=-1;
    c.floor(c.jobs[3].p+garden::V(0,0,12),0,&floorId);
    if(floorId<0) return;
    Mosaics(detail,center,id,ink);
    const auto& extent=c.plots[floorId].extent;
    for(int s:{-1,1})
    {
        Batch m;
        const P p(0);
        switch(id)
        {
            case 0: Hive(m,p,s); break;
            case 1: Press(m,p,s); break;
            case 2: case 3: Pier(m,p,s,id==3); break;
            case 4: case 5: IcePalace(m,p,s,id==4); break;
            case 6: case 7: Foundry(m,p,s,id==7); break;
            case 8: case 9: Airship(m,p,s,id==9); break;
            case 10: case 11: Court(m,p,s,id==11); break;
        }
        // Break symmetry slightly to keep an open window on the skyline.
        P at=center+P(extent.x+441+s*73,s*(extent.y*.69+31),s>0?3:-73);
        far.Add(m,at,Yaw(180+17*s),s>0?1.:.86);
    }
}
}
