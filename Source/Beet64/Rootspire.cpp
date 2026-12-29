#include "CastleArt.h"
#include "Castle.h"

namespace orchard::keep
{
namespace facade
{
void Flag(Batch& m,P at,double scale,Color cloth)
{
    m.Tube(at,at+Up(290*scale),7*scale,5*scale,Gold,8);
    m.Ball(at+Up(289*scale),P(13*scale),Honey,8,5);
    for(int j=0;j<7;j++)
    {
        auto edge=[&](double t,int side){
            return at+P(23*FMath::Sin(t*8),-234*t,218+side*(55-16*t)+20*FMath::Sin(6*t))*scale;
        };
        double a=j/7., b=(j+1)/7.;
        for(int s:{-1,1}) m.Quad(edge(a,-1),edge(a,1),edge(b,1),edge(b,-1),Wine,cloth,P(s,0,0));
        m.Link(edge(a,1),edge(b,1),4*scale,Honey,5);
    }
}

void Spire(Batch& m,Batch& glass,P foot,double radius,double h,Color roof,bool flag)
{
    int n=16;
    P cap=foot+Up(h);
    m.Tube(foot,cap,radius,radius*.91,Ivory,n);
    m.Tube(foot,foot+Up(h*.26),radius*1.15,radius,Stone,n);
    for(double band:{.24,.29,.54,.88,.91,.98})
    {
        P p=foot+Up(band*h);
        double r=radius*(1.08-band*.09+(band>.86?.12:0));
        m.Tube(p-Up(23),p,r*.98,r,Warm,n);
        m.Link(p,p+Up(25),r,band==.29||band==.91?Gold:Stone,n);
    }
    for(int j=0;j<10;j++)
    {
        P u=Ray(j*UE_DOUBLE_TWO_PI/10);
        P p=foot+Up(h*.726)+u*(radius*.929);
        FRotator turn=u.Rotation();
        m.Box(p,P(17,radius*.162,radius*.36),Warm,turn);
        glass.Box(p+u*15,P(12,radius*.125,radius*.313),0x334581,turn);
        m.Ball(p+Up(radius*.355),P(18,radius*.163,radius*.17),Warm,10,5,turn);
        glass.Ball(p+Up(radius*.315)+u*17,P(12,radius*.124,radius*.15),0x39c5da,9,5,turn);
        m.Box(p+u*31,P(3,5,radius*.322),Honey,turn);
        m.Box(p+u*31+Up(radius*.104),P(4,radius*.127,5),Gold,turn);
        m.Box(p-Up(radius*.355),P(29,radius*.214,12),Gold,turn);
        m.Box(cap+u*radius*.99-Up(114),P(32,radius*.12,81),Stone,turn);
    }
    m.Tube(cap-Up(61),cap,radius*1.09,radius*1.31,Plum,n);
    m.Link(cap,cap+Up(25),radius*1.33,Gold,n);
    double height=radius*2.53;
    for(int j=0;j<5;j++)
    {
        double a=j*.2,b=(j+1)*.2;
        double r1=radius*(1.3*FMath::Pow(1-a,1.36)+.06);
        double r2=radius*(1.3*FMath::Pow(1-b,1.36)+.02);
        P p=cap+Up(height*a+24),q=cap+Up(height*b+24);
        m.Tube(p,q,r1,r2,Blend(roof,0x76eee2,.074*j),16);
        m.Tube(p,p+Up(21),r1+7,r1-2,j==4?Gold:Blend(roof,Navy,.34),16);
    }
    P peak=cap+Up(height+33);
    m.Ball(peak,P(41),Honey,11,6);
    if(flag) Flag(m,peak,radius/315.,Rosy);
}

void Window(Batch& stone,Batch& glow,P p,double radius)
{
    Batch frame,light;
    Arch(frame,Up(357),radius,46,41,Warm,Stone,13);
    light.Box(Up(179),P(12,radius,179),Navy);
    for(int j:{-1,1})
    {
        frame.Box(P(0,(radius+23)*j,178),P(41,23,179),Stone);
        frame.Box(P(26,j*radius*.4,182),P(9,8,179),Gold);
        light.Box(P(16,j*radius*.67,187),P(4,radius*.225,168),Teal);
    }
    frame.Box(Up(3),P(57,radius+77,24),Gold);
    Glass(light,P(25,0,356),radius,Teal);
    stone.Add(frame,p,FRotator(0,180,0));
    glow.Add(light,p,FRotator(0,180,0));
}
}

void Exterior(Batch& stone,Batch& glow)
{
    using namespace garden;
    using namespace facade;
    double front=GateX-62;
    for(int sign:{-1,1})
    {
        double s=sign;
        stone.Box(P(GateX,s*2490,502),P(62,1980,842),Ivory);
        for(int j=0;j<6;j++)
        {
            double z=134+j*175;
            for(int k=0;k<9;k++)
            {
                double y=(k*353+1170+(j%2)*176)*s;
                if(FMath::Abs(y)>4120) continue;
                if((j*4+k)%3==0) stone.Box(P(front-2,y,z),P(3,171,82),Blend(Ivory,Stone,.46));
            }
        }
        for(int z:{140,387,1174,1317})
        {
            stone.Box(P(front,s*2583,z),P(39,1879,23),z==387?Gold:Stone);
            stone.Box(P(front,s*2583,z-26),P(31,1879,7),Warm);
        }
        for(int j=0;j<12;j++)
        {
            double y=s*(1183+j*245);
            stone.Box(P(GateX,y,1411),P(104,79,87),Ivory);
            stone.Box(P(GateX,y,1498),P(115,94,16),Stone);
        }
        for(int k=0;k<3;k++) Window(stone,glow,P(front-16,s*(1620+k*868),549),186);
        Spire(stone,glow,P(GateX-192,s*930,-305),321,1940,Teal,true);
        Spire(stone,glow,P(GateX-213,s*4030,-305),442,2228,0x2862a3,true);
        Spire(stone,glow,P(GateX+1024,s*2330,1341),404,982,0x285a9d,true);
        Spire(stone,glow,P(GateX+3263,s*1190,2508),454,686,Teal,true);

        // A low parapet follows the stair treads.
        for(int j=0;j<8;j++)
        {
            P p(GateX-8*84+42+j*84,s*687,j*12+25);
            stone.Box(p-Up(83),P(42,28,183),Stone);
            stone.Box(p+Up(102),P(43,38,12),Gold);
            if(j%3==0)
            {
                stone.Box(p+Up(69),P(40,41,96),Ivory);
                stone.Box(p+Up(164),P(47,47,13),Gold);
                stone.Ball(p+Up(207),P(39,39,45),Honey,10,6);
            }
            stone.Box(P(p.X,s*224,p.Z-1),P(42,6,2),Honey);
        }
    }
    for(int j=0;j<8;j++)
    {
        P p(GateX-8*84+42+j*84,0,j*12+25);
        stone.Box(p,P(42,213,1.35),Rosy);
        stone.Box(p-P(41,0,6),P(2.2,213,6),Wine);
    }
    // Gate arch. Each stone also fills the wall above the curved opening.
    const P spring(GateX,0,536);
    for(int j=0;j<22;j++)
    {
        double a=j*UE_DOUBLE_PI/22,b=(j+1)*UE_DOUBLE_PI/22;
        P l=spring+P(0,510*FMath::Cos(a),510*FMath::Sin(a));
        P r=spring+P(0,510*FMath::Cos(b),510*FMath::Sin(b));
        for(int s:{-1,1})
        {
            P q(s*62,0,0);
            stone.Quad(l+q,r+q,P(r.X,r.Y,1600)+q,P(l.X,l.Y,1600)+q,Ivory,Ivory,q);
        }
    }
    Arch(stone,spring,491,89,107,Ivory,Stone,21);
    Arch(stone,spring,473,24,113,Gold,Honey,21);
    for(int s:{-1,1})
    {
        P p(GateX,s*534,314);
        stone.Box(p,P(109,48,228),Stone);
        stone.Box(p+P(0,-s*51,0),P(113,11,228),Gold);
        for(int z:{154,524}) stone.Box(P(GateX,s*534,z),P(138,71,34),Ivory);
        for(int j=0;j<4;j++) stone.Box(P(GateX,s*(94+j*183),1649),P(119,59,72),Ivory);
    }
    stone.Box(P(GateX,0,1582),P(134,737,29),Gold);
    Batch insignia;
    Crest(insignia,P(0),239,Wine);
    stone.Add(insignia,P(front-43,0,1334),FRotator(0,180,0));
    // A stepped central keep behind the gate gives the silhouette depth.
    stone.Box(P(GateX+1070,0,2610),P(318,1360,203),Stone);
    stone.Box(P(GateX+1070,0,2814),P(365,1393,46),Gold);
    for(int j=-6;j<=6;j++) stone.Box(P(GateX+877,j*207,2902),P(176,65,76),Ivory);
    for(int j=-2;j<=2;j++) Window(stone,glow,P(GateX+725,j*469,2394),120);
    Spire(stone,glow,P(GateX+2410,0,2558),584,1120,0x0a8291,true);
}
}
