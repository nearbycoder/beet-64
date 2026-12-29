#include "BiomeArtModels.h"

namespace orchard::biome
{
namespace
{
struct Outlook
{
    // A negative/positive bank frames the route on that side, zero is a
    // composition beyond the bell. Offset is measured from the bell in Y.
    int bank;
    double fraction, offset, height, scale, radius;
};

constexpr Outlook views[]={
    {-1,.72,    0, 248,.99, 874}, // cider wheel above the intake
    {-1,.72,    0,  94,.98,1170}, // coral reef
    { 1,.71,    0, 113,.98, 810}, // lighthouse at the harbour mouth
    { 1,.79,    0,1076,.97,1200}, // pearl cave
    {-1,.85,    0, 640,1.1,1060}, // fort
    { 1,.72,    0, 499,1.1, 971}, // snow greeter
    {-1,.67,    0, 514,1.0,1000}, // hillside chalet
    { 1,.69,    0, 983,.98,1110}, // aurora compass
    {-1,.83,    0,1321,1.1,1148}, // ice palace
    { 1,.81,    0, 478,1.1,1176}, // caravan
    { 1,.74,    0, 818,1.0,1202}, // trestle
    {-1,.73,    0, 683,1.1,1017}, // chimney bank
    { 1,.86,    0, 743,1.2,1290}, // caldera
    {-1,.79,    0, 893,1.1, 865}, // windflower
    {-1,.75,    0,1018,1.3,1135}, // flagship
    {-1,.78,    0, 643,1.0, 991}, // power station
    {-1,.86,    0,1327,1.1, 941}, // storm tower
    {-1,.84,    0, 805,1.0,1098}, // bell tree
    { 1,.67,    0, 449,1.1, 995}, // lantern pagoda
    { 1,.79,    0,1112,1.1,1001}, // mechanical heavens
    { 0,  1, -117,-166,1.3,1305}  // throne
};

// Find the bank of a particular stretch, including the swept bounds of moving
// pads. This lets a quiet cove sit closer than a branch with a long side trip.
double Shore(const garden::Course& c,double x,double reach,int side)
{
    double edge=850;
    for(const garden::Plot& plot : c.plots)
    {
        double dx=FMath::Abs(plot.p.x-x)-plot.extent.x-FMath::Abs(plot.travel.x);
        if(dx>reach+213) continue;
        const double extent=plot.p.y*side+plot.extent.y+FMath::Abs(plot.travel.y);
        edge=FMath::Max(edge,extent);
    }
    return edge;
}

void CloudBank(Batch& b,P p,double r,Color color)
{
    b.Ball(p,P(1,.78,.25)*r,color,11,5);
    for(int k=0;k<7;k++)
    {
        P d=Ray(k*UE_DOUBLE_TWO_PI/7,r*.67);
        b.Ball(p+d+Up((k%2?.16:.062)*r),P(.41,.45,k%2?.35:.29)*r,
               Blend(color,Snow,.17*(k%3)),8,5);
    }
}

void Island(Landscape& land,P summit,double r)
{
    Batch& b=land.far;
    const int id=land.index;
    const Palette& ink=land.ink;
    const P bottom(summit.X,summit.Y,garden::WaterZ-62);
    const Color dark=Blend(ink.loam,ink.leaf,.31);
    const bool aerial=(id>=16 && id<=19) || id==22;
    if(aerial)
    {
        b.Tube(summit-Up(r*1.03),summit-Up(109),r*.12,r*.97,dark,9);
        CloudBank(b,summit-Up(.62*r),r*.91,ink.cloud);
    }
    else
    {
        P joint=bottom+(summit-bottom)*.65;
        b.Tube(bottom,joint,r*1.29,r*1.03,dark,10,false);
        b.Tube(joint,summit-Up(82),r*1.03,r*.978,Blend(dark,ink.rock,.56),10,false);
        if(id>=12 && id<=15)
        {
            b.Tube(joint-Up(43),joint+Up(43),r*1.079,r*1.065,ink.rock,10);
            b.Tube(joint-Up(145),joint-Up(94),r*1.18,r*1.123,ink.loam,10);
        }
    }
    b.Tube(summit-Up(113),summit-Up(54),r*.98,r*1.035,ink.leaf,10);
    b.Tube(summit-Up(54),summit,r*1.035,r,ink.turf,10);
}

void FarTree(Batch& b,P foot,double size,Color shadow,Color light)
{
    b.Tube(foot,foot+Up(size*.72),size*.094,size*.065,Bark,6);
    for(int k=0;k<3;k++)
    {
        P p=foot+Ray(k*2.13,size*.18,size*.62);
        b.Ball(p,P(.293,.29,.31)*size,shadow,7,4,FRotator::ZeroRotator,true);
    }
    b.Ball(foot+Up(size*.89),P(.39,.391,.31)*size,light,8,5,FRotator::ZeroRotator,true);
}

void Boat(Batch& b,P p,double size,Color sail)
{
    Batch craft;
    craft.Ball(P(0),P(113,349,97),Bark,10,5,FRotator::ZeroRotator,true);
    craft.Box(Up(48),P(99,304,18),Honey);
    craft.Tube(Up(47),Up(596),16,8,Oak,7);
    craft.Face(P(0,-19,561),P(39,-290,157),P(0,-19,116),sail,Forward(1),true);
    craft.Face(P(1,17,484),P(22,242,118),P(2,17,125),Linen,Forward(1),true);
    Pennant(craft,Up(523),169,Vermilion);
    b.Add(craft,p,Yaw(p.Y>0?222:149),size);
}

void Balloon(Batch& b,P p,double size,Color sail)
{
    Batch ship;
    // Gooseneck mouth, alternating narrow and broad fabric panels.
    for(int i=0;i<12;i++)
    {
        const double a=i*UE_DOUBLE_PI/6,d=(i+1)*UE_DOUBLE_PI/6;
        constexpr double widths[]={48,151,191,167,88,3}, heights[]={139,254,366,469,538,562};
        for(int j=0;j<5;j++)
        {
            const Color col=i%2?Linen:sail;
            ship.Quad(Ray(a,widths[j],heights[j]),Ray(d,widths[j],heights[j]),
                      Ray(d,widths[j+1],heights[j+1]),Ray(a,widths[j+1],heights[j+1]),
                      Blend(col,Navy,j==0?.22:.05),col,Ray(a));
        }
        if(i%3==0) ship.Link(Ray(a,46,143),Ray(a,48,48),4,Bark,5);
    }
    ship.Tube(P(0),Up(54),52,59,Oak,8);
    ship.Link(Up(45),Up(58),68,Honey,8);
    ship.Ball(Up(564),P(19),Honey,7,4);
    b.Add(ship,p,FRotator(0,0,7),size);
}

void Ridge(Landscape& land,P top,double radius,int key)
{
    const int id=land.index;
    Batch& b=land.far;
    const Palette& ink=land.ink;
    const P foot(top.X,top.Y,garden::WaterZ-27);
    if(id>=8 && id<=11 && key%2==0)
    {
        const P cap=top+Up(radius*.86),mid=foot+(cap-foot)*.57;
        b.Tube(foot,mid,1.39*radius,.83*radius,ink.loam,8,false);
        b.Tube(mid,cap,.91*radius,0,ink.turf,8);
        for(int j=0;j<8;j++)
        {
            P v=Ray(j*UE_DOUBLE_PI/4);
            b.Tube(mid+v*radius*.73,mid+v*radius*.998-Up(radius*(j%2?.29:.51)),.163*radius,0,ink.turf,6);
        }
        return;
    }
    if(id==4 || id==5 || id==7)
    {
        // Broad low sandbars leave open water around the main course.
        top=foot+Up(radius*(key%3==0?.69:.34));
        b.Ball(foot,P(1.31,1.17,(top.Z-foot.Z)/radius)*radius,0xd48848,9,5,FRotator::ZeroRotator,true);
        b.Ball(top-Up(radius*.23),P(1.064,1.03,.28)*radius,0xffdf83,10,5,FRotator::ZeroRotator,true);
        if(key%2 || (id==4 && key%3==0)) Palm(b,top,radius*1.47);
        if(id==4 && key%3!=1)
            Coral(b,top+Forward(radius*.57)-Up(radius*.093),radius*.61,key%2?Vermilion:0xfe76af);
        if(id==4 && key%3==1 && !(key%2)) Boat(b,foot+Across(radius*1.52)+Up(77),1.08,Lagoon);
        if(id==5 && !(key%2)) Boat(b,foot+Across(radius*1.54)+Up(77),1.46,key%3?Lagoon:Vermilion);
        if(id==7 && !(key%2))
        {
            b.Tube(top,top+Up(radius*.94),radius*.49,radius*.46,ink.rock,9);
            b.Link(top+Up(radius*.92),top+Up(radius*1.06),radius*.59,Navy,9);
            Pennant(b,top+Up(radius),radius*.96,Vermilion);
        }
        return;
    }
    if(id==6)
    {
        Cluster(b,foot,top.Z-foot.Z+radius*.71,key%2?0x4c3894:0x7d45bf,key%3?0x5febff:0xff95fd);
        return;
    }
    if(id>=16 && id<=19 && key%2==1)
    {
        CloudBank(b,top,radius,ink.cloud);
        if(id==16 || id==17) Balloon(b,top+Up(radius*.54),1.36,key%3?Vermilion:Lagoon);
        if(id==18 || id==19)
        {
            P p=top-Up(radius*.11);
            for(int j=0;j<5;j++)
            {
                P a=p+P(0,j%2?-.103:.106,-j*.253)*radius;
                P d=p+P(0,j%2?.106:-.103,-(j+1)*.253)*radius;
                b.Tube(a,d,29,19,Butter,5);
            }
        }
        return;
    }
    Island(land,top,radius);
    if(id==3)
    {
        FarTree(b,top,radius*1.18,0x4b7b3f,key%2?0xb2d447:0xde5532);
        FarTree(b,top+Across(radius*.56),radius*.875,ink.leaf,0x85bf30);
    }
    else if(id<=11)
    {
        if(id<=9) for(int i=-1;i<=1;i++) Fir(b,top+Across(radius*.46*i),radius*(i==0?1.24:.81),ink.leaf,true);
        else Cluster(b,top,radius*1.37,ink.rock,ink.edge);
    }
    else if(id<=15)
    {
        if(id==12)
        {
            if(key%3==0) Cactus(b,top,radius*.97,0x36a565);
            else
            {
                // Wind-worn capstones break up the cactus line.
                const double h=radius*(key%2?.73:1.21);
                b.Tube(top,top+Up(h),radius*.47,radius*.24,ink.loam,7);
                b.Tube(top+Up(h),top+Up(h+radius*.19),radius*.53,radius*.51,ink.rock,7);
                b.Tube(top+Up(h+radius*.19),top+Up(h+radius*.29),radius*.51,radius*.43,ink.edge,7);
            }
        }
        if(id==13)
        {
            for(int s : {-1,1}) b.Link(top+Across(s*.25*radius),top+Across(s*.25*radius)+Up(radius*.84),31,Bark);
            b.Link(top+Up(radius*.66),top+Up(radius*1.14),radius*.39,Oak,9);
            b.Tube(top+Up(radius*1.14),top+Up(radius*1.47),radius*.48,0,0xa33835,10);
        }
        if(id==14 || id==15) for(int j=0;j<3;j++)
        {
            P v=Ray(j*2.19,radius*.36),p=top+v;
            b.Tube(p,p+Up(radius*(1.-.25*j)),radius*.267,radius*.18,ink.loam,6);
            b.Tube(p+Up(radius*(1.-.25*j)),p+Up(radius*(1.07-.25*j)),radius*.18,radius*.185,0xff6324,6);
        }
    }
    else if(id==16) FarTree(b,top,radius*.91,0x20948b,0xff83c3);
    else if(id==17) Pennant(b,top,radius*.98,key%3?Vermilion:Honey);
    else if(id==18 || id==19) Cluster(b,top,radius,ink.leaf,ink.rock);
    else if(id==20)
    {
        FarTree(b,top,radius*1.56,0x2a367e,0x13958b);
        Bellflower(b,top+P(.28,.32,.83)*radius,radius*.164,0xcc6df1,0xabf6ef);
    }
    else if(id==21)
    {
        for(int s : {-1,1}) b.Link(top+Across(s*.38*radius),top+P(0,s*.33,1.18)*radius,radius*.071,0xe1433f,7);
        b.Box(top+Up(1.131*radius),P(.111,.67,.099)*radius,Navy);
        b.Box(top+Up(.916*radius),P(.076,.57,.043)*radius,0xe1433f);
        PaperLamp(b,top+Up(.671*radius),radius*.189,0xff7746);
    }
    else if(id==22)
    {
        b.Tube(top,top+Up(radius*.71),radius*.298,radius*.198,0x5e44ae,8);
        b.Hoop(top+Up(radius),Forward(1),radius*.418,radius*.046,Honey,14,5);
        Star(b,top+Up(radius),radius*.31,Butter,4,key);
    }
    else if(id==23)
    {
        // Twisted roots with hooked end thorns echo the two arms of the
        // throne. The inner bud is attached to the stump, never floating
        // above the foreground like an unclaimed pickup.
        for(int s : {-1,1})
        {
            P a=top+Across(radius*.32*s);
            P bend=top+P(.06,s*.63,.92)*radius,claw=top+P(.06,s*.49,1.54)*radius;
            b.Tube(a,bend,radius*.31,radius*.18,0x3a143b,7);
            b.Tube(bend,claw,radius*.185,radius*.083,0x3a143b,7);
            b.Tube(claw,claw+P(.17,-s*.29,.21)*radius,radius*.091,0,0xc72a5b,7);
            for(int j=0;j<3;j++)
            {
                P root=bend-Up((.16+.233*j)*radius);
                b.Tube(root,root+P(.1,s*.44,.38)*radius,.126*radius,0,0x651346,6);
            }
        }
        Gem(b,top,top+Up(1.21*radius),radius*.26,0x621340,0xff4879);
    }
}

void PolarCurtain(Landscape& land)
{
    // Strips on the camera-relative dome, behind the moon and lower clouds.
    // Bright pleats at the lower edge fade into the colour of the zenith.
    for(int k=0;k<2;k++) for(int j=0;j<88;j++)
    {
        auto v=[&](int i,double height)
        {
            double a=i*UE_DOUBLE_TWO_PI/88, wave=FMath::Sin(a*5+k*2.1);
            double level=3600+1600*k+1040*wave+586*FMath::Cos(a*11)+height*(3380+974*wave);
            return Ray(a,17400-2950*k,level);
        };
        const P a=v(j,0),d=v(j+1,0),e=v(j+1,.14),f=v(j,.14);
        Color jade=Blend(k?0x7f71ff:0x52ffd3,k?0xe098fa:0x52a7ef,
                         .29+.19*FMath::Sin(j*.61)+.069*(j%3));
        land.sky.Quad(a,d,e,f,Blend(jade,land.ink.sky,.39),jade,-a);
        land.sky.Quad(f,e,v(j+1,1),v(j,1),jade,land.ink.sky,-a);
    }
}

void Gondolas(Batch& b,P a,P d)
{
    auto cable=[&](double t) {return a+(d-a)*t-Up(263*FMath::Sin(t*UE_DOUBLE_PI));};
    for(int j=0;j<16;j++) b.Link(cable(j/16.),cable((j+1)/16.),9,Navy,5);
    for(int j=1;j<=3;j++)
    {
        P p=cable(j*.25);
        b.Link(p,p-Up(146),12,Navy,6);
        b.Box(p-Up(209),P(113,101,90),Navy);
        b.Box(p-Up(289),P(141,128,69),j%2?Vermilion:Honey);
        b.Box(p-Up(132),P(143,136,31),Snow);
        for(int s : {-1,1}) b.Box(p+P(55*s,0,-197),P(37,107,36),0x91dbf5);
    }
    for(P p : {a,d})
    {
        b.Tube(P(p.X,p.Y,garden::WaterZ-45),p,109,65,0x527397,7);
        b.Box(p,P(111,93,65),Vermilion);
        b.Box(p+Up(69),P(133,105,21),Snow);
    }
}

void Constellations(Landscape& land)
{
    // Five simple constellations, drawn as connected star chains.
    for(int j=0;j<5;j++) for(int i=0;i<6;i++)
    {
        auto p=[&](int k)
        {
            return Ray(j*1.26+k*.107-.432,13250,3670+991*FMath::Sin(k*2.17+j)+140*k);
        };
        P a=p(i),d=p(i+1);
        if(i<5) land.sky.Tube(a,d,8,8,0x9393f8,4,false);
        Spark(land.sky,a,Ray(j*1.26+i*.107+1.14,75),Up(i%2?124:83),i%3?Linen:0xbdecff);
    }
}

void Atmosphere(Landscape& land,const garden::Course& c,double end)
{
    Batch& b=land.far;
    const int id=land.index;
    const Palette& ink=land.ink;
    if(id==8)
    {
        const double x=end*.43, y=Shore(c,x,3030,-1)+711;
        Gondolas(b,P(x-2680,-y,1170),P(x+2680,-y,2460));
    }
    if(id==10) PolarCurtain(land);
    if(id==22) Constellations(land);
    for(int s : {-1,1})
    {
        if(id==4 || id==5 || id==7)
        {
            for(int k=0;k<7;k++)
            {
                P p=Ray(s*.397+k*.048,6650+387*(k%3),1209+329*FMath::Sin(k*1.35));
                for(int w : {-1,1})
                {
                    P joint=p+P(0,53*w,32),tip=p+P(0,137*w,k%2?72:21);
                    land.sky.Face(p-Up(17),joint,p+Across(w*62),Linen,Forward(1),true);
                    land.sky.Face(joint,tip,p+Across(w*62),Linen,Forward(1),true);
                }
            }
        }
        if(id==16 || id==17)
        {
            const double x=end*(s>0?.49:.41), bank=Shore(c,x,580,s);
            Balloon(b,P(x,s*(bank+1241),1236),1.47,s<0?0xed488c:0x459bde);
            if(id==17) Landmark(land,P(x+1224,s*(Shore(c,x+1224,990,s)+1790),1445),.57,s<0?102:252);
        }
        if(id==21)
        {
            // A catenary of lamps sits safely beyond the branching paths.
            const double x=end*.47,y=(Shore(c,x,end*.34,s)+971)*s;
            auto line=[&](double f)
            {
                return P(x+f*end*.32,y,1840-685*FMath::Cos(f*UE_DOUBLE_HALF_PI));
            };
            for(int i=-7;i<=7;i++)
            {
                const P p=line(i/7.);
                if(i<7) b.Link(p,line((i+1)/7.),8,Navy,5);
                if(i==-7 || i==7) b.Link(P(p.X,p.Y,garden::WaterZ-57),p+Up(51),25,Bark,7);
                else PaperLamp(b,p-Up(91),82,i%2?Vermilion:Honey);
            }
        }
        if(id==15 || id>=20 || id==6 || id==10)
        {
            for(int j=0;j<32;j++)
            {
                double x=end*(.16+.83*j/32.);
                P at(x, s*(Shore(c,x,190,s)+626+413*FMath::Sin(2.5*j)),493+861*(1+FMath::Cos(j*9.1)));
                double r=9+2*(j%7);
                Spark(land.glints,at,Across(r),Up(r*1.54),j%2?ink.surf:Butter);
            }
        }
    }
}
} // namespace
} // namespace orchard::biome

namespace orchard
{
void BiomeVista(Landscape& land,const garden::Course& c)
{
    using namespace biome;
    land.mill=P(0);
    const auto* bell=c.find(garden::Thing::Bell);
    if(!bell || land.index<3 || land.index>23) return;
    P goal=Vec(bell->p);
    const Outlook& view=views[land.index-3];
    double end=goal.X;
    for(const garden::Plot& plot : c.plots)
        end=FMath::Max(end,double(plot.p.x+plot.extent.x+FMath::Abs(plot.travel.x)));
    const double extent=view.radius*view.scale;
    const double x=view.bank?view.fraction*end:end+extent*1.29+448;
    const double y=view.bank?view.bank*(Shore(c,x,extent*1.15,view.bank)+extent*1.21+499):goal.Y+view.offset;
    P hero(x,y,view.bank?view.height:goal.Z+view.height);
    if(land.index!=17) Island(land,hero,extent);
    double yaw=view.bank>0?221:view.bank<0?134:y>0?190:169;
    Landmark(land,hero,view.scale,yaw);

    // A broken second ridge. Leave negative space around the landmark so
    // its silhouette stays legible even as the camera swings to a side route.
    FRandomStream dice(893+land.index*271);
    for(int s : {-1,1}) for(int k=-2;k<=7;k++)
    {
        double along=(k+(s>0?.17:.65))*end/6.4;
        double r=dice.FRandRange(390,867);
        double across=Shore(c,along,r*1.63,s)+r*1.65+dice.FRandRange(790,1620);
        P summit(along,s*across,dice.FRandRange(433,1698)+FMath::Max(0.,along/end)*goal.Z*.44);
        if((hero-summit).Size2D()<extent*1.4+r*1.63) continue;
        Ridge(land,summit,r,k+3+(s>0?1:0));
    }
    // The reverse view gets a second pair of headlands behind the spawn.
    for(int s : {-1,1}) Ridge(land,P(-3090,1237*s,s>0?789:1281),849,s+4);

    Atmosphere(land,c,end);
    for(int s : {-1,1}) for(int i=0;i<33;i++)
    {
        const double along=dice.FRandRange(-1700,float(end+1810));
        const double r=dice.FRandRange(61,179);
        P p(along,s*(Shore(c,along,r*2,s)+dice.FRandRange(714,1662)),garden::WaterZ-31);
        Color rock=Blend(land.ink.loam,land.ink.rock,.64);
        land.far.Ball(p,P(1,.88,1.04)*r,rock,7,4,FRotator::ZeroRotator,true);
        if(i%2==0) land.far.Ball(p+Up(r*.64),P(.76,.68,.44)*r,land.ink.turf,7,4,FRotator::ZeroRotator,true);
    }
}
}
