#include "CastleArt.h"
#include "Castle.h"

namespace orchard::keep
{
namespace exhibits
{
const P front(1,0,0),across(0,1,0);
void Emblem(Batch& m,P p,int wing,double scale)
{
    Batch glyph;
    switch(wing)
    {
        case 0:
            // Apple and two leaves
            glyph.Ball(P(0,-25,0),P(27,57,72),0xd82150,9,6);
            glyph.Ball(P(0,25,-3),P(29,56,67),Rosy,9,6);
            glyph.Link(P(0,0,42),P(0,23,115),9,Warm);
            Leaf(glyph,P(12,6,63),P(9,-76,103),front,26,12,0x208645,0xb7e850,true);
            glyph.Ball(P(26,51,30),P(6,9,14),Ivory,7,4);
            break;
        case 1:
            for(int j=-3;j<=3;j++)
            {
                double a=.345*j;
                P end(0,105*FMath::Sin(a),126*FMath::Cos(a)-57);
                glyph.Tube(P(0,0,-67),end,6,27,j%2?0xff8b73:0xffbc8d,9);
                glyph.Ball(end,P(27),j%2?0xff8b73:0xffbc8d,8,4);
                glyph.Link(P(21,0,-56),end+front*22,3.6,Honey);
            }
            glyph.Ball(P(34,0,-39),P(35),Ivory,11,6);
            break;
        case 2:
            for(int j=0;j<6;j++)
            {
                double a=j*UE_DOUBLE_PI/3;
                P v(0,FMath::Sin(a),FMath::Cos(a)),u(0,-v.Z,v.Y);
                glyph.Link(P(0),v*105,8,0x98faff,6);
                for(int s:{-1,1}) glyph.Link(v*52,v*81+u*(s*30),7,Ivory,6);
            }
            glyph.Hoop(P(0),front,47,7,Honey,6);
            glyph.Ball(P(21,0,0),P(21),Ivory,8,4);
            break;
        case 3:
            glyph.Ball(P(0,0,-22),P(36,76,69),Rosy);
            glyph.Tube(P(0,0,-16),P(0,51,127),71,0,0xff6923,8);
            glyph.Tube(P(0,-45,-14),P(0,-69,74),35,0,0xffc41f,8);
            glyph.Ball(P(28,0,-30),P(32,48,53),Gold);
            glyph.Tube(P(33,0,-24),P(26,-11,54),44,0,Honey,8);
            break;
        case 4:
            for(int s:{-1,1}) for(int j=0;j<4;j++)
            {
                P a(0,15*s,36-j*18),b(0,s*(111-j*13),93-j*42);
                glyph.Tube(a,b,18,13,j%2?Ivory:0xc3f7ff,8);
                glyph.Ball(b,P(13),Ivory,7,4);
            }
            glyph.Hoop(P(18,0,0),front,36,11,Gold,11);
            Spark(glyph,P(36,0,0),across*26,Up(48),Honey);
            break;
        default:
            for(int j=0;j<10;j++)
            {
                auto pt=[](int i){ double a=i*UE_DOUBLE_PI/5;
                    double r=i%2?44:110;return P(0,r*FMath::Sin(a),r*FMath::Cos(a));};
                glyph.Face(front*42,pt(j),pt(j+1),j%2?Honey:Gold,front);
            }
            glyph.Hoop(P(0),front,85,5,Ivory,24);
    }
    m.Add(glyph,p,FRotator::ZeroRotator,scale);
}

// Velvet wall hangings, acanthus carving and a brass reading lamp surround
// each picture. The portal rectangle itself is never covered.
void Surround(Batch& m,Batch& glow,P origin,FRotator turn,int wing,bool royal)
{
    Batch frame,fires;
    Color hue=Heraldry(wing),deep=Blend(hue,Plum,.58);
    frame.Box(P(-62,0,312),P(24,522,312),deep);
    frame.Box(P(-36,0,312),P(9,505,307),Blend(deep,hue,.51));
    for(int j=-10;j<=10;j++)
    {
        frame.Box(P(-25,j*46,313),P(3,16,303),Blend(hue,deep,.29+.11*(j%2)));
        if(j%2==0) Spark(frame,P(-19,j*45,585),across*12,Up(15),Honey);
    }
    for(int s:{-1,1})
    {
        P p(0,478*s,0);
        frame.Link(p,p+Up(619),27,Stone,10);
        for(int j=0;j<3;j++)
        {
            double a=(j-1)*.923;
            frame.Link(p+Ray(a,26,64),p+Ray(a,26,559),4,Gold,6);
        }
        for(double h:{38.,71.,566.,609.})
        {
            frame.Link(p+Up(h-13),p+Up(h+10),41,Gold,9);
            frame.Link(p+Up(h+6),p+Up(h+15),47,Honey,9);
        }
        frame.Ball(p+Up(662),P(27,27,35),Honey,8,5);
        P torch=p+Up(293)+front*82;
        frame.Link(p+Up(217),torch,9,Plum);
        frame.Tube(torch-Up(10),torch+Up(27),12,32,Gold,9);
        fires.Ball(torch+Up(53),P(22,22,39),0xffdd73,9,5);
        frame.Tube(torch+Up(83),torch+Up(114),39,0,Plum,8);
        for(int k:{-1,1}) frame.Link(torch+P(0,k*25,23),torch+P(0,k*25,84),4,Warm);
    }
    frame.Box(P(-37,0,622),P(38,545,15),Gold);
    frame.Box(P(-52,0,650),P(32,532,17),deep);
    for(int j=-7;j<=7;j++) frame.Box(P(-7,j*68,641),P(8,16,15),Honey,FRotator(0,0,45));
    if(royal)
    {
        for(int k=-2;k<=2;k++)
        {
            P base(-52,k*84,664);
            frame.Tube(base,base+Up(96-17*FMath::Abs(k)),43,0,Gold,6);
            fires.Ball(base+Up(96-17*FMath::Abs(k)),P(10),Honey);
        }
    }
    m.Add(frame,origin,turn);
    glow.Add(fires,origin,turn);
}

void Cabinet(Batch& m,P origin,FRotator turn,int wing,int seed)
{
    Batch cabinet;
    Color dye=Heraldry(wing);
    cabinet.Box(P(0,0,221),P(35,267,221),Plum);
    cabinet.Box(P(26,0,228),P(17,252,206),0x652e49);
    FRandomStream stream(seed);
    for(int k=0;k<5;k++)
    {
        double z=k*84+22;
        cabinet.Box(P(39,0,z),P(56,272,9),Warm);
        cabinet.Box(P(96,0,z+4),P(3,273,5),Gold);
        double y=-229;
        while(y<208)
        {
            int w=stream.RandRange(7,15);
            int h=stream.RandRange(37,64);
            Color colors[]={dye,Teal,Wine,0xac593e,0xc69947,Navy,0x624292};
            Color col=colors[stream.RandRange(0,6)];
            P p(61,y+w,z+11);
            cabinet.Box(p+Up(h*.5),P(26,w,h*.5),col);
            for(int j:{6,h-8}) cabinet.Box(p+P(27,0,j),P(1.8,w*.77,1.88),Honey);
            y+=w*2+stream.RandRange(2,7);
        }
    }
    for(int s:{-1,1}) cabinet.Box(P(57,261*s,222),P(41,15,219),Warm);
    cabinet.Box(P(51,0,440),P(54,299,18),Warm);
    cabinet.Box(P(61,0,457),P(62,313,9),Gold);
    m.Add(cabinet,origin,turn);
}
}

void Exhibits(Batch& m,Batch& shine,int wing)
{
    using namespace exhibits;
    for(int s:{-1,1})
    {
        Surround(m,shine,P(-2655,s*613,0),FRotator::ZeroRotator,wing,false);
        Surround(m,shine,P(-1420,s*1467,0),FRotator(0,-s*90,0),wing,s<0);
        Cabinet(m,P(-93,s*887,0),FRotator(0,180,0),wing,wing*17+s*89);
        Emblem(m,P(147,s*854,551),wing,.97);
        Emblem(m,P(-2673,s*1231,447),wing,.65);
        for(int j=0;j<6;j++)
        {
            P p(-2764,s*(134+j*222),679);
            m.Link(p,p+P(0,s*106,-45),7,Honey,6);
            m.Link(p+P(0,s*106,-45),p+P(0,s*222,0),7,Honey,6);
            shine.Ball(p+P(0,s*106,-51),P(11),Honey,6,4);
        }
    }
    for(int j=-2;j<=2;j++)
    {
        P p(-2660,0,450+j*80);
        if(!j) Emblem(m,p,wing,.81);
        else Spark(m,p,P(0,18,0),Up(29),Honey);
    }
    // Gold trusses reinforce the four bays above each skylight.
    for(int j=-1;j<=1;j++)
    {
        m.Box(P(-1420+j*962,0,1209),P(35,1584,29),Plum);
        m.Box(P(-1420+j*962,0,1179),P(17,1584,5),Gold);
    }
}
}
