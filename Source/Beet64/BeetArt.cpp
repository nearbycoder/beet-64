#include "GardenArt.h"

namespace orchard
{
static constexpr Color Ink=0x241633, Cream=0xfff6d3, Tangerine=0xff9624;
static const P Front(1,0,0);

void Leaf(Batch& m,P base,P tip,P normal,double width,double arch,Color green,Color lime,bool veins)
{
    P dir=(tip-base).GetSafeNormal();
    P side=(normal^dir).GetSafeNormal();
    P up=(dir^side).GetSafeNormal();
    constexpr double widths[] = {.02,.51,.84,1,.95,.73,.43,.02};
    P spine[8];
    for (int k=0;k<8;k++)
    {
        double t=k/7.;
        spine[k]=base+(tip-base)*t + up*(arch*FMath::Sin(t*UE_DOUBLE_PI));
    }
    for (int sign : {-1,1})
    {
        auto edge = [&](int k)
        {
            return spine[k]+side*(width*widths[k]*sign) - up*(widths[k]*width*(k%2?.31:.19));
        };
        for (int k=0;k<7;k++)
        {
            auto col = [&](int v) { return Blend(green,lime,.05+.78*v/7.+(sign<0?.12:0)); };
            m.Quad(spine[k],edge(k),edge(k+1),spine[k+1],col(k),col(k+1),up);
            m.Quad(spine[k],edge(k),edge(k+1),spine[k+1],Blend(green,lime,.20),col(k),-up);
            if (veins && k>=2 && k<=4)
            {
                P v=up*.48;
                m.Tube(spine[k-1]+v,spine[k]*.25+edge(k)*.75+v,1.1,.25,0xb6e54a,5,false);
            }
        }
    }
    if (veins) for (int k=0;k<7;k++)
    {
        double r=width*.109;
        m.Tube(spine[k],spine[k+1],r*(1-k/7.),r*(1-(k+1)/7.),Blend(0xffb649,0xe5f269,k/6.),6,false);
    }
}

void Petals(Batch& m,P c,P normal,double width,Color col,Color core,int count)
{
    P n=normal.GetSafeNormal(),a,b;
    n.FindBestAxisVectors(a,b);
    for (int i=0;i<count;i++)
    {
        double t=i*UE_DOUBLE_TWO_PI/count;
        P u=a*FMath::Cos(t)+b*FMath::Sin(t);
        double r=width*(i%2?.96:1.);
        m.Ball(c+u*r*.60, P(.46,.29,.25)*r, i%2 ? col : Blend(col,0xffffff,.14),7,4,u.Rotation());
    }
    m.Ball(c+n*width*.1,P(.29,.53,.53)*width,core,12,6,n.Rotation());
}

void Spark(Batch& m,P p,P right,P up,Color c)
{
    const P n=(right^up).GetSafeNormal();
    for (int x : {-1,1}) for (int y : {-1,1})
    {
        P mid=(right*x+up*y)*.21;
        m.Face(p,p+right*x,p+mid,c,n,true);
        m.Face(p,p+mid,p+up*y,c,n,true);
    }
}

void Body(Batch& m,Costume suit)
{
    const bool gold=suit==Costume::Harvest;
    // The base mesh is a Bloodshot lathe, with a tapered root under the scarf.
    m.Model(Part::Bulb,Up(11),P(.975,1.035,1),gold?0xdf5417:0x900d56,gold?0xffe952:0xff285b);
    for (int s : {-1,1})
    {
        // Thin lines on the skin follow the rotation of the beet.
        for (int k=0;k<4;k++)
        {
            double z=48+k*7;
            double r=k==0 ? 38.9 : k==1 ? 40.9 : k==2 ? 41.3 : 40.52;
            double start=1.34+k*.52;
            for (int j=0;j<5;j++)
            {
                double a=start+j*.074;
                auto at=[&](double theta){ return P(r*.975*FMath::Cos(theta),s*r*1.035*FMath::Sin(theta),z+.85*FMath::Sin(9*theta)); };
                m.Link(at(a),at(a+.074),.77, gold ? 0xf29917 : 0xc21650,5);
            }
        }
        // Freckles and a curved patch of blush.
        const P cheek(31.9,23.3*s,51.6);
        m.Ball(cheek,P(2.85,8.1,4.6),gold?0xff8856:0xff6374,10,5,FRotator(-12,s*36,0));
        for (int j=-1;j<=1;j++)
        {
            double a=(.61+j*.111)*s;
            m.Ball(P(38.9*FMath::Cos(a)+1.7,40.6*FMath::Sin(a),51+(j==0?1.:0)),P(1.08),0xffbaa1,6,4);
        }
    }
    // Broad open smile and tongue on the front surface.
    auto lip=[](double t,bool inner)
    {
        double z=(inner?42.:48.2)+(inner?9.:2.8)*t*t;
        double r=36.7+(z-42)*.43;
        return P(r*FMath::Cos(.29*t)+.7,11.6*t,z);
    };
    for(int k=0;k<14;k++)
    {
        double a=k/7.-1, b=(k+1)/7.-1;
        m.Quad(lip(a,true),lip(b,true),lip(b,false),lip(a,false),0x4f1536,Ink,Front);
        m.Link(lip(a,false),lip(b,false),1.12,Ink,6);
        if (k>2 && k<11)
        {
            auto tongue=[&](double t){return lip(t,true)+P(.42,0,0);};
            m.Quad(tongue(a),tongue(b),tongue(b)+P(.8,0,2.55-8*b*b),tongue(a)+P(.8,0,2.55-8*a*a),0xff8992,0xff7392,Front);
        }
    }
    // A knotted neckerchief that remains readable from the chase camera.
    Color blue=gold?0x783ac4:0x007eae, aqua=gold?0xda7aff:0x39e3dc;
    if(suit==Costume::Painter) {blue=0x7222c9; aqua=0xff84ef;}
    m.Hoop(Up(33),Up(1),29.5,5.35,blue,22);
    m.Hoop(Up(35.5),Up(1),31.1,3.65,aqua,22);
    m.Ball(P(-33,0,34),P(7.4,9.3,8),blue);
    for(int s : {-1,1})
    {
        P p(-30,0,34), t(-46,s*16,s<0?17:21);
        m.Face(p,t+P(0,s*6,4),t-P(0,s*4,6),s<0?blue:aqua, -Front,true);
    }
    m.Ball(P(33,0,33),P(3.8,6.8,6.8),Tangerine,12);
    m.Ball(P(35.6,0,33),P(2.4,5.3,5.3),0xffde52,10);
    m.Ball(P(37.8,-1.6,35),P(.6,1.7,1.2),Cream,6,4);
    // The upper shoulder of the root catches two soft highlights.
    m.Ball(P(19,-20,81.2),P(6,3.2,1.7),0xff8c9c,10,5,FRotator(-31,-49,0));
    m.Ball(P(14,-27,80.4),P(2.1,2.1,1.6),0xff9ba5,8,4);
}

void Eyes(Batch& m)
{
    for (int s : {-1,1})
    {
        P center(36.6,s*12.6,0);
        FRotator angle(10,s*17,0);
        P n=angle.Vector();
        m.Ball(center-n*.69,P(5.4,10.7,14.6),0x751238,16,9,angle);
        m.Ball(center,P(5.8,10.2,14.1),0xfff9ea,16,10,angle);
        P pupil=center+n*4.2+P(0,-s*1.72,-.33);
        m.Ball(pupil,P(3.38,6.87,10.37),Ink,16,9,angle);
        m.Ball(pupil+n*2.46+P(0,0,-4.48),P(.95,4.64,3.76),0x563869,12,5,angle);
        m.Ball(pupil+n*3.19+P(.22,1.9,3.59),P(1.02,2.54,3.13),0xffffff,12,6,angle);
        m.Ball(pupil+n*3.14+P(.13,-2.04,-3.94),P(.97,1.12,1.2),0xffedcf,8,5,angle);
    }
}

void Top(Batch& m,int i,Costume suit)
{
    int s=i==1 ? -1 : 1;
    P start(0,s*2.1,0);
    P stem(i==0 ? -5:-1, i==0 ? 0 : s*14,i==0?23:16);
    P tip = i==0 ? P(-21,5,82) : P(-9,s*(i==1 ? 57:52),i==1 ? 47:55);
    P n= i==0 ? P(1,-.07,.2) : P(.85,-s*.38,.67);
    m.Tube(start,stem,4.65,3.55,0xdc3157,8);
    m.Tube(start+Front*2.1,stem+Front*2.,2.75,1.92,0xff8678,6);
    Leaf(m,stem- (stem-start)*.30,tip,n,i==0?21.:16.4,12.,
        i==0?0x13794c:0x006b4d, i==1?0x74ef41:0x9eeb32,true);
    if (i==0 && suit==Costume::Harvest) Petals(m,P(4,0,11),Front,13,0xffec91,0xfc651e);
}

void Boot(Batch& m,int side,Costume suit)
{
    const Color leather=suit==Costume::Harvest?0x9022a5:0x095f99;
    const Color cuff=suit==Costume::Harvest?0xf383e9:0x28bfd9;
    m.Link(P(-2,0,12),P(-3,0,23),6,0x722344,8);
    m.Ball(P(3,0,-4.6),P(19.7,13.7,6.1),0x281934,12);
    m.Ball(P(3,0,-2.64),P(20.1,14.2,6.68),Cream,12);
    m.Ball(P(2.8,0,2.25),P(19.12,13.57,10.83),leather,12);
    m.Ball(P(11.55,0,2),P(10.65,12,8.8),0xffb02f);
    m.Tube(P(-3,0,6),P(-3,0,15),11.3,10.2,leather,10);
    m.Hoop(P(-3,0,13),Up(1),10.5,2.66,cuff,12);
    for(int j=0;j<2;j++) m.Link(P(5+j*4,-7,12.72-j),P(5+j*4,7,12.72-j),1.48,Cream,6);
    m.Disc(P(-3,13.48*side,4.5),P(0,side,0),3.6,cuff,8);
}

void Arm(Batch& m,int side,Costume suit)
{
    P wrist(1,side*15.,-12);
    m.Tube(P(0,0,0),wrist,5.3,4.4,0x8f1e49,9);
    m.Hoop(wrist,wrist.GetSafeNormal(),7.3,2.69,suit==Costume::Harvest?0xff9ce8:0xffab27,10);
    P glove=wrist+P(1,side*5.1,-5.1);
    m.Ball(glove,P(10.4,10.3,11.83),Cream,12,7);
    m.Ball(glove+P(7.7,side*1.4,2.7),P(5.65,5.28,6.22),0xfff9e6,9,6);
    for (int j=-1;j<2;j++) m.Ball(glove+P(j*5.5,side*2.,-4.),P(4.8,7.8,7.95),Cream,8,5);
}
}
