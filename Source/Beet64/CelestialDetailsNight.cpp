#include "CelestialDetails.h"

namespace orchard::celestial
{
using namespace biome;

// MOONBELL WOODS. Lantern-lit seed pods make homes in the forks of
// riverside trees. The roots grow through the water and cup the trunk.
namespace woods
{
constexpr Color Heartwood=0x35254f, BarkLight=0x70507e, Jade=0x178581;
constexpr Color Aqua=0x58f4cf, Indigo=0x292467, Magenta=0xc75bc4;

void Vine(Batch& b,P root,double len,Color blossom,int seed)
{
    const double bend=FMath::Sin(seed*2.43)*.14;
    P last=root;
    for(int k=1;k<=5;k++)
    {
        P tip=root+P(.063*FMath::Sin(k*1.21),bend*FMath::Sin(k*.6),-.2*k)*len;
        Strut(b,last,tip,6,Jade);
        if(k<5)
        {
            int s=(k+seed)%2?1:-1;
            Blade(b,tip,tip+P(8,52*s,-47),Forward(1),21,12,Jade,Aqua);
        }
        last=tip;
    }
    if(seed%3==0) Bellflower(b,last,46,blossom,0xb5fff3);
    else Blade(b,last,last+P(4,11,-79),Forward(1),27,14,0x3b7e9c,Aqua);
}

void Pod(Batch& b,P p,Color paint)
{
    // A bulbous, hollow acorn lantern carried on a rough wooden bracket.
    b.Tube(p-P(177,0,76),p+Up(46),66,44,Heartwood,7);
    b.Ball(p+Up(143),P(173,201,219),0xa45567,11,6,FRotator::ZeroRotator,true);
    b.Ball(p+Up(263),P(234,246,88),Indigo,12,5);
    b.Ball(p+Up(316),P(211,217,148),paint,11,6,FRotator::ZeroRotator,true);
    for(int i=0;i<10;i++)
    {
        double a=UE_DOUBLE_PI*i/5;
        P dir=Ray(a);
        b.Ball(p+dir*182+Up(277),P(58,67,58),i%2?paint:Blend(paint,0xff89ac,.34),7,4,dir.Rotation());
        if(i%2)
        {
            P w=p+dir*183+Up(134);
            b.Ball(w,P(26,52,77),Heartwood,8,4,dir.Rotation());
            b.Ball(w+dir*13,P(21,39,64),0xffdd8a,8,4,dir.Rotation());
            Strut(b,w+dir*34-Up(62),w+dir*34+Up(62),5,Heartwood);
            P rim=Ray(a+UE_DOUBLE_HALF_PI,41);
            Strut(b,w+dir*34-rim,w+dir*34+rim,5,Heartwood);
        }
    }
    P door=p+P(163,0,93);
    b.Ball(door,P(33,79,119),Heartwood,10,6);
    b.Ball(door+Forward(14),P(29,64,101),0x2b838a,9,6);
    b.Disc(door+P(44,0,38),Forward(1),31,Butter,10);
    b.Hoop(door+P(44,0,38),Forward(1),32,5,Heartwood,10,4);
    b.Ball(door+P(44,37,-21),P(9),Honey,7,4);
    b.Ball(p+P(147,0,-7),P(113,121,31),BarkLight,9,4);
    b.Tube(p+Up(427),p+P(-48,30,519),31,18,Heartwood,7);
    for(int s : {-1,1}) Blade(b,p+P(-35,23,492),p+P(-18,183*s,518+41*s),Forward(1),53,21,Jade,Aqua);
}

void Grove(Batch& b,bool village)
{
    P knot(39,-51,427),fork(-59,12,933);
    b.Tube(Up(-64),knot,219,153,Heartwood,9);
    b.Tube(knot-Up(32),fork,166,102,0x513758,9);
    for(int i=0;i<7;i++)
    {
        const double a=i*UE_DOUBLE_TWO_PI/7;
        P bent=Ray(a,251,146+41*(i%3));
        b.Tube(knot,bent,101,66,i%2?Heartwood:BarkLight,7);
        b.Tube(bent,Ray(a+.28,392,-28),72,27,Heartwood,7);
        P moss=Ray(a,216,162);
        b.Ball(moss,P(107,88,55),i%2?Jade:0x2e6579,7,4);
    }
    for(int j=0;j<5;j++)
    {
        double a=j*1.257+.1;
        P elbow=fork+Ray(a,249,128+11*j);
        P tip=elbow+Ray(a+.33,232,192+j*48);
        b.Tube(fork-Up(48),elbow,93,67,Heartwood,7);
        b.Tube(elbow,tip,71,37,BarkLight,7);
        Color low=j%2?0x1d2868:0x264383,high=j%3?0x188883:0x3072a5;
        b.Ball(tip,P(338,325,228),low,8,5,FRotator::ZeroRotator,true);
        b.Ball(tip+P(-19,28,112),P(279,291,201),high,8,5,FRotator::ZeroRotator,true);
        b.Ball(tip+P(51,37,223),P(177,191,128),Blend(high,Aqua,.32),8,4,FRotator::ZeroRotator,true);
        for(int k=-1;k<=1;k++)
        {
            P start=tip+Ray(a+.62*k,187,-83);
            Vine(b,start,190+57*((j*2+k+5)%5),j%2?Magenta:0x68d6ee,3*j+k+1);
        }
    }
    b.Tube(fork-Up(62),Up(1550),129,56,Heartwood,8);
    b.Ball(Up(1639),P(369,378,307),0x234686,9,6,FRotator::ZeroRotator,true);
    b.Ball(Up(1807),P(288,302,233),0x2fa69e,9,5,FRotator::ZeroRotator,true);
    if(village)
    {
        Pod(b,P(116,-28,547),Magenta);
        P branchEnd(-67,331,751);
        b.Tube(knot,branchEnd,85,49,Heartwood,7);
        Batch home;
        Pod(home,P(0),0x6e60d7);
        b.Add(home,branchEnd,Yaw(69),.64);
    }
    else
    {
        // Patches of phosphorescent shelf fungus spiral up the trunk.
        for(int j=0;j<10;j++)
        {
            double a=j*1.84;
            P p=knot+(fork-knot)*(.09*j)+Ray(a,142-4*j);
            b.Ball(p,P(92,91,27),Indigo,8,4);
            b.Ball(p+Up(16),P(84,85,25),j%2?Magenta:0x40c6bd,8,4);
        }
    }
}

void Mushroom(Batch& b,P p,double h,Color cap)
{
    P neck=p+P(.047,-.05,.62)*h;
    b.Tube(p,neck,h*.137,h*.071,0xaedcf0,7);
    b.Tube(neck-Up(h*.12),neck-Up(h*.041),h*.18,h*.063,Aqua,7);
    b.Ball(neck,P(.51,.48,.134)*h,0x8ffbec,9,4);
    b.Ball(neck+Up(h*.105),P(.51,.48,.328)*h,cap,10,5);
    for(int i=0;i<6;i++)
    {
        double a=i*UE_DOUBLE_PI/3;
        b.Ball(neck+Ray(a,h*.308,h*.344),P(.086,.069,.04)*h,i%2?0xffc8ec:Snow,6,2,FRotator(-29,i*60.,0));
    }
}

void Dress(Landscape& land,const garden::Course& course)
{
    Batch house,tree,toadstools,fern;
    Grove(house,true);
    Grove(tree,false);
    auto plant=[&](const Batch& art,double x,double y,double yaw,double size)
    {
        P p(x,y,garden::WaterZ);
        land.far.Add(art,p,Yaw(yaw),size);
        Ripples(land.far,p,248*size,0x53d7e8);
        return p+Up(1420*size);
    };
    plant(tree,330,-1940,111,.86);
    const P oakHome=plant(house,2710,-3750,85,.75);
    const P oakTree=plant(tree,5200,-3780,78,1.13);
    const P bellHome=plant(house,9480,-1400,150,1.83);
    const P bellTree=plant(tree,10470,713,172,1.69);
    const P pondHome=plant(house,6440,3020,237,.80);
    const P pondTree=plant(tree,4610,3060,270,.88);
    plant(house,1240,2610,266,.82);
    plant(tree,-1730,530,-26,.9);

    // Trailing tendrils between the trees carry the bell motif down below
    // their canopies. They end well beyond the outermost jumping routes.
    auto festoon=[&](P a,P d)
    {
        Cable(land.far,a,d,297,14,0x275767,18);
        for(int j=1;j<18;j++)
        {
            P p=Sag(a,d,297,j/18.);
            Vine(land.far,p,108+69*(j%4),j%2?Magenta:0x8782f5,j);
        }
    };
    festoon(oakHome,oakTree);
    festoon(bellHome,bellTree);
    festoon(pondTree,pondHome);
    Mushroom(toadstools,P(-4,-17,0),83,0xc057c7);
    Mushroom(toadstools,P(18,34,0),55,0x6486eb);
    Mushroom(toadstools,P(27,-44,0),39,0xc86ac7);
    Shoots(toadstools,P(-9,17,0),63,Jade,Aqua);
    for(int i=-1;i<=1;i++)
    {
        Shoots(fern,P(0,i*36,0),i?40:73,0x1d436d,i?Aqua:0x6fe9cc);
        Mushroom(fern,P(18,33*i,0),i?35:47,i?0x7893ed:Magenta);
    }
    Edges(land,course,toadstools,66,{{-353,239,23,1.03},{453,195,204,.88},{2490,-1645,136,.83},
        {4314,-2737,85,.81},{3883,938,210,.79},{6280,1791,150,.75},
        {2138,1810,-84,.84},{6377,-288,95,.72},{8040,-123,172,.86}});
    Edges(land,course,fern,62,{{501,-347,148,.95},{-122,-414,10,1.},
        {2002,-1938,26,.82},{3540,1068,51,.74},{5925,1318,87,.81},
        {1960,1218,96,.78},{7633,440,286,.85}});
}
} // namespace woods

// LANTERN LABYRINTH. The gold line around the silkscreen continues onto
// the roof beams, the paper shades and the brass fittings of the bridge.
namespace lanterns
{
constexpr Color Plum=0x421a45, Carmine=0xc12950, Ember=0xff7152, Brass=0xffad54;
constexpr Color Night=0x282044, Tile=0x554478, Sakura=0xff93bb, Jade=0x34aca1;

void Lamp(Batch& b,P top,double r,Color paper)
{
    P p=top-Up(r*1.57);
    Strut(b,p,top,r*.113,Brass);
    const double h[]={-1.06,-.74,-.15,.15,.74,1.06};
    const double profile[]={.56,.88,1.,1.,.88,.56};
    for(int k=0;k<10;k++)
    {
        const double a=k*UE_DOUBLE_PI/5,d=a+UE_DOUBLE_PI/5;
        auto sample=[&](int i,double angle){return p+Ray(angle,profile[i]*r,h[i]*r);};
        for(int j=0;j<5;j++)
        {
            Color low=Blend(paper,Butter,(j==1||j==2?.42:.08)+(k%2)*.085);
            Color high=Blend(paper,Butter,(j==2||j==3?.37:.0)+(k%2)*.085);
            b.Quad(sample(j,a),sample(j,d),sample(j+1,d),sample(j+1,a),low,high,Ray(a));
        }
    }
    for(int s : {-1,1})
    {
        b.Tube(p+Up(s*r*1.04),p+Up(s*r*1.27),.65*r,.52*r,Night,9);
        b.Link(p+Up(s*r*.89),p+Up(s*r*.98),.78*r,Brass,10);
    }
    b.Tube(p-Up(r*1.22),p-Up(r*1.98),.065*r,.23*r,Carmine,6);
    b.Ball(p-Up(r*1.44),P(.171*r),Honey,6,4);
}

void Gate(Batch& b)
{
    for(int s : {-1,1})
    {
        P foot=Across(391*s),head=P(0,364*s,994);
        b.Tube(foot-Up(46),foot+Up(145),154,106,Plum,9);
        b.Link(foot+Up(89),foot+Up(135),139,Tile,9);
        b.Tube(foot+Up(118),head,66,49,Carmine,10);
        b.Tube(foot+Up(131),foot+Up(312),87,78,Night,10);
        for(int j : {193,306,728,879})
        {
            P p=foot+(head-foot)*(j*.001);
            b.Link(p-Up(14),p+Up(14),j<330?89:69,Brass,10);
        }
        b.Box(head-Up(55),P(142,119,37),Plum);
        b.Box(head-Up(12),P(157,141,17),Carmine);
        Strut(b,P(32,552*s,988),P(32,552*s,1095),8,Plum);
        Lamp(b,P(32,552*s,988),89,Ember);
        b.Box(P(0,s*383,881),P(67,22,121),Plum,FRotator(0,0,38*s));
        Strut(b,P(0,384*s,570),P(0,231*s,784),18,Carmine);
    }
    b.Box(Up(822),P(59,485,44),Carmine);
    b.Box(Up(777),P(64,512,12),Brass);
    // A bowed hip roof with a dark underbelly and separate glazed ridges.
    auto eave=[&](double t,int sign,double inset)
    {
        double curve=t*t*t*t;
        return P(sign*(171-inset*121),t*(713.-inset*102),1037+179*curve+121*inset);
    };
    for(int i=-9;i<9;i++)
    {
        double a=i/9.,d=(i+1)/9.;
        P ridgeA=eave(a,0,1.25),ridgeD=eave(d,0,1.25);
        Strut(b,ridgeA,ridgeD,24,Brass);
        for(int s : {-1,1})
        {
            P edge=eave(a,s,0),next=eave(d,s,0);
            b.Quad(edge,next,ridgeD,ridgeA,Tile,i%2?Night:Plum,Up(1));
            b.Quad(edge-Up(57),next-Up(57),next,edge,Night,Tile,Forward(s));
            Strut(b,edge,ridgeA,12,i%2?Tile:Night);
            Strut(b,edge-Up(37),next-Up(37),10,Brass);
            b.Ball(edge,P(14),Brass,6,3);
        }
        b.Quad(eave(a,1,0)-Up(57),eave(d,1,0)-Up(57),eave(d,-1,0)-Up(57),eave(a,-1,0)-Up(57),Plum,Night,Up(-1));
    }
    for(int s : {-1,1})
    {
        P a=eave(s,1,0),d=eave(s,-1,0),tip=eave(s,0,1.25);
        b.Face(a,d,tip,Night,Across(s));
        b.Quad(a-Up(57),d-Up(57),d,a,Plum,Night,Across(s));
        b.Ball(tip,P(43),Brass,8,5);
        b.Tube(tip,tip+P(0,s*47,115),32,0,Honey,7);
    }
    // Silk cords between the inner brackets, and a blossom in a gold frame.
    Cable(b,P(38,-344,771),P(38,344,771),145,9,Butter);
    for(int j=-2;j<=2;j++)
    {
        P p=Sag(P(38,-344,771),P(38,344,771),145,.5+j*.159);
        Lamp(b,p,j?44:65,j%2?Carmine:Ember);
    }
    b.Box(Up(922),P(43,111,127),Brass);
    b.Box(Up(922),P(49,98,114),Night);
    Rosette(b,P(51,0,927),Forward(1),99,Sakura,Brass,5);
}

void Cherry(Batch& b)
{
    b.Tube(P(0),Up(46),67,95,Plum,10);
    b.Link(Up(42),Up(51),99,Brass,10);
    b.Disc(Up(52),Up(1),88,0x623951,10);
    P knot(4,-37,105),fork(-8,12,169);
    b.Tube(Up(49),knot,24,18,0x593052,7);
    b.Tube(knot,fork,19,13,Plum,7);
    for(int i=0;i<5;i++)
    {
        P end=Ray(i*2.37,89,197+13*i);
        P start=i==0||i==3?knot:fork;
        b.Tube(start,end,13,6,Plum,7);
        b.Ball(end,P(64,69,42),i%2?0xd33974:0xe65e88,7,4,FRotator::ZeroRotator,true);
        b.Ball(end+P(5,2,27),P(49,59,38),i%2?Sakura:0xffb9c6,8,4,FRotator::ZeroRotator,true);
        for(int k=0;k<3;k++)
        {
            P dir=Ray(i*2.37+k*.99,1,.41);
            b.Ball(end+dir*52,P(21),k%2?Sakura:0xffced3,6,3);
        }
    }
    Shoots(b,Up(48),67,0x245967,Jade);
}

void Panels(Landscape& land,const garden::Course& course)
{
    // Slender lacquered posts hug the unpainted selvedge. They stop below
    // the roof and leave the bypass around each end of the screen open.
    for(const garden::Plot& plot : course.plots)
    {
        if(plot.kind!=garden::Ground::Stone || plot.extent.y<1100) continue;
        int side=plot.p.x>3600?1:-1;
        P origin=Vec(plot.p)+P(side*(plot.extent.x+14),0,-912);
        Batch frame;
        for(int s : {-1,1})
        {
            P p=Across(s*1215);
            frame.Link(p,p+Up(849),22,Carmine,8);
            for(int h : {31,115,727,825})
                frame.Link(p+Up(h-12),p+Up(h+12),29,Brass,8);
            frame.Ball(p+Up(859),P(34),Brass,8,5);
            P hook=p+P(53,-36*s,865);
            Strut(frame,p+Up(850),hook,8,Plum);
            Lamp(frame,hook,32,Ember);
        }
        frame.Box(Up(857),P(19,1209,13),Night);
        frame.Box(Up(875),P(21,1199,6),Brass);
        for(int j=-9;j<=9;j++)
            frame.Disc(P(20,118*j,857),Forward(1),7,Brass,6);
        land.detail.Add(frame,origin,Yaw(side>0?0:180));
    }
    // Paper lattice on the short ends of the four inner partitions.
    Batch lattice;
    lattice.Box(P(1,0,0),P(1,131,295),Plum);
    for(int i=-2;i<=2;i++) for(int j=-4;j<=4;j++)
        lattice.Box(P(2,48*i,61*j),P(.5,21,27),(i+j)%3?0xffc286:0xffb177);
    for(int s : {-1,1})
    {
        lattice.Box(P(3,131*s,0),P(2,9,297),Carmine);
        lattice.Box(P(3,0,s*285),P(2,123,9),Carmine);
        lattice.Box(P(5,0,s*176),P(1,132,6),Brass);
    }
    lattice.Disc(P(4,0,0),Forward(1),107,Plum,18);
    lattice.Disc(P(5,0,0),Forward(1),97,Night,18);
    for(int j=0;j<5;j++)
    {
        P p=P(6,0,0)+Dial(j*UE_DOUBLE_TWO_PI/5,49);
        lattice.Disc(p+Forward(j*.31),Forward(1),31,Sakura,8);
    }
    lattice.Disc(P(8,0,0),Forward(1),28,Brass,10);
    for(const garden::Plot& plot : course.plots)
    {
        if(plot.kind!=garden::Ground::Wall) continue;
        for(int s : {-1,1})
            land.detail.Add(lattice,Vec(plot.p)+P(s*(plot.extent.x+.69),0,-347),Yaw(s>0?0:180));
    }
}

void Dress(Landscape& land,const garden::Course& course)
{
    Panels(land,course);
    Batch arch,cherry,shrine;
    Gate(arch);
    Cherry(cherry);
    auto gate=[&](double x,double y,double yaw,double size)
    {
        P foot(x,y,garden::WaterZ);
        land.far.Add(arch,foot,Yaw(yaw),size);
        for(int s : {-1,1})
        {
            P p=foot+Yaw(yaw).RotateVector(Across(391.*size*s));
            Ripples(land.far,p,151*size,0xffc580);
        }
    };
    gate(2390,-3370,98,1.09);
    gate(6870,-3180,57,1.21);
    gate(9790,1890,229,1.19);
    gate(10720,-259,180,1.52);
    gate(-1260,-526,16,1.07);
    for(P p : {P(417,1780,0),P(133,-1880,0),P(4230,3580,0),P(7200,-1950,0),P(8100,2200,0)})
    {
        double size=p.X>5000?3.64:p.X>2000?3.42:3.78;
        p.Z=garden::WaterZ-24;
        land.far.Add(cherry,p,Yaw(p.X*.2),size);
        Ripples(land.far,p+Up(24),76*size,0xffbf91);
    }
    Edges(land,course,cherry,99,{{-281,-368,51,.81},{1470,-1883,44,.81},
        {1434,1831,-33,.87},{5706,1832,-131,.88},{5647,-1861,134,.86},
        {3469,2017,-88,.82},{3650,-1998,91,.74},{4333,-3271,84,.72}});

    // Lantern finials reuse the bridge's existing post positions. Even the
    // lowest tassel is outside the central strip of boards.
    for(const garden::Plot& bridge : course.plots)
    {
        if(bridge.kind!=garden::Ground::Bridge) continue;
        for(int j=-1;j<=1;j++) for(int s : {-1,1})
        {
            P p=Vec(bridge.p)+P(j*(bridge.extent.x-20),s*(bridge.extent.y-8),76);
            land.detail.Link(p,p+Up(24),14,Plum,8);
            land.detail.Link(p+Up(23),p+Up(32),23,Brass,8);
            Lamp(land.detail,p+Up(89),21,j?Ember:0xffb844);
            land.detail.Tube(p+Up(82),p+Up(108),32,5,Plum,8);
            land.detail.Ball(p+Up(107),P(7),Brass,7,4);
        }
    }

    shrine.Box(Up(13),P(49,51,13),Plum);
    shrine.Box(Up(27),P(43,44,6),Brass);
    shrine.Box(Up(69),P(31,31,39),Carmine);
    for(int s : {-1,1})
    {
        shrine.Box(P(32*s,0,69),P(2,19,26),Butter);
        shrine.Box(P(0,32*s,69),P(19,2,26),Butter);
        shrine.Box(P(34*s,0,69),P(2,22,4),Plum);
        shrine.Box(P(0,34*s,69),P(22,2,4),Plum);
    }
    shrine.Box(Up(111),P(50,50,6),Brass);
    for(int s : {-1,1})
    {
        shrine.Face(P(57*s,-57,117),P(57*s,57,117),Up(151),Night,Forward(s));
        shrine.Face(P(-57,57*s,117),P(57,57*s,117),Up(151),Tile,Across(s));
    }
    shrine.Ball(Up(151),P(12),Brass,7,4);
    Edges(land,course,shrine,64,{{503,-242,153,.76},{-403,250,37,.91},
        {1396,-591,180,.95},{1396,573,180,.95},{2944,2027,-88,.83},{3920,-2027,90,.92},
        {5800,-581,0,.96},{5800,586,0,.96},{4522,-2692,-29,.75}});

    // Low-contrast, flush wave borders along the walls, with windblown
    // petals collecting in the quiet corners of the courtyard.
    Batch& art=land.detail;
    for(const garden::Plot& wall : course.plots)
    {
        if(wall.kind!=garden::Ground::Wall) continue;
        for(int s : {-1,1}) for(int j=-6;j<=6;j++)
        {
            P p(wall.p.x+116*j,wall.p.y+s*(wall.extent.y+18),29.12);
            for(int k=0;k<6;k++)
            {
                auto wave=[&](int i,double r)
                {
                    double a=i*UE_DOUBLE_PI/6;
                    return p+P(r*FMath::Cos(a),s*r*FMath::Sin(a),0);
                };
                art.Quad(wave(k,43),wave(k+1,43),wave(k+1,57),wave(k,57),0x53a495,0x88c397,Up(1));
                art.Face(p,wave(k,27),wave(k+1,27),0x63b4a1,Up(1));
            }
        }
    }
    for(P center : {P(1543,-1616,29),P(1565,1750,29),P(3550,1800,29),P(3665,-1865,29),
                    P(5430,1630,29),P(5582,-1660,29),P(1444,-710,29),P(1483,636,29)})
    {
        for(int j=0;j<26;j++)
        {
            P p=center+Ray(j*2.39+center.Y,31+8*j,.013*j);
            if(course.floor({float(p.X),float(p.Y),31},0,nullptr,-91)!=28.f) continue;
            bool clear=true;
            for(const garden::Item& item : course.items)
                if((p-Vec(item.p)).Size2D()<98+Vec(item.travel).Size2D()) { clear=false; break; }
            if(!clear) continue;
            P d=Ray(j*.87,10+3*(j%2)),v=Ray(j*.87+UE_DOUBLE_HALF_PI,7);
            art.Quad(p-d,p+v,p+d,p-v,j%2?Sakura:0xea8ca3,0xffccd5,Up(1));
        }
    }
}
} // namespace lanterns

// STARLIGHT STEPS. A canal city of chart rooms and observatories.
// Its slender arcades dip below the stepping stones at the start.
namespace stars
{
constexpr Color Indigo=0x221956, Dusk=0x403390, Iris=0x7551c6, Sky=0x50c7e8;
constexpr Color Mist=0x9ff4ff, Gold=0xffbb52, Ivory=0xffeda9, Bronze=0xc37047;

void Drum(Batch& b,P p,double height,double radius,Color plaster)
{
    b.Tube(p,p+Up(height),radius,radius*.94,plaster,12);
    for(int j=0;j<12;j++)
    {
        double angle=j*UE_DOUBLE_PI/6;
        P line=Ray(angle),n=Ray(angle+UE_DOUBLE_PI/12);
        P toe=p+line*radius,tip=p+Up(height)+line*(radius*.94);
        b.Tube(toe,tip,radius*.047,radius*.031,Indigo,5,false);
        auto surface=[&](double t){return p+Up(height*t)+n*(radius*.9659258*(1.-.06*t)+2.);};
        P sill=surface(.25),head=surface(.71);
        P side=Ray(angle+UE_DOUBLE_HALF_PI+UE_DOUBLE_PI/12,radius*.127);
        P lintel=surface(.825);
        Color pane=j%3?Mist:Ivory;
        b.Quad(sill-side,sill+side,head+side,head-side,Sky,pane,n);
        b.Face(head-side,head+side,lintel,pane,n);
        b.Quad(sill-side*1.43,sill+side*1.43,sill+side*1.43-Up(21),sill-side*1.43-Up(21),Indigo,Iris,n);
        Strut(b,sill+n*3,lintel+n*3,4,plaster);
    }
    b.Link(p,p+Up(29),radius*1.055,Indigo,12);
    b.Link(p+Up(height-31),p+Up(height),radius*1.12,Gold,12);
}

void Dome(Batch& b,P p,double r,Color roof)
{
    // Alternating glazed ribs taper to a single copper finial.
    const double h[]={0,.21,.56,.76,.94,1.19},width[]={1.,1.064,.92,.67,.32,.064};
    for(int i=0;i<16;i++)
    {
        double angle=i*UE_DOUBLE_PI/8;
        auto at=[&](int k,double a){return p+Ray(a,r*width[k],r*h[k]);};
        Color panel=i%2?roof:Blend(roof,Indigo,.27);
        for(int j=0;j<5;j++)
        {
            P a=at(j,angle),d=at(j+1,angle),e=at(j+1,angle+UE_DOUBLE_PI/8),f=at(j,angle+UE_DOUBLE_PI/8);
            b.Quad(a,f,e,d,panel,Blend(panel,Mist,.16),Ray(angle));
            if(i%2==0) Strut(b,a,d,.022*r,Gold);
        }
    }
    b.Ball(p+Up(1.19*r),P(.116*r),Gold,9,5);
    b.Tube(p+Up(1.22*r),p+Up(1.74*r),r*.061,0,Ivory,7);
}

void Lens(Batch& b)
{
    // A brass telescope pointed through the slit in the dome. Most of the
    // long indigo tube is visible in profile from the lower steps.
    P pivot=Up(1153),n=P(.6,.8,.61).GetSafeNormal();
    auto at=[&](double t){return pivot+n*t;};
    b.Tube(at(-331),at(597),62,128,Indigo,16);
    for(int k=0;k<5;k++)
    {
        double t=-291+213*k,r=81+15*k;
        b.Tube(at(t),at(t+26),r+5,r+5,Gold,14);
        b.Tube(at(t+26),at(t+59),r+5,r-9,Bronze,14);
    }
    b.Tube(at(563),at(642),146,160,Gold,16);
    b.Disc(at(643),n,134,Indigo,16);
    b.Ball(at(645),P(22,114,114),Sky,12,7,n.Rotation());
    b.Ball(at(663)+Up(39)-Forward(36),P(7,49,21),Mist,8,4,n.Rotation());
    P tangent=P(-n.Y,n.X,0).GetSafeNormal();
    for(int s : {-1,1})
    {
        P axle=pivot+tangent*(136*s);
        b.Tube(pivot,axle,112,127,Iris,12);
        b.Link(axle,axle+tangent*(21*s),91,Gold,12);
        b.Ball(axle+tangent*(18*s),P(53),Ivory,8,5);
    }
}

void Observatory(Batch& b)
{
    b.Tube(Up(-57),Up(273),357,276,Indigo,12,false);
    Drum(b,Up(240),381,286,Dusk);
    Drum(b,Up(611),299,250,Iris);
    b.Link(Up(896),Up(940),321,Indigo,16);
    b.Ball(Up(940),P(298,298,285),0x3c6cae,16,9);
    b.Hoop(Up(964),Up(1),295,16,Sky,16,5);
    // The slot follows the dome in two directions. Its arch shares the
    // optical axis and each brass rail meets the dome at the same radius.
    P axis(.6,.8,0),tangent(-.8,.6,0);
    auto shell=[&](double a,double side)
    {
        return Up(940)+(axis*FMath::Cos(a)*(302-21*side*side)+Up(FMath::Sin(a)*(291-21*side*side)))+tangent*(112*side);
    };
    for(int j=0;j<11;j++)
    {
        double a=.17+j*.187,d=a+.187;
        for(int s : {-1,1})
        {
            P p=shell(a,s);
            b.Quad(p,shell(a,0),shell(d,0),shell(d,s),Indigo,Indigo,p-Up(940));
            Strut(b,p,shell(d,s),15,Gold);
        }
    }
    Lens(b);
    for(int s : {-1,1})
    {
        P p(0,329*s,-18);
        b.Tube(p,p+Up(354),133,84,Dusk,9);
        Drum(b,p+Up(344),228,102,Iris);
        Dome(b,p+Up(565),112,s>0?Sky:Iris);
    }
}

void Astronomer(Batch& b,bool lunar)
{
    b.Tube(Up(-43),Up(336),238,163,Indigo,10,false);
    Drum(b,Up(303),399,168,Dusk);
    Drum(b,Up(700),349,145,0x58429c);
    Dome(b,Up(1040),169,lunar?0x2eb9c9:0x6286de);
    // A midnight clock with a hand-cut sunburst instead of numerals.
    P p(186,0,740);
    b.Link(p-Forward(121),p,184,Indigo,16);
    b.Disc(p+Forward(4),Forward(1),165,lunar?0x392076:0x3050a2,16);
    b.Hoop(p,Forward(1),185,15,Gold,20,5);
    for(int k=0;k<12;k++)
    {
        double a=k*UE_DOUBLE_PI/6;
        Star(b,p+Forward(11)+Dial(a,141),k%3?14:26,k%3?Mist:Ivory,4,a);
    }
    if(lunar)
    {
        b.Disc(p+Forward(7),Forward(1),102,Gold,22);
        b.Disc(p+P(9,26,22),Forward(1),85,0x392076,22);
        Star(b,p+P(21,29,18),47,Ivory,4);
    }
    else
    {
        for(double a : {-.5,1.03})
            b.Tube(p+Forward(19),p+Forward(19)+Dial(a,a<0?121:94),18,4,Ivory,6);
        b.Ball(p+Forward(27),P(25),Gold,9,5);
    }
    for(int s : {-1,1})
    {
        P arm(0,243*s,550);
        b.Link(Up(411),arm,24,Iris,7);
        b.Link(Up(505),arm,16,Gold,7);
        b.Tube(arm,arm+Up(341),45,31,Dusk,8);
        b.Link(arm+Up(299),arm+Up(347),48,Gold,8);
        Gem(b,arm+Up(331),arm+Up(493),32,Sky,Mist);
    }
}

void Arcade(Batch& b,P a,P d,int n,double spring)
{
    // The arcade is a thin curving ribbon between columns, with no deck.
    P normal=(Up(1)^(d-a)).GetSafeNormal();
    for(int k=0;k<n;k++)
    {
        auto arch=[&](double t)
        {
            double f=(k+t)/n;
            return a+(d-a)*f+Up(spring*FMath::Sin(t*UE_DOUBLE_PI));
        };
        for(int j=0;j<9;j++)
        {
            P p=arch(j/9.),q=arch((j+1)/9.);
            for(int s : {-1,1})
            {
                P v=normal*(34*s);
                b.Quad(p+v-Up(99),q+v-Up(99),q+v,p+v,Dusk,Iris,v);
                Strut(b,p+v-Up(17),q+v-Up(17),9,Sky);
            }
            b.Quad(p-normal*34,p+normal*34,q+normal*34,q-normal*34,0x7879e4,Iris,Up(1));
            b.Quad(p-normal*34-Up(99),p+normal*34-Up(99),q+normal*34-Up(99),q-normal*34-Up(99),Indigo,Dusk,Up(-1));
        }
        if(k==0) continue;
        P joint=arch(0);
        b.Tube(P(joint.X,joint.Y,garden::WaterZ-54),joint+Up(76),93,57,Indigo,9);
        b.Link(joint+Up(49),joint+Up(93),85,Gold,9);
        Dome(b,joint+Up(85),74,Iris);
    }
}

void Dress(Landscape& land,const garden::Course& course)
{
    Batch hall,clock,moon,dial,chart;
    Observatory(hall);
    Astronomer(clock,false);
    Astronomer(moon,true);
    auto& b=land.far;
    auto place=[&](const Batch& art,double x,double y,double yaw,double scale)
    {
        P foot(x,y,garden::WaterZ);
        b.Add(art,foot,Yaw(yaw),scale);
        Ripples(b,foot,(&art==&hall?329:226)*scale,Mist);
        return foot+Up(550*scale);
    };
    const P nearHall=place(hall,1680,-1340,76,.69);
    const P nearClock=place(clock,2790,-2070,146,.68);
    const P moonTower=place(moon,6060,-2640,114,1.35);
    const P highHall=place(hall,7720,-1910,134,1.54);
    const P highClock=place(clock,9210,-900,169,1.85);
    place(moon,8940,2150,218,1.39);
    const P stairHall=place(hall,4030,3740,231,1.35);
    const P stairClock=place(clock,1970,3020,258,1.28);
    place(clock,849,1500,241,.78);
    const P rearHall=place(hall,-1570,970,-72,.99);
    const P rearClock=place(clock,-1130,-1370,43,1.17);
    Arcade(b,nearHall,nearClock,2,141);
    Arcade(b,moonTower,highHall,3,242);
    Arcade(b,highHall,highClock,3,243);
    Arcade(b,stairHall,stairClock,3,282);
    Arcade(b,rearClock,rearHall,3,213);

    // An engraved sundial and an open star chart for the launch terraces.
    dial.Tube(P(0),Up(45),45,25,Dusk,10);
    dial.Link(Up(11),Up(17),43,Gold,10);
    dial.Tube(Up(41),Up(64),25,64,Iris,12);
    dial.Link(Up(61),Up(69),66,Gold,16);
    dial.Disc(Up(70),Up(1),61,Indigo,16);
    for(int k=0;k<12;k++)
    {
        double a=k*UE_DOUBLE_PI/6;
        dial.Face(Ray(a-.07,53,71),Ray(a+.07,53,71),Ray(a,k%3?42:24,71),k%3?Mist:Gold,Up(1));
    }
    dial.Face(P(-33,0,70),P(15,0,70),P(36,0,124),Gold,Across(1),true);
    dial.Link(P(-33,0,71),P(36,0,124),3,Ivory,5);
    dial.Ball(P(36,0,124),P(8),Mist,7,4);
    Edges(land,course,dial,68,{{-246,343,-33,.91},{2184,1212,25,.86},
        {4732,1402,221,.79},{4512,-2527,160,.81},{7390,804,-102,.82}});

    chart.Link(P(0),Up(57),16,Indigo,8);
    chart.Tube(P(0),Up(22),46,17,Iris,8);
    const FRotator tilt(-23,0,0);
    auto at=[&](double x,double y,double z){return Up(71)+tilt.RotateVector(P(x,y,z));};
    chart.Box(Up(65),P(42,59,10),Gold,tilt);
    chart.Box(at(0,0,7),P(45,57,3),0x3155a1,tilt);
    for(int s : {-1,1}) chart.Link(at(-55,56*s,10),at(55,56*s,10),8,Ivory,8);
    P last(0);
    for(int j=0;j<6;j++)
    {
        P p=at(17*FMath::Sin(j*2.),14*j-36,12);
        if(j>0) Strut(chart,last,p,1.5,Sky);
        chart.Ball(p,P(j%3?3:6),j%3?Mist:Ivory,6,3);
        last=p;
    }
    Edges(land,course,chart,72,{{541,211,214,.89},{-376,-218,49,.84},
        {2794,1412,224,.68},{4420,650,101,.83},{7581,168,159,.78}});
}
} // namespace stars

// THE GRAFT THRONE. The same crowned eye is sewn into the king's standards,
// worked into the two keep walls and set in the back of the distant throne.
namespace throne
{
constexpr Color Iron=0x21112f, Plum=0x401742, Violet=0x612068, Ash=0x5a386b;
constexpr Color Rubine=0xaf174e, Scarlet=0xf53368, Rose=0xff79a2, Copper=0xee8a4b;

void Banner(Batch& b)
{
    // A cloth pennon pulled into a point by its enamel brooch.
    for(int s : {-1,1})
    {
        Color c=s>0?0xa6154e:0x83194c;
        b.Quad(P(0,0,0),P(0,98*s,0),P(0,98*s,-231),P(0,0,-304),Rubine,c,Forward(1));
        b.Quad(P(0,0,0),P(0,98*s,0),P(0,98*s,-231),P(0,0,-304),c,Plum,Forward(-1));
        P seam(2,84*s,-213),corner(2,93*s,-222);
        b.Quad(P(2,0,-273),seam,corner,P(2,0,-288),Copper,Honey,Forward(1));
        b.Quad(P(2,84*s,-9),P(2,93*s,-9),corner,seam,Copper,Copper,Forward(1));
        P notch(4,28*s,-81),rim(4,49*s,-111),base(4,0,-111);
        b.Face(P(4,0,-39),notch,base,Honey,Forward(1));
        b.Face(P(4,61*s,-49),rim,notch,Copper,Forward(1));
        b.Face(base,notch,rim,Honey,Forward(1));
        b.Face(P(5,-68,-173),P(5,68,-173),P(5,0,-173+43*s),s>0?Butter:Honey,Forward(1));
        b.Face(P(7,-19,-173),P(7,19,-173),P(7,0,-173+39*s),Iron,Forward(1));
        b.Ball(P(0,127*s,0),P(16),Copper,7,4);
    }
    b.Link(Across(-128),Across(128),11,Copper,7);
    b.Disc(P(8,-7,-154),Forward(1),6,Snow,7);
    b.Ball(P(0,0,-300),P(12),Honey,7,4);
}

void Thorn(Batch& b,P root,P dir,double h)
{
    P elbow=root+dir*h*.48+Up(h*.46);
    b.Tube(root,elbow,h*.237,h*.121,Plum,6,false);
    b.Tube(elbow,root+dir*(h*.64)+Up(h),h*.123,0,0xb41e51,6,false);
}

void Briar(Batch& b,double phase)
{
    // A thorny runner spirals around the vertical stone shaft. Its root and
    // tip disappear into the masonry, so it reads as one continuous plant.
    auto at=[&](int i)
    {
        double t=i/23.,a=phase+t*UE_DOUBLE_TWO_PI*1.15;
        return Ray(a,262-37*t-57*FMath::Pow(2*t-1,8.),134+702*t);
    };
    for(int i=0;i<23;i++)
    {
        P p=at(i),q=at(i+1),dir=P(p.X,p.Y,0).GetSafeNormal();
        b.Tube(p,q,35-i*.82,36-i*.82,i%3?Iron:0x361033,7,false);
        if(i%2==1) Thorn(b,p,dir,139-i*2);
        if(i%4==0)
        {
            P v=Up(1)^dir;
            Blade(b,p,p+v*121+Up(51),dir,38,12,0x431449,0x932562);
        }
    }
}

void Belfry(Batch& b)
{
    b.Tube(Up(-68),Up(203),315,250,Iron,12,false);
    b.Tube(Up(203),Up(835),250,211,Plum,12);
    for(int k=0;k<12;k++)
    {
        double a=(k+.5)*UE_DOUBLE_PI/6;
        P n=Ray(a),v=Ray(a+UE_DOUBLE_HALF_PI);
        auto panel=[&](double z,double y,double depth=0.)
        {
            return n*(242-(z-203)*.059+depth)+v*y+Up(z);
        };
        if(k%2)
        {
            b.Quad(panel(337,-44),panel(337,44),panel(605,44),panel(605,-44),Iron,Ash,n);
            b.Face(panel(605,-44),panel(605,44),panel(746,0),Ash,n);
            for(int s : {-1,1})
            {
                Strut(b,panel(355,42*s,3),panel(591,42*s,3),9,Iron);
                Strut(b,panel(591,42*s,3),panel(735,0,3),9,Iron);
            }
            for(int i=-1;i<=1;i++)
            {
                double y=i*19,h=i?564:621;
                b.Quad(panel(377,y-7,5),panel(377,y+7,5),panel(h,y+7,5),panel(h,y-7,5),Rubine,Rose,n);
                b.Face(panel(h,y-7,5),panel(h,y+7,5),panel(h+37,y,5),Rose,n);
            }
        }
        else
        {
            P foot=panel(192,0),tip=panel(715,0);
            b.Tube(foot,tip,36,17,Ash,5);
            b.Tube(tip,tip+n*41+Up(84),24,0,Violet,5);
        }
    }
    for(int z : {171,220,766,841})
    {
        double r=z<300?272:244;
        b.Tube(Up(z-23),Up(z+23),r,r+16,z==220?Ash:Iron,12);
    }
    b.Tube(Up(843),Up(993),247,338,Violet,12);
    b.Link(Up(964),Up(1017),344,Iron,12);
    b.Link(Up(944),Up(970),332,Copper,12);
    for(int j=0;j<12;j++)
    {
        double a=UE_DOUBLE_PI*j/6;
        P ledge=Ray(a,285,1063);
        b.Box(ledge,P(49,53,74),j%2?Plum:Ash,Yaw(j*30.));
        b.Box(ledge+Up(61),P(55,57,17),Iron,Yaw(j*30.));
        b.Tube(ledge+Up(77),ledge+Ray(a,32,162),36,0,j%2?Rubine:Violet,6);
    }
    Briar(b,1.5);
    // The standard hangs from two brackets, clear of the tapered walls.
    Batch flag;
    Banner(flag);
    for(int s : {-1,1}) b.Link(P(193,136*s,894),P(328,136*s,894),13,Iron,6);
    b.Add(flag,P(329,0,894),Yaw(0),1.23);
}

void Steeple(Batch& b)
{
    Belfry(b);
    b.Link(Up(1002),Up(1296),199,Plum,10);
    for(int k=0;k<10;k++)
    {
        double angle=(k+.5)*UE_DOUBLE_PI/5;
        P n=Ray(angle),side=Ray(angle+UE_DOUBLE_HALF_PI,24);
        P p=n*191+Up(1118);
        b.Quad(p-side,p+side,p+side+Up(98),p-side+Up(98),Rubine,Rose,n);
        b.Face(p+Up(170),p+side+Up(98),p-side+Up(98),Butter,n);
    }
    b.Tube(Up(1293),Up(1390),216,275,Iron,12);
    b.Link(Up(1372),Up(1413),271,Copper,12);
    b.Tube(Up(1411),Up(1576),271,127,0x8e255c,12);
    b.Tube(Up(1571),Up(1946),127,6,Violet,12);
    for(int j=0;j<6;j++)
    {
        double a=UE_DOUBLE_PI*j/3;
        P p=Ray(a,274,1411),bend=Ray(a,131,1576);
        Strut(b,p,bend,11,Iron);
        Strut(b,bend,Up(1946),9,Rubine);
        b.Tube(p,p+Ray(a,62,229),27,0,Iron,6);
    }
    b.Ball(Up(1897),P(46),Copper,8,5);
    Gem(b,Up(1897),Up(2119),54,Rubine,Rose);
}

void Watch(Batch& b)
{
    Belfry(b);
    // Four hooks turn inward around the glass eye.
    P eye=Up(1240);
    b.Ball(eye,P(150,197,193),0x6e205a,12,6);
    b.Hoop(eye+Forward(114),Forward(1),152,19,Copper,16,5);
    b.Ball(eye+Forward(126),P(36,138,87),0xff9552,10,6);
    b.Ball(eye+Forward(156),P(19,45,74),Rubine,8,6);
    b.Ball(eye+Forward(171),P(13,19,68),Iron,8,5);
    b.Ball(eye+P(184,12,34),P(12),Linen,7,4);
    b.Tube(Up(998),eye,121,63,Iron,8);
    for(int s : {-1,1}) for(int t : {-1,1})
    {
        P p(105*t,164*s,1007),elbow(136*t,247*s,1306),tip(56*t,218*s,1504);
        b.Tube(p,elbow,69,51,Iron,7);
        b.Tube(elbow,tip,55,26,Plum,7);
        b.Tube(tip,tip+P(-46*t,-121*s,103),29,0,Scarlet,6);
        Thorn(b,elbow,Across(s),161);
    }
}

void Curtain(Batch& b,P a,P d,int n)
{
    // Low crenellated walls behind the routes. Each stone course follows
    // the slope of the headlands, and finishes below the turrets.
    P u=(d-a)/n,side=Up(1)^u.GetSafeNormal(),front=side*76;
    for(int k=0;k<n;k++)
    {
        P p=a+u*k,q=p+u;
        for(int s : {-1,1})
        {
            P x=p+front*s,y=q+front*s;
            P bottomX=P(x.X,x.Y,garden::WaterZ-79),bottomY=P(y.X,y.Y,garden::WaterZ-79);
            b.Quad(bottomX,bottomY,y,x,Iron,k%3?Plum:0x4d2156,side*s);
            b.Quad(x+side*s*5-Up(68),y+side*s*5-Up(68),y+side*s*5,x+side*s*5,Violet,Ash,side*s);
            if(k%3==0)
            {
                b.Tube(bottomX,x+Up(82),86,52,Iron,7);
                b.Tube(x+Up(63),x+side*(52*s)+Up(261),56,0,Rubine,6);
            }
            else
            {
                P middle=(x+y)*.5+side*s*6;
                b.Face(x+side*s*6-Up(65),y+side*s*6-Up(65),middle-Up(181),Rubine,side*s);
            }
        }
        b.Quad(p-front,p+front,q+front,q-front,Ash,Violet,Up(1));
        P merlon=p+u*.5;
        b.Box(merlon,P(u.Size2D()*.28,79,62),Iron,Yaw(u.Rotation().Yaw));
        b.Tube(merlon+Up(62),merlon+Up(k%2?145:191),35,0,k%2?Violet:Rubine,6);
    }
}

void Dress(Landscape& land,const garden::Course& course)
{
    WallPanels(land,course,true);
    Batch spire,watch,rose,banner;
    Steeple(spire);
    Watch(watch);
    auto& b=land.far;
    auto tower=[&](const Batch& art,double x,double y,double yaw,double scale)
    {
        P p(x,y,garden::WaterZ);
        b.Add(art,p,Yaw(yaw),scale);
        Ripples(b,p,299*scale,0xee4674);
        return p+Up(578*scale);
    };
    P port=tower(spire,1600,-1260,141,.64);
    P west=tower(watch,2390,-3040,125,1.03);
    P north=tower(spire,5200,-3150,98,1.16);
    P westGate=tower(watch,6530,-1910,102,1.32);
    P westKing=tower(spire,10990,-2490,137,1.75);
    P starboard=tower(watch,1760,1510,217,.84);
    P east=tower(spire,2880,3430,242,1.01);
    P south=tower(watch,6050,3300,251,1.21);
    P eastGate=tower(spire,7010,2100,247,1.11);
    P eastKing=tower(watch,11480,2450,222,2.11);
    Curtain(b,port,west,11);
    Curtain(b,west,north,16);
    Curtain(b,north,westGate,11);
    Curtain(b,westGate,westKing,26);
    Curtain(b,starboard,east,12);
    Curtain(b,east,south,18);
    Curtain(b,south,eastGate,9);
    Curtain(b,eastGate,eastKing,22);
    // The throne itself occupies the space between the last two spires.
    tower(watch,-1810,-728,28,1.09);
    tower(spire,-1500,941,-39,.88);

    // Dark rosettes are kept low on the lawn. Sharp silhouettes belong to
    // the castle outside the course, away from the actual spike hazards.
    rose.Tube(P(0),Up(31),56,42,Iron,9);
    rose.Link(Up(24),Up(36),52,Copper,9);
    rose.Tube(Up(36),Up(45),48,61,Plum,9);
    Shoots(rose,Up(44),64,Iron,Violet);
    for(int i=-1;i<=1;i++)
    {
        P p(4,32*i,i?67:94);
        Strut(rose,Up(38),p,4,Plum);
        Rosette(rose,p,P(.93,.46*i,.49),i?27:39,i?Rubine:Scarlet,i?Rose:Copper,8);
    }
    Edges(land,course,rose,65,{{512,225,210,.92},{-426,-325,18,.97},
        {2484,-383,57,.98},{3264,491,200,.85},{3514,-1834,267,.69},
        {4826,2221,166,.76},{4960,622,114,.82}});
    Batch cloth;
    Banner(cloth);
    banner.Tube(P(0),Up(154),8,5,Iron,7);
    banner.Tube(P(0),Up(29),41,21,Ash,8);
    banner.Link(Up(21),Up(27),31,Copper,8);
    banner.Add(cloth,P(9,0,138),Yaw(0),.33);
    banner.Ball(Up(158),P(11),Copper,8,4);
    Edges(land,course,banner,49,{{-202,461,-37,.92},{3231,-569,127,.81},
        {3360,-2315,47,.73},{4510,2710,235,.8},{4867,-622,131,.9},{5610,622,246,.87}});
}
} // namespace throne
} // namespace orchard::celestial
