#include "GardenArt.h"
#include "CastleArt.h"
#include "CastArt.h"

namespace orchard
{
void Prop(Batch& m, garden::Thing kind, int value, int course)
{
    using T=garden::Thing;
    constexpr Color Cream=0xfff3c6, Bark=0x704037, Candy=0xf6484d, Dark=0x261e45, Gold=0xffc529, Lime=0x8dd82e;
    const P front(1,0,0), left(0,1,0), o(0);
    switch (kind)
    {
    case T::Ink:
        m.Model(Part::Pip,o,P(2.41),0x3c48ce,0x37fbfe);
        m.Hoop(o,Up(1),27,2.4,0x6978ff,16);
        for(int s : {-1,1}) m.Ball(P(22*s,7,6),P(4,6,11),Cream);
        break;
    case T::Painting:
    {
        // Frame front points along local +X. The image and its animated
        // surface are separate so each portal owns its own material.
        Color trim=Heraldry(value/4);
        for(int s : {-1,1})
        {
            P foot(0,371*s,0);
            m.Box(foot+Up(241),P(29,33,241),0x683135);
            m.Box(foot+Up(29),P(58,53,30),0x613242);
            m.Box(foot+Up(62),P(50,46,10),0xffb13b);
            for (int j : {-1,1})
            {
                m.Box(P(0,0,294+j*226),P(32,413,29),Bark);
                m.Box(P(s*29,0,294+j*231),P(8,410,21),0xd68324);
                m.Box(P(s*37,0,294+j*231),P(5,403,11),0xffc637);
                m.Box(P(s*41,0,294+j*209),P(6,382,6),Cream);
                m.Box(P(s*32,j*388,294),P(10,23,237),0xd68324);
                m.Box(P(s*38,j*389,294),P(9,11,218),0xffcb42);
                m.Box(P(s*41,j*366,294),P(6,6,206),Cream);
                m.Box(P(s*31,j*379,294),P(6,5,196),trim);
                m.Box(P(47,j*389,294+s*231),P(12,29,29),0x91412b,FRotator(0,0,45));
                m.Ball(P(55,j*389,294+s*231),P(16,26,26),Gold,9,6);
                m.Ball(P(63,j*389,294+s*231),P(14,18,18),trim,9,6);
            }
            m.Box(P(0,s*185,295),P(16,189,218),0x834032);
        }
        for (int j=-4;j<=4;j++) m.Box(P(-20,j*78,294),P(8,37,204),j%2 ? 0x864932:0x985938);
        for (int j : {-1,1}) m.Box(P(-29,0,294+j*109),P(7,372,15),0x432438);
        m.Hoop(P(18,0,546),front,66,13,0xffc435,22);
        m.Tube(P(-15,0,546),P(28,0,546),68,68,trim,22);
        Petals(m,P(34,0,546),front,49,0xffea72,0xf7811e,8);
        for(int j : {-1,1}) Leaf(m,P(5,46*j,543),P(8,183*j,591),front,34,11,0x30854d,0xacde37,true);
        break;
    }
    case T::Seed:
    {
        m.Model(Part::Pip,o,P(1.18,1.18,1.10),0xf28105,0xffed2d);
        for(int s : {-1,1})
        {
            m.Ball(P(s*10.,2.,1.),P(2.64,4.,9.6),0xfff7a6,8,5,FRotator(24*s,0,0));
            Leaf(m,Up(13),P(-3,s*13.,s>0?24:21),P(1,0,1),5.,2.5,0x298223,Lime,false);
        }
        break;
    }
    case T::Bloom: BabyModel(m,value); break;
    case T::Key: CastleKeyModel(m); break;
    case T::Door: break;
    case T::Ring:
        m.Hoop(o,front,100,9.1,0xc65506,32);
        m.Hoop(o,front,98,6.6,Gold,32);
        m.Hoop(o,front,91,3.3,Cream,32);
        for(int j=0;j<8;j++)
        {
            double a=j*UE_DOUBLE_PI/4;
            P pt(0,99*FMath::Cos(a),99*FMath::Sin(a));
            m.Ball(pt,P(10,12,12),j%2?0x4debd1:0xfff8c4,6,4);
        }
        break;
    case T::Lamp:
        m.Link(Up(12),Up(44),6,0x713957);
        m.Tube(o,Up(14),30,20,0x52324b,8);
        m.Tube(Up(31),Up(45),18,34,Gold,8);
        m.Tube(Up(43),Up(108),28,26,0xfdff88,8);
        m.Tube(Up(106),Up(129),36,9,0xed4970,8);
        m.Ball(Up(132),P(9),Gold,8,4);
        for(int j=0;j<6;j++) m.Link(Ray(j*UE_DOUBLE_PI/3,27,44),Ray(j*UE_DOUBLE_PI/3,26,110),3.4,Bark,6);
        m.Hoop(Up(75),Up(1),37,2.4,0x7cfff5,15,5);
        break;
    case T::StartGate:
        for(int s:{-1,1})
        {
            P p=left*s*127;
            m.Tube(p,p+Up(225),8,6,0x465289,8);
            m.Ball(p+Up(229),P(12),Gold);
            m.Tube(p,p+Up(16),27,20,Gold,8);
        }
        for(int j=0;j<10;j++) for(int k=0;k<2;k++)
            m.Box(P(0,j*25-112.5,177+k*25),P(6,12.51,12.51),(j+k)%2?Cream:Dark);
        m.Box(Up(2),P(32,123,2),0x48dcca);
        break;
    case T::Parcel:
        m.Box(Up(32),P(30,35,30),0xff962d);
        m.Box(Up(53),P(32,37,8),0xffcf42);
        m.Box(Up(33),P(7,38,32),0xe11d4e);
        m.Box(Up(33),P(33,7,32),0xf23159);
        for(int s:{-1,1}) m.Hoop(P(0,s*12,73),front,12,4,0xf32559,10,5);
        break;
    case T::Target:
        m.Tube(o,Up(15),47,37,Bark,8);
        m.Link(Up(5),Up(88),10,Bark);
        m.Link(P(-7,0,82),P(7,0,82),54,Bark,16);
        for(int s:{-1,1}) for(int j=0;j<4;j++)
            m.Disc(P(s*(8+j),0,82),front*s,49-j*12,j%2?Cream:Candy,24);
        break;
    case T::Plate:
    case T::Switch:
        m.Tube(o,Up(8),98,100,0x533945,12);
        m.Tube(Up(8),Up(17),99,93,0xe58b31,12);
        m.Hoop(Up(16),Up(1),82,7.3,Gold,12);
        m.Tube(Up(14),Up(26),71,67,kind==T::Plate?0x3896df:Candy,18);
        for(int k=0;k<8;k++) m.Disc(Ray(k*UE_DOUBLE_TWO_PI/8,33,26.6),Up(1),15,Cream,10);
        m.Disc(Up(27),Up(1),23,Gold);
        break;
    case T::Flag:
        m.Tube(Up(1),Up(12),33,24,0xe1ad68,10);
        m.Tube(Up(5),Up(194),5.7,4.8,Bark,9);
        m.Ball(Up(195),P(10),Gold);
        for(int j=0;j<2;j++)
        {
            double h=j ? 156:181;
            m.Link(Up(h),Up(h-8),6.7,Cream,10);
        }
        for(int s : {-1,1})
        {
            m.Face(P(0,2,119),P(0,2,182),P(9,104,159),value ? 0x20d799 : 0x238add,front*s);
            for (int j=0;j<2;j++) m.Link(P(5*s+1.1,22+j*11,147-j*8),P(5*s+3.,33+j*18,139+j*20),3.8,Cream,6);
        }
        break;
    case T::Bell:
    {
        for(int s : {-1,1})
        {
            P p=left*129*s;
            m.Box(p+Up(131),P(17,17,131),0x994234);
            m.Box(p+Up(14),P(25,25,14),Bark);
            m.Box(p+Up(39),P(22,22,12),0xe4a44a);
            m.Box(p+Up(219),P(23,23,18),0xe4a44a);
            m.Link(p+Up(205),P(0,66*s,256),15,Bark);
            Petals(m,p+P(-21,0,198),-front,24,Gold,0xfa804c,7);
            m.Link(p+Up(288),P(0,189*s,307),12,0xf47339);
        }
        m.Box(Up(253),P(21,178,13),0x693748);
        m.Box(Up(280),P(29,186,16),0xcf3a33);
        m.Box(Up(298),P(30,190,6),Gold);
        m.Hoop(Up(225),front,19,6,0x773234,14);
        m.Model(Part::Bell,Up(94),P(1.78),0xd15b0c,0xffea39);
        m.Hoop(Up(110),Up(1),72,5.3,Gold,16);
        m.Hoop(Up(160),Up(1),52,3.7,Gold,16);
        m.Ball(Up(93),P(20),0xff7e1d);
        m.Tube(Up(4),Up(88),4,4,0xd94c30);
        m.Hoop(Up(19),front,12,5,Candy);
        for(int k=-1;k<=1;k++) Petals(m,P(-31,k*56,278),-front,24,k+1<value?0xffdd2c:0x634250,k+1<value?0xf89121:0x381e40,8);
        break;
    }
    case T::Heart:
        for(int s : {-1,1}) m.Ball(P(0,10*s,7),P(12,15,15),0xff344b);
        m.Tube(Up(-24),Up(6),1,22,0xff274f,10);
        m.Ball(P(-10,9,13),P(3,5,4),0xffd5cc);
        break;
    case T::Bug:
    case T::Bee:
    {
        bool bee=kind==T::Bee;
        m.Ball(Up(26),P(44,34,25),Dark,12);
        m.Ball(P(-10,0,36),P(37,36,29),bee?Gold:0xf63630,12);
        if (bee)
        {
            m.Hoop(P(-17,0,34),front,31,6.8,Dark,12);
            m.Tube(P(-34,0,25),P(-62,0,20),10,0,Dark);
        }
        m.Ball(P(26,0,28),P(22,26,23),Dark,12);
        for (int s : {-1,1})
        {
            m.Link(P(27,9*s,43),P(33,21*s,61),2.31,Dark);
            m.Ball(P(33,21*s,61),P(4.6),bee?0xf38417:Dark);
            m.Ball(P(43,10*s,32),P(6,9,11),Cream);
            m.Ball(P(48,9*s,32),P(3,4.6,7.8),Dark);
            m.Link(P(46,3*s,41),P(44,18*s,47),3.,Dark);
            if (bee) m.Ball(P(-6,25*s,62),P(26,12,17),0xccfaff,9,5,FRotator(0,42*s,-24*s));
            else
            {
                for (int j=0;j<3;j++) m.Ball(P(-34+22*j,24*s,45+(j==1?9:0)),P(8),Dark,8,5);
                for(int j : {-1,1}) m.Ball(P(j*20,21*s,8),P(14,12,9),0x702a3b,8,4);
            }
        }
        break;
    }
    case T::Spikes:
        m.Tube(o,Up(10),72,67,0x4f3446,8);
        for(int k=0;k<6;k++)
        {
            P a=Ray(k*UE_DOUBLE_TWO_PI/6,44,7);
            m.Tube(a,a+Up(49),21,0,0xfd5f74,6);
            m.Tube(a+Up(29),a+Up(53),10,0,Cream,6);
        }
        m.Tube(Up(5),Up(61),24,0,Candy,7);
        break;
    case T::Sign:
        m.Box(Up(54),P(7,8,54),Bark);
        m.Box(Up(104),P(13,57,34),0x7b3a26);
        m.Box(Up(106),P(14,54,30),0xffba56);
        for(int s : {-1,1})
        {
            for(int k : {-1,1}) m.Ball(P(14*s,45*k,106),P(3),Bark,6,4);
            m.Link(P(16*s,0,105),P(16*s,0,124),6.5,Bark,8);
            m.Ball(P(16*s,0,92),P(5.3),Bark);
        }
        break;
    case T::Crate:
        m.Box(Up(35),P(34),course==2?0x865172:0xbc662f);
        for(int s : {-1,1})
        {
            for(int t : {-1,1})
            {
                m.Box(P(31*s,31*t,35),P(6,6,36),0xffc062);
                m.Box(P(0,31*t,35+30*s),P(36,6,6),0xffc062);
                m.Box(P(31*t,0,35+30*s),P(6,36,6),0xffc062);
            }
            m.Box(P(s*35,0,35),P(2,38,5),0xf4a958,FRotator(0,0,45));
            m.Box(P(0,s*35,35),P(38,2,5),0xf4a958,FRotator(45,0,0));
        }
        Petals(m,Up(69),Up(1),20,Cream,Candy,6);
        break;
    }
}
}
