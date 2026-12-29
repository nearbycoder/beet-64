#include "CastleArt.h"
#include "Castle.h"

namespace orchard::keep
{
namespace inside
{
constexpr double Floor=107;
void Tile(Batch& m,double x0,double x1,double halfWidth,double z,Color a,Color b)
{
    int n=FMath::RoundToInt((x1-x0)/181.),w=FMath::RoundToInt(halfWidth/181.);
    double step=(x1-x0)/n,span=halfWidth/w;
    for(int j=0;j<n;j++) for(int k=-w;k<w;k++)
    {
        double x=x0+j*step,y=k*span;
        Color c=(j+k)%2==0?a:b;
        m.Quad(P(x+1,y+1,z),P(x+step-1,y+1,z),P(x+step-1,y+span-1,z),P(x+1,y+span-1,z),c,c,Up(1));
    }
}

void Runner(Batch& m,double lo,double hi,double w,double z,Color cloth)
{
    double length=(hi-lo)*.5;
    P origin((lo+hi)*.5,0,z);
    m.Box(origin,P(length,w,.26),Blend(cloth,Plum,.46));
    m.Box(origin+Up(.32),P(length,w-13,.32),cloth);
    for(int s:{-1,1})
    {
        for(double delta:{9.,29.}) m.Box(origin+P(0,s*(w-delta),.67),P(length,delta==9?6.:2.,.22),Honey);
        for(double x=lo+74;x<hi;x+=147)
        {
            P p(x,(w-43)*s,z+1.1);
            Spark(m,p,P(19,0,0),P(0,11,0),Blend(Honey,cloth,.26));
        }
    }
}

void Pendant(Batch& m,Batch& glass,P at,double r,Color dye)
{
    P c=at-Up(r*2.76);
    m.Link(c,at,8,Plum);
    m.Hoop(c,Up(1),r,r*.055,Gold,26);
    m.Hoop(c+Up(r*.51),Up(1),r*.71,r*.042,Warm,20);
    for(int j=0;j<10;j++)
    {
        double t=j*UE_DOUBLE_TWO_PI/10;
        P pt=c+Ray(t,r);
        if(j%2==0) m.Link(pt,c+Up(r*1.63),5.8,Gold,6);
        m.Link(pt-Up(26),pt+Up(35),13,Gold,8);
        glass.Ball(pt+Up(66),P(21,21,46),0xffed98,7,5);
        m.Tube(pt-Up(19),pt-Up(92),19,0,Honey,6);
    }
    m.Tube(c+Up(56),c-Up(r*.34),r*.53,r*.32,dye,12);
    glass.Ball(c-Up(r*.33),P(59,59,86),0xffcd58,9,5);
}

void Column(Batch& m,Batch& shade,P foot,double r,double h,Color dye)
{
    shade.Shade(foot+Up(2.7),r*2.3,r*2.3,130);
    m.Box(foot+Up(34),P(r*1.23,r*1.23,34),Warm);
    m.Box(foot+Up(75),P(r*1.27,r*1.27,17),Stone);
    m.Tube(foot+Up(90),foot+Up(h),r*.9,r*.72,Ivory,12);
    for(int j=0;j<8;j++)
    {
        double a=j*UE_DOUBLE_TWO_PI/8;
        m.Tube(foot+Ray(a,.78*r,137),foot+Ray(a,.65*r,h-141),r*.139,r*.112,Stone,5);
    }
    for(double z:{109.,155.,h-147,h-79,h-29})
    {
        double w=z==155||z==h-147?r:r*1.17;
        m.Link(foot+Up(z-19),foot+Up(z+18),w,z==h-79?dye:Gold,12);
        m.Link(foot+Up(z+19),foot+Up(z+26),w+4,Honey,12);
    }
}

void Pennant(Batch& m,P p,double w,double h,Color dye)
{
    m.Link(p-P(0,w+46,0),p+P(0,w+46,0),12,Gold,7);
    for(int s:{-1,1}) m.Ball(p+P(0,s*(w+49),0),P(21),Honey,7,4);
    for(int k=0;k<9;k++)
    {
        auto pt=[&](int i,bool top){
            double u=(i-4.5)/4.5;
            return p+P(13*FMath::Sin(i*2.46),w*u,top?-5:-h+w*.62*FMath::Abs(u));};
        Color c=Blend(dye,Navy,k%2*.146);
        m.Quad(pt(k,false),pt(k+1,false),pt(k+1,true),pt(k,true),c,Blend(c,Ivory,.13),P(1,0,0));
        m.Link(pt(k,false),pt(k+1,false),7,Honey,6);
    }
    for(int j=0;j<3;j++)
    {
        P center=p+P(22,0,-158-j*93.);
        Spark(m,center,P(0,57-j*11,0),Up(59-j*9),Honey);
    }
}

void Topiary(Batch& m,Batch& shade,P p,double size)
{
    shade.Shade(p+Up(3),94*size,94*size,120);
    m.Model(Part::Pot,p,P(1.71*size),0x854337,0xe07049);
    m.Link(p+Up(68*size),p+Up(163*size),13*size,Warm,7);
    for(int j=0;j<3;j++)
    {
        double r=(87-j*15)*size;
        P c=p+Up((174+j*89)*size);
        m.Ball(c,P(r,r,r*.99),j==0?0x147654:j==1?0x1ea45b:0x75c43b,9,5,FRotator::ZeroRotator,true);
        for(int k=0;k<6;k++) m.Ball(c+Ray(k*2.34,r*.91,r*.31*FMath::Sin(k*2.)),P(9*size),j==0?Rosy:Honey,6,4);
    }
}
}

void Hall(Batch& m,Batch& light,Batch& shade)
{
    using namespace inside;
    using namespace garden;
    const double z=HallHeight, length=(HallEnd-GateX)*.5;
    Tile(m,GateX,HallEnd,HallHalf,z+.73,0xffebcf,0xf1cea7);
    Runner(m,GateX,HallEnd-395,216,z+1.38,Rosy);
    // A barrel vault in indigo with stone ribs and a sky of gilt stars.
    P seat(GateX,0,1010);
    for(int j=0;j<28;j++)
    {
        auto pt=[&](int i,int end){
            double a=UE_DOUBLE_PI*i/28;
            return seat+P(end*2*length,1546*FMath::Cos(a),1546*FMath::Sin(a));
        };
        Color c=j%2?0x35478f:0x3c509a;
        m.Quad(pt(j,0),pt(j,1),pt(j+1,1),pt(j+1,0),c,c,seat-pt(j,0));
        if(j<3 || j>25) continue;
        for(int k=0;k<13;++k)
        {
            double a=UE_DOUBLE_PI*(j+.5)/28;
            P center=seat+P(230+k*772+(j%2)*280,1522*FMath::Cos(a),1522*FMath::Sin(a));
            Spark(light,center,P(16,0,0),P(0,-28*FMath::Sin(a),28*FMath::Cos(a)),Honey);
        }
    }
    for(int j=0;j<3;j++)
    {
        double x=WingX(j*2);
        for(int s:{-1,1})
            Arch(m,P(x+1325*s,0,1010),1350,174,97,Ivory,Stone,25);
        Pendant(m,light,P(x,0,2537),306,Wine);
        Roundel(m,P(x,0,z+4.35),349,Wine);
        shade.Shade(P(x,0,z+4.1),466,466,81);
    }
    // Back wall, rose window and tall tapestry.
    m.Box(P(HallEnd,0,1350),P(62,4430,1370),Stone);
    m.Box(P(HallEnd-63,0,991),P(31,1280,994),0xa45f70);
    Batch rose,rich;
    Glass(rose,Up(1201),630,0x7953b2);
    Crest(rich,Up(360),232,Wine);
    for(int s:{-1,1})
    {
        Pennant(rich,P(17,s*896,1435),161,1040,Wine);
        Column(rich,shade,P(22,s*1198,0),141,1510,Teal);
    }
    m.Add(rich,P(HallEnd-113,0,z),FRotator(0,180,0));
    light.Add(rose,P(HallEnd-113,0,z),FRotator(0,180,0));
    m.Box(P(GateX+14,0,2115),P(58,1580,520),Stone);
}

void Gallery(Batch& rock,Batch& glass,Batch& shadow,int wing)
{
    using namespace inside;
    using namespace garden;
    Batch m,light,shade;
    Color dye=Heraldry(wing),dark=Blend(dye,Plum,.46);
    Color plaster=Blend(dye,Ivory,.79),panel=Blend(dye,0x56436c,.42);
    double s=Side(wing),x=WingX(wing);
    P placement=Vec(Door(wing));
    FRotator turn(0,-90*s,0);
    // Coordinates here are relative to the door, looking into the hall.
    for(int j:{-1,1})
    {
        double f=j;
        double span=(s*f<0 && wing<2)?x-GateX:(s*f>0 && wing>=4)?HallEnd-x:1640.;
        m.Box(P(0,f*(span+DoorHalf)*.5,833),P(62,(span-DoorHalf)*.5,847),plaster);
        for(double z:{36.,212.,755.,874.})
        {
            P p(0,f*(span+DoorHalf)*.5,z);
            double w=(span-DoorHalf)*.5;
            m.Box(p,P(78,w,27),z==212||z==874?Gold:Warm);
            m.Box(p+Up(25),P(83,w,6),Honey);
        }
        for(int k=0;k<6;k++)
        {
            P p(69,f*(595+193*k),119);
            m.Box(p,P(12,94,82),panel);
            m.Box(p+P(14,0,0),P(4,77,61),dark);
            m.Box(p+P(22,0,0),P(5,21,21),Gold,FRotator(0,0,45));
        }
        Column(m,shade,P(112,f*484,0),83,808,dye);
        Column(m,shade,P(216,f*1325,0),119,1001,dye);
        Pennant(m,P(115,854*f,786),159,502,dye);
        Topiary(m,shade,P(181,f*1122,0),.98);
        Glass(light,P(72,916*f,1215),282,dye);
        for(double z:{71.,489.})
        {
            P p(133,347*f,z);
            m.Box(p,P(37,46,26),Honey);
            m.Box(p-Up(18),P(41,51,12),Warm);
        }
        // The room's two side walls share a collision seam where bays meet.
        if((s*f>0 && wing<4) || (s*f<0 && wing>1))
        {
            m.Box(P(-1425,f*1595,711),P(1425,9,726),plaster);
            for(int h:{26,181,701,1135})
                m.Box(P(-1425,f*1576,h),P(1425,14,15),h==181?Gold:panel);
        }
        for(int a:{-1,1}) Column(m,shade,P(-1400+a*928,f*1451,0),74,1120,dye);
        for(int k=0;k<3;k++)
        {
            Batch window;
            Glass(window,P(0),153,dye);
            light.Add(window,P(-525-k*897,f*1552,907),FRotator(0,-f*90,0));
        }
        Topiary(m,shade,P(-2444,1318*f,0),1.11);
        Topiary(m,shade,P(-493,1216*f,0),.96);
    }
    m.Box(P(0,0,1107),P(62,DoorHalf,499),plaster);
    m.Box(P(0,0,626),P(102,404,29),Gold);
    Arch(m,P(44,0,618),350,83,74,Stone,Ivory,17);
    Arch(m,P(52,0,618),331,21,78,Honey,Gold,17);
    m.Box(P(84,0,755),P(22,319,106),dark);
    Crest(m,P(130,0,744),158,dye);
    for(int i=0;i<wing+1;i++)
    {
        double y=(i-wing*.5)*47;
        Spark(light,P(145,y,1005),P(0,15,0),Up(25),Honey);
    }
    // Vaulted gallery, stained-glass oculus and four recessed picture bays.
    m.Box(P(-2850,0,679),P(58,1610,694),plaster);
    m.Box(P(-1418,0,1260),P(1450,1810,24),dark);
    Tile(m,-2791,-62,1588,.88,plaster,Blend(dye,Ivory,.91));
    for(double z:{41.,204.,708.,1117.}) m.Box(P(-2785,0,z),P(18,1588,19),z==204?Gold:panel);
    for(int j=-2;j<=2;j++) Glass(light,P(-2780,j*581,906),150,dye);
    for(int j=-1;j<=1;j++)
    {
        P p(-2691,1231*j,0);
        Column(m,shade,p,82,1149,dye);
    }
    Pendant(m,light,P(-1440,0,1294),153,dye);
    Runner(m,-2635,1313,171,1.6,dye);
    Batch cross;
    Runner(cross,-1441,1441,171,1.48,dye);
    m.Add(cross,P(-1420,0,0),FRotator(0,90,0));
    Roundel(m,P(-1420,0,4.5),441,dark);
    Roundel(m,P(0,0,3.8),222,dark);
    Exhibits(m,light,wing);
    rock.Add(m,placement,turn);
    glass.Add(light,placement,turn);
    shadow.Add(shade,placement,turn);
}
}
