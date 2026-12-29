#include "BiomeArt.h"

namespace orchard
{
Palette BiomeColors(int index)
{
    // Each row follows the shader's twelve paint wells. Keep the playable lip
    // bright even in silhouette, and the fog distinct from the middle distance.
    static constexpr Palette colors[] = {
        // Crimson Ciderworks
        {0x92c53d,0xe2eb54,0x993d30,0xe48840,0x306939,0xe5ad32,
         0x199cbe,0xfff2b0,0xffb087,0xffd7a0,0x90499d,0xffe2bb},
        // Coral Cove, Driftwood Docks, Pearlglass Grotto, Anchorfall Fort
        {0xffd475,0xfff3a0,0xba7043,0xf8ac73,0x0f9464,0xadf351,
         0x08d5ca,0xc9ffeb,0x88e7ef,0xadecfa,0x127bde,0xfffef0},
        {0x97d44c,0xffec82,0xb05335,0xf19c51,0x137c79,0x62cc83,
         0x1389bc,0x89fcff,0xf9b494,0xffdf9d,0x4470db,0xffebcc},
        {0x40d6c8,0xb6ffea,0x544181,0xb470dd,0x1c6779,0xe186fa,
         0x115899,0x68fdff,0x926abf,0xdd9ce8,0x201659,0xb6b7fa},
        {0x68baa4,0xd5ed8d,0x56477b,0x9c91c0,0x164f68,0x2abab4,
         0x186795,0xa8ffff,0x85adc6,0xf8c997,0x32458c,0xe2d9e6},
        // Snowcap Slopes, Clockwork Chalet, Aurora Ascent, Glacier Crown
        {0xe3f6ff,0xfffefa,0x6387c6,0x9eeeff,0x1c84a5,0x53ddd6,
         0x3393d7,0xd5fffe,0x91cbec,0xd9f5ff,0x427ee9,0xffffff},
        {0xffeee4,0xfffffc,0x8663a0,0xc3a6dc,0x407c9e,0x7bcfcb,
         0x3c7ab0,0xa4e7ff,0xe5a6c3,0xffdaaf,0x5555b5,0xffede3},
        {0x92e6ee,0xc7fff4,0x3c427f,0x458cd5,0x1d657f,0x51fdd6,
         0x143d75,0x54fdfa,0x4777ab,0x438bc1,0x16195c,0x7f99df},
        {0xc9ecff,0xfafaff,0x52469f,0x77b9ff,0x3566b0,0x7dfaff,
         0x18459c,0x8ceaff,0x9085d1,0xffb8e2,0x3c3895,0xd4cbff},
        // Cactus Caravan, Copper Canyon, Kilnside Crossing, Caldera Crucible
        {0xffbe56,0xffe789,0xb94525,0xff8f39,0x978136,0x64be50,
         0x13a6a3,0xaeffde,0xffc585,0xffe5a9,0x1c8bcd,0xfff3d4},
        {0xf69946,0xffdb62,0x8d3530,0xe7672f,0x8a4f35,0x40bb9e,
         0x267989,0x92f8e2,0xf19469,0xffca83,0x7c56ad,0xffdbad},
        {0xde7952,0xffcd6b,0x713045,0xd74f31,0x733658,0xff9454,
         0xe54a1a,0xffd956,0xe3776b,0xffae76,0x713883,0xffbc99},
        {0x92649b,0xffaf66,0x402645,0xf94822,0x552556,0xff5442,
         0xf43a0e,0xffdb30,0xa94265,0xff774c,0x321952,0xc36279},
        // Breezeflower Bluffs, Zephyr Armada, Thunderhead Circuit, Stormspire
        {0x70dfaa,0xe7ff97,0x6c71c5,0xeea6da,0x168a9c,0xf69bdf,
         0x91d8ff,0xfffbfe,0xb4e1fb,0xffeaf1,0x3378e1,0xfffaff},
        {0x95d995,0xffef96,0xa96788,0xffbd83,0x327e8a,0xf16466,
         0xf4a6a0,0xfff5b9,0xffb491,0xffdfb4,0x5c60cb,0xffebdf},
        {0x64c6dd,0xf5f59a,0x3f4485,0x8f93e3,0x23477f,0x84fff5,
         0x434a94,0x86e7ff,0x6964a8,0xf4aadd,0x2a2167,0xa9a2dd},
        {0x8980d8,0xadebff,0x40235f,0x9661e4,0x38266d,0xf769db,
         0x332768,0x70daff,0x624e9d,0xb175ba,0x160f47,0x8674b8},
        // Moonbell Woods, Lantern Labyrinth, Starlight Steps, The Graft Throne
        {0x218b96,0x63f9bf,0x432c75,0x8b64bd,0x163264,0x38d6ce,
         0x123775,0x63f1ff,0x5650a1,0x9583cc,0x160e48,0x7669b0},
        {0x4aafa2,0xb8eb9b,0x65325b,0xb64f69,0x293566,0xf1779c,
         0x251d5b,0xffbc67,0x9e487f,0xf5848e,0x251343,0xb771ac},
        {0x7483e5,0xb7f8ff,0x352364,0x7870d9,0x262466,0x8cdffc,
         0x151c58,0x6acaff,0x504796,0x8266c9,0x0e0b39,0x6460ac},
        {0x885294,0xff85b4,0x381c42,0x972960,0x301542,0xd62978,
         0x481343,0xff4594,0x752255,0xc03968,0x170924,0x883566}
    };
    return colors[FMath::Clamp(index-3,0,20)];
}

namespace biome
{
// Rings share their angular samples. All bevels, rope and teeth end below
// the collision plane. The painted inlays are flush, with a tiny recess
// under them to prevent coplanar faces on distant pads.
struct Pad
{
    Batch& b;
    double radius;
    int sides;

    void Band(double z, double r, double nextZ, double nextR, Color bottom, Color top,
              Paper paper=Paper::Plain) const
    {
        for(int i=0;i<sides;i++)
        {
            const P a=Ray(i*UE_DOUBLE_TWO_PI/sides), d=Ray((i+1)*UE_DOUBLE_TWO_PI/sides);
            b.Quad(a*(radius*r)+Up(z),d*(radius*r)+Up(z),d*(radius*nextR)+Up(nextZ),
                   a*(radius*nextR)+Up(nextZ),bottom,top,a+d,uint8(paper));
        }
    }

    void Cap(double r, double z, Color center, Color rim, Paper paper=Paper::Plain) const
    {
        const int start=b.Vertex(Up(z),Up(1),center,uint8(paper));
        for(int i=0;i<sides;i++) b.Vertex(Ray(i*UE_DOUBLE_TWO_PI/sides,radius*r,z),Up(1),rim,uint8(paper));
        for(int i=0;i<sides;i++) b.Triangle(start,start+1+i,start+1+(i+1)%sides);
    }

    void Ring(double inside,double outside,Color inner,Color outer) const
    {
        for(int i=0;i<sides;i++)
        {
            const P a=Ray(i*UE_DOUBLE_TWO_PI/sides,radius), d=Ray((i+1)*UE_DOUBLE_TWO_PI/sides,radius);
            b.Quad(a*inside,d*inside,d*outside,a*outside,inner,outer,Up(1));
        }
    }
};

static void Stroke(Batch& b,P a,P d,double width,Color col)
{
    const P side=(Up(1)^(d-a)).GetSafeNormal()*width;
    b.Quad(a-side,a+side,d+side,d-side,col,col,Up(1));
}

static void Floe(const Pad& pad,double depth)
{
    Batch& b=pad.b;
    const double r=pad.radius;
    pad.Band(-depth,.73,-depth*.65,.92,0x2777c3,0x38d3ed);
    pad.Band(-depth*.65,.92,-12,1,0x2eb6dc,0xa4fbff);
    pad.Band(-12,1,0,.94,0x85eefe,0xeaffff);
    b.Disc(Up(-depth),Up(-1),r*.73,0x377fc3,pad.sides);
    pad.Ring(.865,.94,0x80e3fc,0xffffff);
    pad.Cap(.868,-.38,0x57e5fc,0x68c8fe);
    for(int j=0;j<6;j++)
    {
        const double a=j*UE_DOUBLE_PI/3+.18;
        P radial=Ray(a,r), tangent=Ray(a+UE_DOUBLE_HALF_PI,r);
        Stroke(b,radial*.03,radial*.77,r*.02,0xeaffff);
        for(int s : {-1,1})
        {
            Stroke(b,radial*.44,radial*.60+tangent*(s*.16),r*.017,0xf4ffff);
            b.Face(radial*.07,radial*.33+tangent*(s*.13),radial*.21,0xaffdff,Up(1));
        }
        b.Face(radial*.81+tangent*.099,radial*.46+tangent*.23,radial*.37+tangent*.31,0x8af5ff,Up(1));
        if(j%2==0) b.Tube(Ray(a,r*.77,-depth*.63),Ray(a,r*.72,-depth*1.42),
                           r*.085,0,0x73e9fb,5,false);
    }
    b.Disc(P(0),Up(1),r*.12,0xeaffff,6);
}

static void Basalt(const Pad& pad,double depth)
{
    Batch& b=pad.b;
    const double r=pad.radius;
    pad.Band(-depth,.69,-depth*.75,.88,0x301e4a,0x623552);
    pad.Band(-depth*.75,.88,-depth*.48,.94,0xff4411,0xffdb38);
    pad.Band(-depth*.48,.94,-13,1,0x401d3c,0x562e4c);
    pad.Band(-13,1,0,.91,0x8e4161,0xe27758);
    b.Disc(Up(-depth),Up(-1),r*.69,0x331d3e,pad.sides);
    pad.Ring(.84,.91,0xb0545d,0xffb45c);
    pad.Cap(.845,-.39,0x41264b,0x402638);
    for(int j=0;j<7;j++)
    {
        const double a=j*UE_DOUBLE_PI/3;
        const P center=j?Ray(a,r*.494):P(0);
        const Color stone=j==0?0xa5768c:j%2?0x805476:0x885775;
        for(int k=0;k<6;k++)
        {
            double turn=(k+.5)*UE_DOUBLE_PI/3;
            const P u=Ray(turn,r*.263), v=Ray(turn+UE_DOUBLE_PI/3,r*.263);
            b.Face(center,center+u,center+v,k==1?Blend(stone,0xffecce,.12):stone,Up(1));
        }
        if(j)
        {
            b.Face(Ray(a-.16,r*.802),Ray(a+.16,r*.802),Ray(a,r*.745),0xffc960,Up(1));
            b.Ball(Ray(a+.27,r*.824,-depth*.63),P(r*.126,r*.132,depth*.31),0x432448,6,4,FRotator::ZeroRotator,true);
        }
    }
}

static void Cog(const Pad& pad,double depth,int index)
{
    Batch& b=pad.b;
    const double r=pad.radius;
    const Color brass=index>=18?0x6de6f8:0xffc038;
    const Color brassShade=index>=18?0x4663a1:0xb55324;
    pad.Band(-depth,.71,-depth*.71,.875,0x492338,brassShade);
    pad.Band(-depth*.71,.875,-9,.875,0x542640,brassShade);
    pad.Band(-9,.875,0,.834,brassShade,brass);
    b.Disc(Up(-depth),Up(-1),r*.71,0x36253e,pad.sides);
    pad.Ring(.708,.834,brass,0xfff4af);
    pad.Cap(.711,-.42,0x163556,0x23617c);
    for(int i=0;i<12;i++)
    {
        const double a=i*UE_DOUBLE_PI/6;
        const FRotator turn(0,i*30.,0);
        b.Box(Ray(a,r*.918,-depth*.416),P(r*.078,r*.113,depth*.298),i%2?brass:Blend(brass,0xffffff,.19),turn);
        if(i%2==0)
        {
            P u=Ray(a,r), t=Ray(a+UE_DOUBLE_HALF_PI,r);
            b.Quad(u*.22-t*.079,u*.22+t*.079,u*.694+t*.109,u*.694-t*.109,brassShade,brass,Up(1));
        }
        else b.Disc(Ray(a,r*.585),Up(1),r*.053,0xadeeff,8);
    }
    b.Disc(Up(-.19),Up(1),r*.275,brass,12);
    b.Disc(P(0),Up(1),r*.18,0x64334b,6);
    b.Disc(Up(-depth-.01),Up(-1),r*.40,brassShade,12);
}

static void Lashings(const Pad& pad,double depth)
{
    Batch& b=pad.b;
    const double r=pad.radius;
    // Boards run along X. Splitting each strip into chords preserves the
    // rounded ends of even the two short outer boards.
    const double plank=depth*.45;
    for(int i=0;i<9;i++)
    {
        const Color wood=i%3==0?0xf69843:i%3==1?0xffbf63:0xffad55;
        const double y=(i-4)*2./9;
        for(int k=0;k<4;k++)
        {
            const double lo=y+(k-2)*.054, hi=y+(k-1)*.054;
            const double x0=r*FMath::Sqrt(1.-lo*lo), x1=r*FMath::Sqrt(1.-hi*hi);
            P a(-x0,lo*r,0), d(x0,lo*r,0), e(x1,hi*r,0), f(-x1,hi*r,0);
            if(k==1 || k==2)
            {
                // Inset the iron pegs into the board's actual triangulation.
                // Both halves taper towards the outer edge of the peg.
                double end=FMath::Abs(y)+.054;
                P u(r*(FMath::Sqrt(1.-end*end)-.082),0,0);
                P v(r*(k==1?.009:.023),0,0),w(r*(k==1?.023:.009),0,0);
                P lower(0,lo*r,0), upper(0,hi*r,0);
                b.Quad(a,lower-u-v,upper-u-w,f,wood,wood,Up(1),uint8(Paper::Dirt));
                b.Quad(lower-u-v,lower-u+v,upper-u+w,upper-u-w,0x524054,0x673f43,Up(1));
                b.Quad(lower-u+v,lower+u-v,upper+u-w,upper-u+w,wood,wood,Up(1),uint8(Paper::Dirt));
                b.Quad(lower+u-v,lower+u+v,upper+u+w,upper+u-w,0x524054,0x673f43,Up(1));
                b.Quad(lower+u+v,d,e,upper+u+w,wood,wood,Up(1),uint8(Paper::Dirt));
            }
            else b.Quad(a,d,e,f,k==0?Blend(wood,0x9c4827,.31):wood,k==3?Blend(wood,0xffedaf,.24):wood,
                        Up(1),uint8(Paper::Dirt));
            b.Quad(a-Up(plank),f-Up(plank),f,a,0x763a2a,wood,a+f);
            b.Quad(d-Up(plank),e-Up(plank),e,d,0x763a2a,wood,d+e);
            if(k==0) b.Quad(a-Up(plank),d-Up(plank),d,a,0x512c39,0xb06131,P(0,-1,0));
            if(k==3) b.Quad(f-Up(plank),e-Up(plank),e,f,0x512c39,0xb06131,P(0,1,0));
        }
    }
    b.Tube(Up(-depth*.82),Up(-plank),r*.86,r*.97,0x783830,24);
    for(int s : {-1,1})
    {
        b.Link(P(-.73*r,s*r*.51,-depth*.76),P(.73*r,s*r*.51,-depth*.76),depth*.23,0x894129);
        for(int j : {-1,1}) for(double t : {.56,.64})
        {
            const double x=s*r*t, y=j*r*FMath::Sqrt(1.-t*t);
            b.Link(P(x,y,-depth*.61),P(x,y,-5.5),5.3,0xffdb84,6);
            b.Link(P(x,y,-depth*.61),P(x*.94,y*.69,-depth*.80),5.3,0xffdb84,6);
        }
    }
    for(double z : {.34,.53}) b.Hoop(Up(-depth*z),Up(1),r*.998,5.8,0xffde90,24,4);
}

static void Asterism(const Pad& pad,double depth,int index)
{
    Batch& b=pad.b;
    const double r=pad.radius;
    Color glow=index==23?0xff91e2:0x81ffff;
    pad.Band(-depth,.54,-depth*.73,.84,0x4928a6,0x8377fc);
    pad.Band(-depth*.73,.84,-depth*.44,.97,glow,0x4276db);
    pad.Band(-depth*.44,.97,-8,1,0x7643bf,0xb5b2ff);
    pad.Band(-8,1,0,.954,glow,0xfffffc);
    b.Disc(Up(-depth),Up(-1),r*.54,0x97aaff,pad.sides);
    pad.Ring(.898,.954,0x8b87ff,glow);
    pad.Cap(.905,-.52,0x573da1,0x204f9d);
    // A five-star branching chart, offset from the centre pickup.
    const P stars[]={P(-.63,-.11,0),P(-.28,-.42,0),P(.05,-.20,0),P(.34,.24,0),P(.63,-.05,0),P(-.32,.37,0)};
    for(int i=0;i<6;i++)
    {
        P p=stars[i]*r;
        if(i>0) Stroke(b,p-Up(.25),stars[i==5?2:i-1]*r-Up(.25),r*.009,glow);
        double s=(i==3?.155:.087)*r;
        Spark(b,p,P(s,0,0),P(0,s,0),i==3?0xffeda9:0xffffff);
    }
    for(int i=0;i<17;i++) b.Disc(Ray(i*2.4,r*(.71+.034*(i%4))),Up(1),r*(i%3?.012:.021),glow,5);
}

static void Dune(const Pad& pad,double depth)
{
    Batch& b=pad.b;
    const double r=pad.radius;
    const double layers[]={.00,.19,.34,.60,.72,.87,1.};
    const double widths[]={.74,.872,.852,.944,.91,1.,.936};
    const Color strata[]={0xb54529,0xf39d3e,0xc95528,0xffba61,0xde7834,0xffd578};
    for(int i=0;i<6;i++)
    {
        pad.Band(depth*(layers[i]-1),widths[i],depth*(layers[i+1]-1),widths[i+1],
                 strata[i],Blend(strata[i],0xffecad,.37),Paper::Dirt);
    }
    b.Disc(Up(-depth),Up(-1),r*.74,0xc76731,pad.sides);
    pad.Ring(.85,.936,0xffdf87,0xffeda9);
    pad.Cap(.857,-.38,0xffde8c,0xffc363,Paper::Dirt);
    // Wind-scoured bands and the exposed ribs of a spiral fossil.
    for(int j=0;j<3;j++)
    {
        auto ridge=[&](double t)
        {
            return P(t*(.67-.064*j)*r,(.24+j*.15+.065*FMath::Sin(t*4+j*.58))*r,0);
        };
        for(int k=-5;k<5;k++) Stroke(b,ridge(k*.20),ridge((k+1)*.20),r*.014,0xffe699);
    }
    auto curl=[&](double t) { return P(.17,-.27,0)*r+Ray(-.04+t*8.74,(.325-.306*t)*r); };
    auto edge=[&](double t,int s)
    {
        const P normal=(Up(1)^(curl(t+.01)-curl(t-.01))).GetSafeNormal();
        return curl(t)+normal*(s*r*(.041-.035*t));
    };
    for(int i=0;i<32;i++)
    {
        const double a=i/32.,d=(i+1)/32.;
        b.Quad(edge(a,-1),edge(a,1),edge(d,1),edge(d,-1),0xeaa053,0xeaa053,Up(1));
    }
}
} // namespace biome

bool BiomePlatform(Batch& b,const garden::Plot& plot,int index)
{
    using G=garden::Ground;
    const double radius=plot.extent.x, depth=plot.extent.z;
    switch(plot.kind)
    {
    case G::Ice:   biome::Floe({b,radius,24},depth); break;
    case G::Ember: biome::Basalt({b,radius,12},depth); break;
    case G::Gear:  biome::Cog({b,radius,24},depth,index); break;
    case G::Raft:  biome::Lashings({b,radius,32},depth); break;
    case G::Glass: biome::Asterism({b,radius,24},depth,index); break;
    case G::Sand:  biome::Dune({b,radius,14},depth); break;
    default: return false;
    }
    return true;
}
}
