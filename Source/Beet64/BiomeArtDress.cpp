#include "BiomeArtModels.h"

namespace orchard::biome
{
namespace
{
using Ground=garden::Ground;

// Soft ground, path, flower and trim. Avoid the yellow pickup colour on
// small, detached objects, especially in the darker courses.
struct BorderPaint { Color track, petal, accent; };
constexpr BorderPaint trim[]={
    {0xefad5c,0xfff7e8,0xef3354}, {0xffe29a,0xf94276,0x28b79e},
    {0xc38851,0xf34d66,0xefffea}, {0x85dcec,0xff6ae6,0xf4fff8},
    {0x90afb6,0xff546a,0xe6eeed}, {0xb4ddff,0xf8648d,0x3685b9},
    {0xf4cfc8,0xc84560,0x6084b8}, {0x60bddc,0xc576fa,0xf0fffc},
    {0x90b9f6,0x5955db,0xf1feff}, {0xe9954c,0xe73956,0x52995d},
    {0xd67d45,0x51d5bc,0x7e3a43}, {0xc05442,0xff8760,0x49c5bd},
    {0x67436e,0xff683b,0xef9d74}, {0xd2f482,0xff72af,0xffffdc},
    {0xbf804f,0xff4e60,0xf7edd4}, {0x4094ba,0xb59cff,0xeeffff},
    {0x6f51ac,0x75ecfa,0xff8dec}, {0x33759e,0xef79ec,0x6af4f9},
    {0x955375,0xff6999,0xffdec1}, {0x5b60c8,0x8af5ff,0xf4e3ff},
    {0x693765,0xfe2770,0xca7bab}
};

void PileOfApples(Batch& b)
{
    b.Tube(P(0),Up(82),51,61,Oak,12);
    for(int h : {17,66}) b.Hoop(Up(h),Up(1),h==17?55:61,6,Bark,12,4);
    for(int j=0;j<7;j++)
    {
        P p=j?Ray(j*UE_DOUBLE_PI/3,39,86):Up(103);
        b.Ball(p,P(19,19,18),j%3?0xeb2334:0xe8622a,8,5);
        b.Link(p+Up(14),p+P(4,0,27),2.4,Bark,5);
        Blade(b,p+Up(19),p+P(-3,19,28),Forward(1),6,1,0x238041,0x99e332);
    }
}

void DockPost(Batch& b,P p,double h)
{
    b.Tube(p,p+Up(h),17,13,Oak,8);
    b.Link(p+Up(h-8),p+Up(h+3),17,0xffba60,8);
    for(int i=0;i<3;i++) b.Hoop(p+Up(h-17-i*7),Up(1),16,3.7,Linen,10,4);
}

void LifeRing(Batch& b)
{
    for(int s : {-1,1}) DockPost(b,Across(81*s),117);
    for(int j=0;j<8;j++)
    {
        auto arc=[&](double t){return P(0,t*80,74+t*t*21.);};
        b.Link(arc(j*.25-1),arc((j+1)*.25-1),4,Butter,6);
    }
    b.Hoop(P(6,0,51),Forward(1),37,12,Vermilion,16,6);
    for(int i=0;i<4;i++)
    {
        const double a=i*UE_DOUBLE_HALF_PI;
        b.Link(P(6,0,51)+Dial(a-.28,37),P(6,0,51)+Dial(a+.28,37),13,Linen,8);
    }
}

void Lookout(Batch& b)
{
    // A gull standing on two webbed feet on the highest piling.
    DockPost(b,P(0),142);
    DockPost(b,Across(65),79);
    for(int s : {-1,1})
    {
        b.Link(P(0,9*s,147),P(0,10*s,173),3,Honey,6);
        b.Ball(P(5,9*s,147),P(14,8,3),0xff9831,7,4);
    }
    b.Ball(Up(187),P(46,29,28),Snow,11,6);
    b.Ball(P(29,0,218),P(23,24,25),Snow,10,6);
    b.Tube(P(47,0,214),P(79,0,209),9,2,Honey,7);
    for(int s : {-1,1})
    {
        b.Ball(P(39,19*s,221),P(5),Navy,7,4);
        b.Ball(P(-4,23*s,191),P(33,9,15),0x93b6d9,8,5,FRotator(11,0,0));
        b.Tube(P(-26,22*s,187),P(-68,18*s,202),11,1,Navy,6);
    }
    b.Hoop(Up(26),Up(1),32,8,0xffcf74,14,5);
    b.Hoop(Up(39),Up(1),28,7,Linen,14,5);
}

void Oyster(Batch& b)
{
    for(int k=-3;k<=3;k++)
    {
        P d=Dial(k*.32,79);
        b.Ball(P(-23,0,14)+d*.49,P(54,13,11),k%2?0xef87c8:0xbf65d2,7,4,d.Rotation());
    }
    b.Ball(P(12,0,17),P(43,62,17),0xf89fd8,9,5);
    b.Ball(P(8,0,43),P(24),0xeaffff,10,6);
}

void Cannon(Batch& b)
{
    b.Box(Up(29),P(55,35,22),Oak);
    P a(-31,0,54),d(87,0,99);
    b.Ball(a,P(39),Navy,10,5);
    b.Tube(a,d,36,23,Navy,10);
    b.Hoop(d,d-a,25,8,Honey,12,5);
    b.Disc(d+Forward(1),d-a,21,0x170e31,10);
    for(int s : {-1,1})
    {
        b.Link(P(0,32*s,31),P(0,52*s,31),31,Bark,9);
        b.Ball(P(0,53*s,31),P(11),Honey,7,4);
    }
    for(int j=0;j<3;j++) b.Ball(P(-75+j*41,72,17),P(19),Navy,8,5);
}

void Slalom(Batch& b)
{
    for(int s : {-1,1})
    {
        b.Link(Across(s*49),P(0,s*51,149),4,Vermilion,6);
        b.Ball(P(0,s*51,149),P(7),Butter,7,4);
    }
    b.Box(Up(107),P(4,51,31),0xe93655);
    for(int s : {-1,1}) b.Link(P(5,s*29,96),P(5,0,124),6,Snow,6);
    b.Ball(P(0,0,3),P(43,72,14),Snow,9,4);
}

void Timepiece(Batch& b)
{
    b.Tube(P(0),Up(45),61,37,Bark,8);
    b.Box(Up(103),P(26,53,61),Oak);
    b.Tube(Up(151),Up(219),88,0,0xbe2947,8);
    b.Tube(Up(175),Up(231),67,0,Snow,8);
    b.Link(P(19,0,103),P(39,0,103),44,Linen,16);
    b.Hoop(P(39,0,103),Forward(1),46,6,Honey,16,4);
    b.Link(P(44,0,103),P(44,26,111),4,Navy,5);
    b.Link(P(44,0,103),P(44,-6,135),4,Navy,5);
    Wheel(b,P(37,39,40),36,Navy,Honey,true);
}

void Urn(Batch& b,P p,double size,Color color)
{
    b.Tube(p,p+Up(59*size),size*31,size*49,color,10);
    b.Tube(p+Up(59*size),p+Up(98*size),size*49,size*25,color,10);
    b.Tube(p+Up(98*size),p+Up(112*size),size*25,size*31,color,10);
    b.Hoop(p+Up(112*size),Up(1),31*size,5*size,Honey,10,4);
    b.Disc(p+Up(112.4*size),Up(1),25*size,Bark,10);
    b.Hoop(p+Up(57*size),Up(1),48*size,size*5,Linen,10,4);
    for(int s : {-1,1}) b.Hoop(p+P(0,39*s,82)*size,Forward(1),16*size,6*size,Honey,9,4);
}

void MineCart(Batch& b)
{
    for(int s : {-1,1}) b.Box(P(28*s,0,5),P(5,127,6),Navy);
    for(int i=-2;i<=2;i++) b.Box(P(0,i*49,3),P(51,10,4),Bark);
    b.Box(Up(63),P(47,67,34),Oak);
    for(int s : {-1,1})
    {
        b.Box(Up(66+s*29),P(52,71,7),Navy);
        b.Link(P(13,39*s,27),P(47,39*s,27),21,Navy,9);
        b.Ball(P(48,39*s,27),P(8),Honey,7,4);
    }
    for(int j=0;j<5;j++)
    {
        P p=Ray(j*2.4,27,94);
        Gem(b,p,p+P(-9,7,j%2?55:39),19,j%2?0x118274:0xb95b39,j%2?0x63fdd1:0xffc174);
    }
}

void FireRose(Batch& b)
{
    for(int i=0;i<6;i++)
    {
        const double a=i*UE_DOUBLE_PI/3;
        P p=Ray(a,39);
        b.Tube(p,p+Up(i%2?48:27),24,21,0x46294b,6);
        Blade(b,Up(39),p*1.31+Up(i%2?91:73),Up(1),22,16,0xc32146,0xff771a);
    }
    Gem(b,Up(39),P(14,11,131),27,0xf04a18,0xffdf39);
}

void Pinwheel(Batch& b)
{
    P center=Up(181);
    b.Tube(P(0),center,8,5,Lagoon,8);
    for(int s : {-1,1}) Blade(b,Up(36),P(6,s*78,81),Forward(1),18,9,0x127758,0x9fe448);
    constexpr Color sails[]={0xff4b8b,0x84db54,0x48d8e2,0xff9334,0xf176f9,0xffdc41};
    for(int k=0;k<6;k++)
    {
        const double a=k*UE_DOUBLE_PI/3;
        P edge=center+Dial(a,94),fold=center+Dial(a+.66,65)+Forward(24);
        b.Face(center,edge,fold,sails[k],Forward(1),true);
        b.Face(center,fold,center+Dial(a+1.,57),Blend(sails[k],Linen,.44),Forward(1),true);
    }
    b.Ball(center+Forward(11),P(21),Linen,9,5);
    b.Ball(center+Forward(26),P(11),Honey,8,5);
}

void SignalMast(Batch& b)
{
    DockPost(b,P(0),303);
    b.Link(P(0,-98,259),P(0,98,259),6,Bark,6);
    for(int s : {-1,1})
    {
        P p(0,s*58,221);
        b.Box(p,P(4,34,33),s<0?Lagoon:Vermilion);
        b.Box(p,P(6,12,33),Linen);
        if(s<0) b.Box(p,P(6,34,9),Linen);
        b.Link(p-Up(31),P(0,39*s,11),3,Butter,5);
    }
    b.Hoop(Up(43),Up(1),32,8,Linen,11,5);
    b.Hoop(Up(55),Up(1),28,7,Oak,11,5);
}

void RaceFlag(Batch& b)
{
    b.Link(P(0),Up(186),7,Navy);
    b.Ball(Up(186),P(13),Honey,7,4);
    for(int k=0;k<6;k++) for(int j=0;j<4;j++)
        b.Box(P(0,13+21*k,102+21*j),P(4,10.5,10.5),(k+j)%2?Navy:Linen);
    b.Tube(P(0),Up(33),44,28,0x4874b5,8);
}

void ElectricPost(Batch& b,bool charged)
{
    b.Tube(P(0),Up(121),33,13,Navy,8);
    for(int j=0;j<4;j++) b.Hoop(Up(24+26*j),Up(1),33-3*j,9,j%2?0x50eceb:0xa695ff,10,4);
    b.Ball(Up(135),P(31),charged?0xc68bff:0xa5f7ff,9,6);
    if(charged)
    {
        b.Hoop(Up(135),P(0,1,.31),48,5,Honey,12,5);
        b.Tube(Up(157),P(0,19,205),12,0,Linen,5);
    }
}

void Moonbells(Batch& b)
{
    for(int i=-1;i<=1;i++)
    {
        P root(0,i*23,0),knee=root+P(0,14*i,143-32*i*i),elbow=knee+P(6,22*i,77),tip=elbow+P(41,22*i,-11);
        b.Tube(root,knee,10,6,Lagoon,7);
        b.Link(knee,elbow,6,0x4cddc1,6);
        b.Tube(elbow,tip,6,4,0x4cddc1,6);
        Bellflower(b,tip,i==0?43:29,i?0x8979ff:0xf860bb,0x82ffff);
        Blade(b,root,knee+P(-6,64*i,17),Forward(1),33,16,0x174a66,0x50fed0);
    }
}

void LanternGate(Batch& b)
{
    for(int s : {-1,1})
    {
        b.Tube(Across(s*61),P(0,s*53,217),11,8,0xcd2744,7);
        b.Link(Across(s*61),P(0,s*60,48),14,Navy,7);
    }
    b.Box(Up(212),P(19,99,13),Navy);
    b.Box(Up(188),P(9,75,7),Honey);
    b.Link(Up(188),Up(156),4,Oak,6);
    PaperLamp(b,Up(117),41,0xff6a47);
    for(int s : {-1,1}) b.Box(P(0,s*96,219),P(19,27,12),Navy,FRotator(0,0,-s*23.));
}

void Telescope(Batch& b)
{
    for(int k=0;k<3;k++) b.Link(Ray(k*2.094,54),Up(109),7,Bark,6);
    P a(-52,0,91),d(99,0,186),v=(d-a).GetSafeNormal();
    b.Tube(a,d,14,36,Navy,11);
    b.Hoop(d,v,36,7,Honey,12,5);
    b.Hoop(a,v,16,5,Honey,10,5);
    b.Disc(d+v,v,32,0x80e5ff,11);
    b.Hoop(a+(d-a)*.53,v,27,4,Honey,11,5);
    b.Ball(Up(107),P(18),Honey,8,5);
}

void Bramble(Batch& b)
{
    P knee(0,-37,93),top(0,22,181);
    b.Tube(P(0),knee,39,19,0x311739,8);
    b.Tube(knee,top,22,12,0x541446,8);
    for(int s : {-1,1})
    {
        b.Tube(knee+Up(26),P(-4,s*95,163),24,0,0x711a4d,7);
        Blade(b,top-Up(37),top+P(-12,61*s,37),Forward(1),24,9,0x2a1d52,0x8a37ac);
    }
    for(int k=0;k<5;k++)
    {
        P p=top+Up(24)+Dial(k*1.257,27);
        b.Ball(p,P(26,24,24),k%2?0xb81755:0xed2754,8,4);
    }
    b.Ball(top+P(17,0,24),P(22),0x49153a,8,5);
}

void Ornament(Batch& b,int id,bool tall)
{
    switch(id)
    {
    case 3:  PileOfApples(b); break; // orchard trees use Landscape::Tree
    case 4:
        if(tall) Palm(b,P(0),310);
        else
        {
            Coral(b,P(0),138,0xff5260);
            b.Ball(P(21,-27,12),P(53,49,24),0xf79275,7,4,FRotator::ZeroRotator,true);
            Star(b,P(48,-27,41),39,0xffaf38,5,.41);
        }
        break;
    case 5:  if(tall) Lookout(b); else LifeRing(b); break;
    case 6:  if(tall) Cluster(b,P(0),236,0x6747ca,0x80fcff); else Oyster(b); break;
    case 7:  if(tall) Pennant(b,P(0),239,Vermilion); else Cannon(b); break;
    case 8:  if(tall) Fir(b,P(0),338,0x0b6976,true); else Slalom(b); break;
    case 9:
        if(tall)
        {
            Fir(b,P(0),295,0x13716c,true);
            Star(b,Up(308),36,Honey,5,.12);
            for(int j=0;j<8;j++) b.Ball(Ray(j*2.395,j%2?76:56,j%2?98:174),P(11),j%3?Vermilion:Honey,6,4);
        }
        else Timepiece(b);
        break;
    case 10: if(tall) Fir(b,P(0),287,0x284388,true); else Cluster(b,P(0),143,0x525cef,0x5dfae4); break;
    case 11:
        if(tall)
        {
            Gem(b,P(0),Up(251),53,0x6263c2,0x53e1fb);
            b.Hoop(Up(159),Up(1),49,8,Honey,8,4);
            Star(b,Up(256),55,Linen,6);
        }
        else Cluster(b,P(0),146,0x5580d7,0xfcffff);
        break;
    case 12:
        if(tall) Cactus(b,P(0),269,0x2e9765);
        else
        {
            Wheel(b,Up(56),57,Bark,Honey,false);
            Urn(b,P(-13,65,0),.66,0xc7582c);
        }
        break;
    case 13: if(tall) Cactus(b,P(0),211,0x228977); else MineCart(b); break;
    case 14:
        Urn(b,P(0),tall?1.43:.93,tall?Lagoon:0x9b364a);
        Urn(b,P(18,-82,0),.72,tall?0xba3826:Honey);
        if(tall) for(int j=0;j<6;j++)
            Blade(b,Up(153),Ray(j*1.047,61,j%2?233:205),Up(1),22,17,0x1d675c,0x87c05d);
        break;
    case 15: if(tall) Cluster(b,P(0),192,0x4b163b,0xb05060); else FireRose(b); break;
    case 16:
        if(tall) Pinwheel(b);
        else for(int i=-1;i<=1;i++)
        {
            P p(0,i*48,0),v=p+Up(95-29*i*i);
            b.Link(p,v,3,Lagoon,6);
            Petals(b,v,Forward(1),i?24:36,i?Linen:0xfc6997,Honey,7);
        }
        break;
    case 17: if(tall) SignalMast(b); else Wheel(b,Up(53),56,Oak,Honey,false); break;
    case 18: if(tall) RaceFlag(b); else ElectricPost(b,false); break;
    case 19: if(tall) ElectricPost(b,true); else Cluster(b,P(0),110,0x482378,0xc58bef); break;
    case 20:
        if(tall) Moonbells(b);
        else
        {
            b.Link(P(0),P(-31,0,83),4,Lagoon,6);
            b.Link(P(-31,0,83),P(6,0,114),4,Lagoon,6);
            Bellflower(b,P(6,0,114),36,0x9843c6,0x8ffaff);
        }
        break;
    case 21: if(tall) LanternGate(b); else Urn(b,P(0),.84,0x7e365e); break;
    case 22:
        if(tall) Telescope(b);
        else
        {
            b.Tube(P(0),Up(52),45,33,Navy,8);
            b.Hoop(Up(80),P(1,.14,.48),53,7,Honey,12,5);
            b.Ball(Up(80),P(31),0x9162ff);
            b.Hoop(Up(80),P(.11,.33,1),34,6,0x78ffff,12,5);
        }
        break;
    case 23:
        if(tall) Bramble(b);
        else
        {
            b.Tube(P(0),Up(57),48,32,0x29143e,8);
            Gem(b,Up(47),Up(144),36,0x991245,0xff4b92);
            b.Hoop(Up(53),Up(1),39,7,0xe88359,10,4);
        }
        break;
    }
}

double ToSegment(P p,P a,P d)
{
    P v=d-a;
    v.Z=0;
    const double t=FMath::Clamp(((p-a)|v)/FMath::Max(1.,v.SizeSquared()),0.,1.);
    return (p-a-v*t).Size2D();
}

bool OpenGround(const garden::Course& c,const garden::Plot& plot,P p,double clearance)
{
    if((p-Vec(c.start)).Size2D()<clearance+151) return false;
    for(const garden::Item& item : c.items)
    {
        const P q=Vec(item.p), reach=Vec(item.travel);
        if(FMath::Abs(q.Z-p.Z)>343+FMath::Abs(reach.Z)) continue;
        const double gap=item.type==garden::Thing::Bell?191.:
                         item.type==garden::Thing::StartGate || item.type==garden::Thing::Ring?147.:
                         item.type==garden::Thing::Seed?47.:83.;
        if(ToSegment(p,q-reach,q+reach)<gap+clearance) return false;
    }
    for(const garden::Mission& job : c.jobs)
    {
        if(FMath::Abs(job.p.z-p.Z)<306 && (Vec(job.p)-p).Size2D()<clearance+114) return false;
    }
    const P center=Vec(plot.p);
    for(const garden::Plot& other : c.plots)
    {
        if(&other==&plot) continue;
        const double movement=Vec(other.travel).Size2D();
        P q=Vec(other.p);
        garden::V point(float(p.X),float(p.Y));
        if(other.distance(point,0)<clearance+75+movement && q.Z>p.Z-123) return false;
        // Allow room on both sides of the likely approach vector. The
        // test includes lifts at both extremes of their cycle.
        if(clearance<31 || other.distance(point,0)>689+movement) continue;
        if(ToSegment(p,center,q)<clearance+107+movement) return false;
    }
    return true;
}

P InsideEdge(const garden::Plot& plot,double along,int sign,double inset)
{
    const double x=plot.extent.x*along;
    const double r=FMath::Max(0.,plot.corner-inset);
    const double u=FMath::Max(0.,FMath::Abs(x)-plot.extent.x+plot.corner);
    const double y=plot.extent.y-plot.corner+FMath::Sqrt(FMath::Max(0.,r*r-u*u));
    return Vec(plot.p)+P(x,sign*FMath::Min(plot.extent.y-inset,y),0);
}

void PlaceCorners(Landscape& land,const garden::Course& c,const garden::Plot& plot,
                  const Batch& tall,const Batch& low,int number)
{
    const bool start=number==0;
    const double area=FMath::Min(plot.extent.x,plot.extent.y);
    const double scale=FMath::Clamp(area/551.,.61,1.);
    P placed[4];
    int count=0;
    const int allowance=start?4:area<450?2:3;
    for(int j=0;j<allowance;j++)
    {
        const int s=((j+number+land.index)%2)?-1:1;
        const bool high=start?j<2:j==0;
        const double size=scale*(high?1.:.91);
        const double r=(high?114:88)*size;
        double along=start?(j==0?.24:j==1?.56:j==2?.76:-.53):j==0?.53:j==1?-.51:-.62;
        for(int k=0;k<4;k++)
        {
            const double t=along+(along<0?1:-1)*.201*k;
            P p=InsideEdge(plot,t,s,r+29);
            if(FMath::Abs(p.Y-plot.p.y)<151+r ||
               plot.distance({float(p.X),float(p.Y)},0)>-r-11 || !OpenGround(c,plot,p,r)) continue;
            bool busy=false;
            for(int i=0;i<count;i++) if((p-placed[i]).Size2D()<r+128*scale) busy=true;
            if(busy) continue;
            if(land.index==3 && high) land.Tree(p,.77*size,0);
            else
            {
                const double yaw=180+(land.index==22 || land.index==5?68:32)*s+17*FMath::Sin(number*1.4+j);
                land.detail.Add(high?tall:low,p,Yaw(yaw),size);
                land.soft.Shade(p+Up(1.4),r*.89,r*.77,91,0x311f46);
            }
            placed[count++]=p;
            break;
        }
    }
}

void ArenaFrieze(Landscape& land,P a,P d,P inward)
{
    // A narrow mosaic follows only the outer edge. It never touches the
    // centre of the ring where the boss draws its ground warnings.
    Batch& b=land.detail;
    const Palette& ink=land.ink;
    const int wing=land.index/4;
    const int n=FMath::Max(1,FMath::RoundToInt((a-d).Size()/122.));
    const P tangent=(d-a)/double(n);
    const Color low=Blend(ink.turf,ink.leaf,.32),high=Blend(ink.turf,ink.edge,.45);
    for(int j=0;j<n;j++)
    {
        const P p=a+tangent*(j+.5);
        if(wing==0 || wing==5)
        {
            // Paired leaves in the orchard. On the final two courses the
            // stem grows long, dark thorns in place of the round leaves.
            const P base=p-inward*7,tip=p+inward*(wing==5?73:47);
            for(int s : {-1,1})
            {
                P fork=p+tangent*(s*.24)+inward*23;
                b.Face(base,fork,tip,s<0?high:low,Up(1));
                b.Face(base-tangent*(s*.49),base-tangent*(s*.085),fork-tangent*(s*.55),low,Up(1));
            }
        }
        else if(wing==1 || wing==4)
        {
            // Nested waves along the harbour and feather inlays in the sky.
            for(int k=0;k<2;k++)
            {
                P q=p+inward*(k*29.);
                for(int s : {-1,1})
                {
                    P f=q+tangent*(s*(wing==4?.35:.5));
                    b.Quad(q+inward*26,f,f+inward*12,q+inward*38,low,high,Up(1));
                }
            }
        }
        else
        {
            const double height=wing==2?52.:73.;
            P l=p-tangent*.41,r=p+tangent*.41;
            b.Face(l,r,p+inward*height,low,Up(1));
            b.Face(l,r,p-inward*24,high,Up(1));
        }
    }
}

// Garden-level contour, sampled analytically so the trim stays on rounded
// corners. This ring is a narrow dyed-in edge, never a raised arena wall.
void Embroidery(Landscape& land,const garden::Plot& plot,bool arena)
{
    const Palette& ink=land.ink;
    Batch& b=land.detail;
    const P center=Vec(plot.p);
    const double x=plot.extent.x,y=plot.extent.y,r=plot.corner;
    constexpr int n=10;
    auto at=[&](int k,double inset,double z)
    {
        int corner=(k/n)%4,segment=k%n;
        const double a=corner*UE_DOUBLE_HALF_PI;
        P direction=Ray(a+UE_DOUBLE_PI*.25);
        P offset(direction.X>0?x-r:r-x,direction.Y>0?y-r:r-y,0);
        return center+offset+Ray(a+UE_DOUBLE_HALF_PI*segment/(n-1),r-inset,z);
    };
    for(int k=0;k<4*n;k++)
    {
        const P a=at(k,0,0),d=at(k+1,0,0);
        const double span=(a-d).Size2D();
        if(span<3) continue;
        if(arena)
        {
            Color dye=Blend(ink.turf,ink.edge,k%3?.58:.32);
            b.Quad(at(k,52,.83),at(k+1,52,.83),at(k+1,78,.83),at(k,78,.83),dye,dye,Up(1));
            b.Quad(at(k,85,.86),at(k+1,85,.86),at(k+1,92,.86),at(k,92,.86),ink.edge,ink.edge,Up(1));
            P inward=(at(k,91,0)+at(k+1,91,0)-a-d).GetSafeNormal();
            ArenaFrieze(land,at(k,134,.93),at(k+1,134,.93),inward);
        }
        P foam=(a+d)*.47+center*.06;
        foam.Z=garden::WaterZ+4;
        land.glints.Ball(foam,P(FMath::Min(span*.58,88.),23,3),ink.surf,6,3,(d-a).Rotation());
        // Icicles, lava seams and trailing vines hang under the existing lip.
        if(k%3==0 || plot.extent.z<190) continue;
        P rim=(a+d)*.49+center*.02;
        double length=28+34*FMath::Sin(k*3.1)*FMath::Sin(k*3.1);
        if(land.index>=8 && land.index<=11)
            b.Tube(rim-Up(36),rim-Up(69+length),15,0,0xbaefff,5,false);
        if(land.index>=14 && land.index<=15)
            b.Tube(rim-Up(59),rim-Up(87+1.8*length),17,5,k%2?0xff5729:0xff9533,5,false);
        if(land.index==20 || land.index==23)
        {
            P end=rim-Up(102+length*1.6);
            b.Link(rim-Up(38),end,6,ink.leaf,5);
            for(int s : {-1,1}) Blade(b,end+Up(51),end+(d-a).GetSafeNormal()*s*27,
                                     rim-center,17,9,ink.leaf,ink.tip);
        }
    }
}

// Two painted screens stand against the end partitions on the maze lawn.
// All the pigment is in the first few centimetres of depth. The footpath,
// wall-jump corridor and the roofs above the screens stay unobstructed.
void SilkScreen(Batch& b,bool east)
{
    const P face=Forward(1);
    constexpr Color indigo=0x211844, cherry=0xff72a9, bronze=0xe88644;
    b.Quad(P(0,-1200,0),P(0,1200,0),P(0,1200,840),P(0,-1200,840),
           east?0x2eddbb:0xff746d,east?0x302064:0x38216d,face);
    P moon(1,east?382:-369,517);
    b.Disc(moon,face,212,east?0xcefff0:0xffd274,32);
    b.Disc(moon+face,face,187,east?0xf2ffea:0xffedbc,32);
    for(int j=0;j<18;j++)
    {
        P p(3,1047*FMath::Sin(j*2.73),622+97*FMath::Cos(j*4.68));
        if((p-moon).Size()>261) Spark(b,p,Across(j%2?12:8),Up(j%2?24:16),Butter);
    }
    for(int k=0;k<6;k++)
    {
        double y=901*FMath::Cos(k*1.21);
        b.Ball(P(3,y,439+k*46),P(.26,133+59*(k%3),12),k%2?0xffccac:0xdba6c6,10,4);
    }
    // A three-colour woodcut of the mountain range above the lagoon.
    for(int row=0;row<3;row++) for(int i=0;i<16;i++)
    {
        auto edge=[&](int k)
        {
            const double z=276-78*row+78*FMath::Cos(k*1.08+row)+53*FMath::Sin(k*2.64+row);
            return P(4+row,k*150-1200,z);
        };
        P a=edge(i),d=edge(i+1);
        Color top=row==0?0x775595:row==1?0x434685:indigo;
        b.Quad(P(a.X,a.Y,0),P(d.X,d.Y,0),d,a,indigo,top,face);
    }
    const double y=east?-378.:418.;
    for(int j=0;j<3;j++)
    {
        const double r=196-37*j,z=247+96*j;
        b.Box(P(7,y,z-51),P(.82,r*.61,57),indigo);
        for(int side : {-1,1})
        {
            b.Face(P(9,y+side*r,z+11),P(9,y,z-18),P(9,y,z+43),indigo,face);
            b.Face(P(9,y+side*r,z+11),P(9,y+side*r*.82,z-7),P(9,y+side*r*1.12,z+38),indigo,face);
            b.Box(P(9,y+side*r*.31,z-61),P(.7,12,17),0xffb64a);
        }
    }
    b.Face(P(9,y-52,453),P(9,y+52,453),P(9,y,564),indigo,face);
    // A blossoming branch comes in from one side of the print.
    const int side=east?-1:1;
    auto branch=[&](P a,P d,double r)
    {
        P v=(face^(d-a)).GetSafeNormal()*r;
        b.Quad(a-v,a+v,d+v*.55,d-v*.55,indigo,indigo,face);
    };
    P root(12,side*1187,353),fork(12,side*918,610),tip(12,side*529,753);
    branch(root,fork,49);
    branch(fork,tip,31);
    for(int i=0;i<6;i++)
    {
        P start=fork+(tip-fork)*(i*.153);
        P end=start+P(0,-side*99,i%2?68:-85);
        branch(start,end,13);
        for(int j=0;j<6;j++)
        {
            P blossom=end+Dial(j*2.4,16+24*(j%3))+Forward(1.4+j*.16);
            b.Disc(blossom,face,20+5*(j%3),j%2?cherry:0xffc4cb,7);
        }
    }
    // A vermilion frame with an inlaid gold rule.
    for(int s : {-1,1})
    {
        b.Box(P(8,1193*s,423),P(9,29,423),0x9f244b);
        b.Box(P(8,0,420+s*398),P(9,1200,22),0x9f244b);
        b.Box(P(18,1161*s,420),P(2,6,410),bronze);
        b.Box(P(18,0,420+s*371),P(2,1164,6),bronze);
        for(int t : {-1,1}) Star(b,P(17,1108*s,420+t*319),39,Honey,4);
    }
}

void MazeScreens(Landscape& land,const garden::Course& c,const garden::Plot& lawn)
{
    const P center=Vec(lawn.p);
    for(const auto& wall : c.plots)
    {
        if(wall.kind!=Ground::Stone || wall.extent.y<1100 || wall.p.z-lawn.p.z<815) continue;
        const bool east=wall.p.x>center.X;
        const double scale=FMath::Min((wall.extent.y-wall.corner)/1224.,(wall.p.z-lawn.p.z-58.)/847.);
        const int side=east?1:-1;
        const P foot(wall.p.x+side*(wall.extent.x+1.),wall.p.y,lawn.p.z);
        if(lawn.distance({float(foot.X),float(foot.Y)},0)>0) continue;
        Batch picture;
        SilkScreen(picture,east);
        land.detail.Add(picture,foot,Yaw(east?0.:180.),scale);
    }
}

void Walk(Landscape& land,const garden::Plot& plot,const BorderPaint& paint,bool start)
{
    const P center=Vec(plot.p);
    const double x=plot.extent.x,y=plot.extent.y;
    const int id=land.index;
    Batch& b=land.detail;
    const bool deck=id==5 || id==17;
    const bool stone=id==7 || id==11 || id==14 || id>=18;
    const double width=FMath::Min(y*.226,97.);
    const double begin=start?-.59:-.876;
    const int count=FMath::RoundToInt(x/(deck?34.:46.))+4;
    auto at=[&](int k,double side)
    {
        const double f=begin+(.913-begin)*k/count;
        const double bend=deck || id==13?0:26*FMath::Sin(f*3.6+center.X*.001);
        double w=width*(deck?1.38:1+.12*FMath::Cos(f*6));
        return center+P(f*x,bend+side*w,.76);
    };
    for(int k=0;k<count;k++)
    {
        Color col=deck?Blend(paint.track,Honey,k%2?.32:.16):paint.track;
        if(stone) col=Blend(col,land.ink.turf,.33);
        P a=at(k,-1),d=at(k,1),e=at(k+1,1),f=at(k+1,-1);
        P seam=Forward(deck?1.9:0);
        b.Quad(a+seam,d+seam,e-seam,f-seam,col,col,Up(1),uint8(Paper::Dirt));
        for(int s : {-1,1})
        {
            P p=(at(k,s)+at(k+1,s))*.5;
            if(deck) b.Disc(p-Across(s*19)+Up(.41),Up(1),4.1,Bark,6);
            else
            {
                double w=12+7*FMath::Sin(k*3.778);
                b.Ball(p,P(38,w,1),col,7,3,Yaw(9*FMath::Sin(k*4.6)));
                if(k%2) b.Ball(p+Across((22+w)*s),P(11,6,1),Blend(col,land.ink.rock,.21),6,3);
            }
        }
        if(id==13)
        {
            // A narrow-gauge railway heads onto the mine bridge.
            P p=(a+d+e+f)*.25;
            b.Box(p,P(9,89,.48),k%2?Oak:Bark);
            for(int s : {-1,1})
            {
                P rail=p+P(0,s*59,1.05);
                b.Box(rail,P((e.X-a.X)*.5,6,.61),Navy);
                b.Disc(rail+Up(.81),Up(1),3.6,Honey,6);
            }
        }
        else if(id==22 && k%2==0)
        {
            P p=(a+d+e+f)*.25+Across(34*FMath::Sin(k*1.7));
            Spark(b,p+Up(.5),Forward(24),Across(24),0xb3d8ff);
        }
        else if(!deck && k%2==0)
        {
            P p=(a+d+e+f)*.25+Across(37*FMath::Sin(k*8.17));
            b.Ball(p+Up(.49),P(33,25,1.8),Blend(col,land.ink.edge,.43),stone?6:8,4,
                   Yaw(k*52),true);
        }
    }
}

void Starfish(Batch& b,P p,double size,Color color,double angle)
{
    for(int i=0;i<5;i++)
    {
        double a=angle+i*UE_DOUBLE_TWO_PI/5;
        b.Face(p+Ray(a-.62,size*.39),p+Ray(a,size),p+Up(4),color,Up(1));
        b.Face(p+Ray(a+.62,size*.39),p+Ray(a,size),p+Up(4),Blend(color,Linen,.29),Up(1));
    }
}

void Wildflowers(Landscape& land,const garden::Course& c,const garden::Plot& plot,const BorderPaint& paint,
                 bool lane,FRandomStream& dice)
{
    Batch& b=land.detail;
    const int id=land.index;
    const double x=plot.extent.x,y=plot.extent.y;
    const P center=Vec(plot.p);
    const int samples=FMath::Clamp(int(x*y/2950.),43,137);
    int flowers=0;
    for(int i=0;i<samples;i++)
    {
        P p=center+P(dice.FRandRange(-x,x),dice.FRandRange(-y,y),0);
        if(FMath::Abs(p.Y-center.Y)<(lane?163:76) || plot.distance({float(p.X),float(p.Y)},0)>-38) continue;
        if(!OpenGround(c,plot,p,17)) continue;
        const double s=dice.FRandRange(.71,1.24),a=dice.FRandRange(0,6.284);
        const Color leaf=land.ink.leaf,tip=land.ink.edge;
        if(i%5==0)
        {
            Color stone=Blend(land.ink.rock,Linen,.43);
            if(id==4 || id==5) Starfish(b,p+Up(1),23*s,i%2?0xf86d58:0xf5977c,a);
            else if(id>=8 && id<=11)
            {
                b.Ball(p,P(25,21,11)*s,Snow,7,4);
                b.Ball(p+Ray(a,21),P(16,12,9)*s,0xf2ffff,7,4);
            }
            else if(id==22)
                Spark(b,p+Up(1),Forward(18*s),Across(18*s),paint.accent);
            else b.Ball(p,P(18,13,9)*s,stone,6,4,Yaw(i*26),true);
        }
        else if(i%7==0 && flowers<6)
        {
            ++flowers;
            if(id==6 || id==11 || id==19 || id==22)
                Gem(b,p,p+P(7,6,s*48),13*s,land.ink.leaf,paint.accent);
            else if(id==13 || id==14 || id==15)
                for(int k=0;k<5;k++)
                    Blade(b,p, p+Ray(a+k*1.257,23*s,(k%2?44:29)*s),Up(1),11,3,leaf,paint.petal);
            else if(id==20)
            {
                b.Link(p,p+Up(58*s),2,Lagoon,5);
                Bellflower(b,p+Up(58*s),16*s,paint.petal,paint.accent);
            }
            else land.Blossom(p,s,i%3?paint.petal:paint.accent);
        }
        else if(id>=8 && id<=11)
        {
            if(i%3==0)
            {
                b.Face(p+P(-16,-2,1),p+P(0,6,1),p+P(21,-5,1),Snow,Up(1));
                b.Face(p+P(-4,-13,1),p+P(-8,11,1),p+P(4,3,1),Snow,Up(1));
            }
            else b.Ball(p,P(9,7,5)*s,Blend(land.ink.turf,Snow,.7),5,3);
        }
        else
        {
            for(int j=0;j<4;j++)
            {
                const double angle=a+j*1.763;
                P toe=p+Ray(angle,6*s),v=Ray(angle+UE_DOUBLE_HALF_PI,5.4*s);
                P blade=toe+Ray(angle,12*s,(j%2?16:25)*s);
                Color shade=j%2?leaf:Blend(leaf,tip,.46);
                b.Face(toe+v,toe-v,blade,shade,Up(1),true);
            }
        }
    }
}
} // namespace
} // namespace orchard::biome

namespace orchard
{
void BiomeDress(Landscape& land,const garden::Course& c)
{
    using namespace biome;
    if(land.index<3 || land.index>23) return;
    const BorderPaint& paint=trim[land.index-3];
    const garden::Plot* last=nullptr;
    for(const auto& plot : c.plots) if(plot.kind==Ground::Meadow) last=&plot;
    bool fight=false;
    for(const auto& job : c.jobs) if(job.kind==garden::Job::Boss) fight=true;
    // Only two source meshes per theme. Transform copies for each eligible
    // corner, keeping every local decoration in the existing static batch.
    Batch tall,low;
    Ornament(tall,land.index,true);
    Ornament(low,land.index,false);
    FRandomStream dice(3721+land.index*809);
    int number=0;
    for(const auto& plot : c.plots)
    {
        if(plot.kind!=Ground::Meadow) continue;
        const bool finish=&plot==last;
        const bool arena=finish && fight;
        Embroidery(land,plot,arena);
        // The boss's entire playable floor stays free of silhouette clutter.
        if(arena) continue;
        const bool maze=land.index==21 && plot.extent.x>1800;
        if(maze) MazeScreens(land,c,plot);
        const bool lane=number==0 || (!finish && !maze && FMath::Abs(plot.p.y)<225 && plot.extent.x>405);
        if(lane) Walk(land,plot,paint,number==0);
        if(!finish) PlaceCorners(land,c,plot,tall,low,number);
        Wildflowers(land,c,plot,paint,lane,dice);
        ++number;
    }
}
}
