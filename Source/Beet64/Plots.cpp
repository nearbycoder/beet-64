#include "GardenArt.h"
#include "BiomeArt.h"
#include "CastleArt.h"

namespace orchard
{
Palette Colors(int index)
{
    // Grass, lip, soil, stone, leaves, shoots, sea, foam, mist, low/high sky, clouds.
    if(index>=3 && index<garden::Hub) return BiomeColors(index);
    if(index==1) return {0xd4d339,0xffdf48,0xc95e28,0xe59346,0x9d5625,0xff9520,
        0x31b3cd,0xb2ffff,0xffdfb5,0xffebc6,0x5161d7,0xfff5d1};
    if(index==2) return {0x21a98e,0x54de9a,0x654471,0x516294,0x232975,0x9772f3,
        0x14619a,0x5df3fc,0x987ecc,0xc793d7,0x22155b,0xa995e7};
    return {0x56c84c,0x94de50,0xb45c34,0xd68049,0x137d57,0x60cc50,
        0x16bfec,0xadf9fa,0xabe4ff,0xa2e5ff,0x166bec,0xfffdf3};
}

Landscape::Landscape(int course) : ink(Colors(course)), index(course), rng(8464+course*179) {}

namespace
{
struct Border
{
    TArray<P> points;
    explicit Border(const garden::Plot& plot)
    {
        double r=plot.corner;
        int segments = plot.kind==garden::Ground::Hive ? 6 : 24;
        if (r>plot.extent.x-.1 && r>plot.extent.y-.1)
        {
            for(int i=0;i<segments;i++) points.Add(Ray(i*UE_DOUBLE_TWO_PI/segments,r));
            return;
        }
        for (int side=0;side<4;side++)
        {
            double angle=side*UE_DOUBLE_HALF_PI;
            P sign=Ray(angle+UE_DOUBLE_PI*.25);
            P o(sign.X>0?plot.extent.x-r:r-plot.extent.x,sign.Y>0?plot.extent.y-r:r-plot.extent.y,0);
            for (int k=0;k<=6;k++)
            {
                P p=o+Ray(angle+k*UE_DOUBLE_HALF_PI/6,r);
                if (points.IsEmpty() || !points.Last().Equals(p,.01)) points.Add(p);
            }
        }
        if(points.Last().Equals(points[0],.01)) points.Pop();
    }
    void Band(Batch& b, double from, double lo, double to, double hi, Color col, Color cap, Paper tex=Paper::Plain) const
    {
        for(int i=0;i<points.Num();i++)
        {
            P a=points[i], d=points[(i+1)%points.Num()];
            b.Quad(a*lo+Up(from),d*lo+Up(from),d*hi+Up(to),a*hi+Up(to),col,cap,a+d,uint8(tex));
        }
    }
    void Cap(Batch& b,double z,double scale,Color inner,Color edge,Paper tex=Paper::Plain) const
    {
        int o=b.Vertex(Up(z),Up(1),inner,uint8(tex));
        for(P p : points) b.Vertex(p*scale+Up(z),Up(1),edge,uint8(tex));
        for(int i=0;i<points.Num();++i) b.Triangle(o,o+1+i,o+1+(i+1)%points.Num());
    }
};

// Break up the tall faces into uneven layers. Only the buried skirt changes
// shape. The visible landing edge retains the precise game collision contour.
void Strata(Batch& b,const Border& rim,const garden::Plot& plot,const Palette& ink,int region,bool masonry)
{
    const double depth=plot.extent.z;
    const double lip=masonry?31:73;
    const double shore=95.-depth;
    int n=rim.points.Num();
    FRandomStream rnd(429+region*663+FMath::RoundToInt(plot.p.x+plot.p.y*3));
    bool frost=region>=8 && region<12;
    bool fire=region==14 || region==15;
    bool night=region>=18 && region<24;
    Color stone=Blend(ink.rock,frost?0x5596ce:fire?0x582643:night?0x604584:0x827185,masonry?.64:.19);
    Color root=masonry?Blend(stone,0x2a3555,.49):ink.loam;
    Color top=Blend(stone,frost?0xccefff:0xfcd097,masonry?.21:.09);
    int layers=FMath::Clamp(FMath::RoundToInt((depth-lip)/135.),2,13);
    double phase=rnd.FRandRange(0,6.28);
    double cap=masonry?1.:.965;
    auto at=[&](int k,int layer)
    {
        double a=k*UE_DOUBLE_TWO_PI/n;
        double f=double(layer)/layers;
        double erosion=masonry?.034:.071;
        double swell=FMath::Sin(a*5+phase+layer*.82)*FMath::Cos(a*3-phase)*erosion;
        double r=cap-(1.-f)*.103+swell*(1.-f*f);
        double z=FMath::Lerp(-depth,-lip,f)+FMath::Sin(f*UE_DOUBLE_PI)*(15*FMath::Sin(a*2.+phase)+8*FMath::Sin(a*4.+layer));
        return rim.points[k%n]*r+Up(z);
    };
    for(int j=0;j<layers;j++)
    {
        double f=double(j)/layers;
        Color course=Blend(root,stone,.24+.51*f);
        Color vein=Blend(course,ink.rock,.31);
        for(int k=0;k<n;k++)
        {
            P a=at(k,j),d=at(k+1,j),c=at(k+1,j+1),v=at(k,j+1);
            P normal=(a+d).GetSafeNormal2D();
            double size=(a-d).Size();
            double vary=rnd.FRandRange(.0f,.18f);
            Color dull=Blend(course,k%3?0x222349:0xf5ddbc,vary);
            P cut=v+(a-v)*.146,edge=c+(d-c)*.146;
            b.Quad(a,d,edge,cut,dull,Blend(dull,vein,.49),normal,64);
            P ledge=normal*(masonry?4.3:6.8);
            b.Quad(cut,edge,edge+ledge,cut+ledge,root,root,-Up(1));
            b.Quad(cut+ledge,edge+ledge,c,v,vein,Blend(top,course,.41),normal,64);
            int count=FMath::Min(5,FMath::Max(1,FMath::FloorToInt(size/118.)));
            if(size<25 || !masonry) continue;
            for(int t=0;t<count;t++)
            {
                double u=(t+((j%2)? .63:.19))/count;
                P p=FMath::Lerp(a,d,u)+normal*1.6, q=FMath::Lerp(cut,edge,u)+normal*1.65;
                P v2=(a-d).GetSafeNormal()*2.1;
                b.Quad(p-v2,p+v2,q+v2,q-v2,root,root,normal);
            }
        }
    }
    for(int k=0;k<n;k++)
    {
        P a=rim.points[k],d=rim.points[(k+1)%n];
        P normal=(a+d).GetSafeNormal2D(),t=(d-a).GetSafeNormal();
        if((a-d).Size()<25) continue;
        auto coast=[&](P p,double r){return p*.919+normal*r+Up(shore+3.8);};
        double w=rnd.FRandRange(6,21);
        if(k%5!=2)
            b.Quad(coast(a,-5),coast(d,-5),coast(d,w),coast(a,w*.9),ink.surf,Blend(ink.surf,ink.water,.77),Up(1));
        if(k%3==1 && depth>281)
        {
            P p=(a+d)*.4725+Up(shore);
            double r=rnd.FRandRange(21,49);
            b.Ball(p,P(r*.97,r*1.16,r*.85),Blend(stone,ink.water,.36),6,4,FRotator(0,k*21,0),true);
            b.Ball(p+t*(r*1.21),P(r*.51,r*.49,r*.36),top,6,3,FRotator::ZeroRotator,true);
        }
        if(k%3==0 || (masonry && k%2)) continue;
        P p=(a+d)*.498-Up(lip*.91);
        if(frost || fire || night)
        {
            double length=rnd.FRandRange(54,213);
            Color accent=frost?0xcdfaff:fire?0xff7931:0xa681e4;
            b.Tube(p,p-Up(length)+normal*5,21,4,accent,5);
            b.Tube(p+t*22,p-Up(length*.52)+t*22,12,1,Blend(accent,top,.36),5);
        }
        else
        {
            double span=rnd.FRandRange(70,211);
            P last=p;
            for(int j=1;j<=5;j++)
            {
                P q=p-Up(span*j*.2)+t*(9*FMath::Sin(j*1.58+k))+normal*6;
                b.Link(last,q,3.7,ink.leaf,5);
                int side=j%2?1:-1;
                P outer=q+t*side*26+normal*4-Up(7);
                P lower=q+t*side*12+normal*3-Up(32);
                b.Face(q,outer,lower,j%2?ink.tip:ink.leaf,normal,true);
                b.Face(q,lower,q-t*side*5-Up(13),ink.leaf,normal,true);
                last=q;
            }
        }
    }
    if(masonry)
    {
        rim.Band(b,-56,1.009,-33,1.012,Blend(top,root,.5),top);
        rim.Band(b,-33,1.012,-17,.958,stone,Blend(top,0xffecbe,.48));
        rim.Band(b,-17,.958,0,.925,top,0xffe1a4);
        rim.Cap(b,0,.925,Blend(0xffeebe,ink.turf,.22),Blend(0xe1bc95,stone,.33),Paper::Dirt);
        rim.Band(b,-85,1.005,-80,1.005,0xea8c29,0xffda72);
        for(int k=0;k<n;k+=3)
        {
            P p=rim.points[k];
            P dir=p.GetSafeNormal();
            p+=dir*2-Up(71);
            b.Ball(p,P(11),k%2?0xffc22e:ink.tip,6,4);
        }
    }
}
}

// A scallop reliquary on each short face of Pearlglass's two towers.
// Keep the long kick surfaces and the landing rim clear.
static void PearlPanel(Batch& b,double x,double y,int side)
{
    const P normal(side,0,0),across(0,side,0);
    const P anchor=normal*(x+1)-Up(301);
    const double half=y-36;
    auto at=[&](double u,double v,double depth=0.) { return anchor+across*u+Up(v)+normal*depth; };
    b.Box(anchor,P(3,half,241),0x243064);
    b.Box(at(0,0,4),P(2,half-16,223),0x534789);
    b.Box(at(0,0,6),P(2,half-24,215),0x22457e);
    for(int s : {-1,1})
    {
        b.Link(at(s*(half-8),-231,5),at(s*(half-8),231,5),5,0xfad588);
        b.Link(at(-half+8,s*231,5),at(half-8,s*231,5),5,0xffce7a);
        for(int d : {-1,1})
        {
            P gem=at(s*(half-12),d*226,9);
            b.Ball(gem,P(9,14,17),0x50ebdc,6,4);
            b.Link(at(s*(half-13),d*164,10),at(s*(half-72),d*224,10),4,0xe1ac85);
        }
        for(int d=0;d<3;d++)
        {
            double z=184.-d*30;
            b.Ball(at((23.+d*19)*s,z,10),P(6,7,9),0x68e5e8,6,4);
            b.Link(at(0,-185+d*28,9),at(s*(39-d*8),-159+d*28,9),5,0x76ceea);
        }
    }
    // Alternating facets and curved tips turn the fan into a fluted shell.
    const P bottom=at(0,-84,12);
    auto edge=[&](double n,double shrink=0.) {
        double a=n*.234;
        return at((149-shrink)*FMath::Sin(a),-95+(218-shrink)*FMath::Cos(a),15);
    };
    for(int k=-4;k<=4;k++)
    {
        P left=edge(k-.5,10),right=edge(k+.5,10),tip=edge(k)+normal*5;
        b.Face(bottom,left,tip,0xd966a5,normal);
        b.Face(bottom,tip,right,0xffc1b5,normal);
        b.Link(left,tip,3.8,0xffde9d,5);
        b.Link(tip,right,3.8,0xffedaa,5);
        b.Link(bottom,tip,3,0xff9da7,5);
    }
    b.Disc(at(0,-46,24),normal,55,0x4b387c);
    b.Hoop(at(0,-46,26),normal,51,5,0xffc582,24,5);
    b.Ball(at(0,-46,29),P(15,42,42),0xcafcfc,14,9);
    b.Ball(at(-13,-30,42),P(3,9,10),0xfff9dd,8,5);
}

void Landscape::MakePlot(Batch& b,const garden::Plot& plot)
{
    using G=garden::Ground;
    if(index>=3 && index<garden::Hub && BiomePlatform(b,plot,index)) return;
    const double x=plot.extent.x, y=plot.extent.y, h=plot.extent.z;
    Border rim(plot);
    const P o(0);
    switch (plot.kind)
    {
    case G::Floor:
        b.Box(P(0,0,-174),P(x,y,174),0xdab895);
        break;
    case G::Ice: case G::Ember: case G::Gear: case G::Raft: case G::Glass: case G::Sand:
        rim.Band(b,-h,1.,0,1.,ink.loam,ink.rock);
        rim.Cap(b,0,1,ink.rock,ink.edge);
        break;
    case G::Meadow:
    {
        // Stratified earth, scalloped overhangs, then a continuous level lawn.
        Strata(b,rim,plot,ink,index,false);
        rim.Band(b,-73,.964,-45,1.,Blend(ink.leaf,0x2c253b,.3),ink.leaf);
        rim.Band(b,-45,1.,-17,1.01,ink.leaf,ink.turf,Paper::Grass);
        rim.Band(b,-17,1.01,0,.974,ink.turf,ink.edge,Paper::Grass);
        rim.Cap(b,0,.974,Blend(ink.turf,ink.leaf,.07),ink.edge,Paper::Grass);
        for(int i=0;i<rim.points.Num();++i)
        {
            P a=rim.points[i], d=rim.points[(i+1)%rim.points.Num()];
            int count=FMath::Max(1,FMath::RoundToInt((a-d).Size()/76.));
            for (int j=0;j<count;j++)
            {
                P e=a+(d-a)*j/count, f=a+(d-a)*(j+1)/count;
                P midPt=(e+f)*.49;
                b.Face(e*.993-Up(43),f*.993-Up(43),midPt-Up(rng.FRandRange(65,112)),ink.leaf,midPt);
                if(rng.FRand()>.42) b.Ball(midPt*.964-Up(rng.FRandRange(94,135)),P(19,18,10),ink.rock,6,4,FRotator::ZeroRotator,true);
            }
        }
        break;
    }
    case G::Stone:
        Strata(b,rim,plot,ink,index,true);
        break;
    case G::Wall:
    {
        if(index==garden::Hub) { keep::PracticeWall(b,plot); break; }
        if(index==6) for(int side : {-1,1}) PearlPanel(b,x,y,side);
        rim.Band(b,-h,1,-33,1,0x58406f,0x177993,Paper::Dirt);
        rim.Band(b,-33,1,0,.99,0x2acaaa,0xfcd35a);
        rim.Cap(b,0,.99,0xf6ab43,0xffe466);
        for(int s : {-1,1})
        {
            for(int j=-1;j<=1;j++)
            {
                b.Box(P(j*x*.89,s*y,-352),P(22,6,325),0x245677);
                for(int k=0;k<4;k++) b.Box(P(j*x*.89,s*(y+6),-96-169*k),P(17,4,29),0x11bec4);
            }
            for(int j : {-1,1}) for(int k=0;k<3;k++)
            {
                P center(j*x*.46,s*(y+4),-174*k-163);
                for(int d : {-1,1}) b.Link(center+P(0,0,33),center+P(75*d,0,-10),12,0xffde60);
            }
            b.Box(P(0,s*y,-53),P(x-15,7,8),0xff9e19);
            b.Box(P(0,s*y,-649),P(x-19,7,8),0xff9e19);
        }
        break;
    }
    case G::Timber:
        for(int i=0;i<16;i++)
        {
            double a=i*UE_DOUBLE_TWO_PI/16, d=(i+1)*UE_DOUBLE_TWO_PI/16;
            b.Quad(Ray(a,x*.87,-h),Ray(d,x*.87,-h),Ray(d,x,-14),Ray(a,x,-14),
                i%2?0x64393a:0x85413b,i%2?0xb95f34:0xaa4d30,Ray(a),64);
        }
        rim.Band(b,-14,1,0,.95,0xc67437,0xe19a46);
        rim.Cap(b,0,.95,0xf8ca71,0xffdc89,Paper::Dirt);
        for(int j=0;j<3;j++) b.Hoop(o,Up(1),x*(.22+j*.25),2.3,0xdf9b53,20,4);
        for(int j=0;j<12;j++)
        {
            double a=j*UE_DOUBLE_TWO_PI/12+.34;
            double length=.25+.19*FMath::Sin(a*5);
            P p=Ray(a,x*.97,-22), mid=Ray(a+.073,x*(.98-length*.05),-h*length);
            P end=Ray(a-.035,x*(.966-length*.09),-h*(length+.167));
            b.Tube(p,mid,7,10,0x84422e,5,false);
            b.Tube(mid,end,10,0,0x783729,5,false);
            if(j%3==0)
            {
                P knot=Ray(a,x*.935,-h*.393);
                b.Hoop(knot,Ray(a),24,5,0x88432b,10,5);
                b.Ball(knot,P(12,17,19),0x623240,7,4,Ray(a).Rotation());
            }
            for(int k=1;k<4;k++) b.Ball(Ray(a+k*.092,x*.978,-17),P(16,12,8),k==2?ink.tip:ink.leaf,6,3);
        }
        if(index!=garden::Hub && index>=3) for(double height:{-.2*h,-.72*h})
        {
            Color strap=index==3 || index==5 || index==7?0x593a49:ink.rock;
            double radius=x*(1.007+.13*height/h);
            b.Hoop(Up(height),Up(1),radius,11,strap,16,5);
            b.Hoop(Up(height+11),Up(1),radius,3.1,0xffcca4,16,4);
        }
        break;
    case G::Bridge:
    case G::Lift:
    {
        bool lift=plot.kind==G::Lift;
        if(!lift && y>x)
        {
            garden::Plot rotated=plot;
            Swap(rotated.extent.x,rotated.extent.y);
            Batch bridge;
            MakePlot(bridge,rotated);
            b.Add(bridge,o,FRotator(0,90,0));
            break;
        }
        int count=lift?7:10;
        for (int i=0;i<count;i++)
        {
            double step=2*x/count;
            double k=-x+step*(i+.5);
            double width=y-(lift && (i==0 || i==count-1)?21:0);
            b.Box(P(k,0,-10),P(step*.475,width,10), i%2?0xe8994b:0xffb95b);
            for(int s : {-1,1}) b.Disc(P(k,s*(width-22),.7),Up(1),4.7,0x753c33,7);
        }
        for(int s : {-1,1}) b.Box(P(0,s*y*.71,-32),P(x,16,14),0x92402c);
        if (lift)
        {
            rim.Band(b,-66,.85,-21,.99,0x006c89,0x0fbec7);
            rim.Band(b,-56,.88,-43,.94,0xf2951e,0xffde55);
            for(int s : {-1,1})
            {
                b.Face(P(-39,21*s,1),P(39,21*s,1),P(0,63*s,1),0xfff9cb,Up(1));
                b.Box(P(0,s*89,-72),P(117,18,20),0x713855);
            }
        }
        else
        {
            for(int s : {-1,1})
            {
                for(int i=-1;i<=1;i++)
                {
                    b.Link(P(i*(x-20),s*(y-8),-52),P(i*(x-20),s*(y-8),80),11,0xa15525,8);
                    b.Tube(P(i*(x-20),s*(y-8),62),P(i*(x-20),s*(y-8),76),12,12,0xffd260,8);
                }
                for(int j=-1;j<1;j++) for(int i=0;i<6;i++)
                {
                    auto at=[&](double t){return P((j+t)*(x-20),s*(y-8),58-24*FMath::Sin(t*UE_DOUBLE_PI));};
                    b.Link(at(i/6.),at((i+1)/6.),4.4,0xffda8a,6);
                }
            }
        }
        break;
    }
    case G::Spring:
    {
        b.Model(Part::Cap,Up(-55),P(x/43,x/43,1.53),0x9e154b,0xff3d71);
        b.Hoop(Up(-42),Up(1),x*.976,8.8,0xffffdc,16);
        for(int k=0;k<8;k++) b.Ball(Ray(k*UE_DOUBLE_TWO_PI/8,x*.687,-13.2),P(20,20,5),0xfff6d9,10,5);
        b.Disc(Up(.5),Up(1),x*.32,0xffb822,16);
        b.Hoop(Up(1),Up(1),x*.34,3.7,0xfffbd6,16);
        b.Face(P(30,0,1.3),P(-12,24,1.3),P(-12,-24,1.3),0xfff9e7,Up(1));
        break;
    }
    case G::Hive:
        rim.Band(b,-115,.74,-91,.9,0x9d4223,0xea7f0a);
        rim.Band(b,-91,.9,-22,1,0xc25915,0xffaa0a);
        rim.Band(b,-64,.953,-46,.98,0x854027,0x863e18);
        rim.Band(b,-22,1,0,.93,0xffaf22,0xffdc43);
        rim.Cap(b,0,.93,0xffb716,0xffed68);
        for(int j=0;j<7;j++)
        {
            P center=j?Ray(j*UE_DOUBLE_TWO_PI/6,x*.51,2):Up(2);
            b.Hoop(center,Up(1),x*.236,5,0xffe088,6,5);
            b.Disc(center,Up(1),x*.23,0xeb8d18,6);
        }
        break;
    case G::Cloud:
        b.Ball(Up(-47),P(x,y,46),0xd7ecff,16,6);
        for (int i=0;i<11;i++)
            b.Ball(Ray(i*UE_DOUBLE_TWO_PI/11)*P(x*.79,y*.79,0)-Up(46),P(61,56,48),i%2?0xfff8fd:0xe4f6ff,8,5);
        rim.Cap(b,0,.87,0xfff7de,0xfffeef);
        break;
    case G::Lily:
        rim.Band(b,-34,.87,-10,1,0x104c77,0x0f987e);
        rim.Band(b,-10,1,0,.95,0x3ccba3,0x85f0bd);
        rim.Cap(b,0,.95,0x39d8ab,0x13a887,Paper::Grass);
        for (int i=0;i<10;i++)
        {
            double a=i*UE_DOUBLE_TWO_PI/10;
            b.Tube(Up(1),Ray(a,x*.85,1),4.4,.9,0x8ceabc,5);
        }
        Petals(b,P(-.38*x,.65*y,9),Up(1),35,0xff82d7,0xffde70);
        break;
    }
}
}
