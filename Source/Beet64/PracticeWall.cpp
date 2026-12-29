#include "CastleArt.h"

namespace orchard::keep
{
namespace
{
// All relief faces are local +X. These are shallow pieces of the existing
// training wall, so the lanes and the two launch edges remain clear.
void Runner(Batch& m,double width,double base)
{
    constexpr Color Sea=0x108699, Ink=0x19406c, Ice=0x7ae0cf;
    const P normal(1,0,0);
    for(int j=0;j<6;j++)
    {
        const double low=base+76+j*86;
        const double high=low+84;
        const double d=width-3;
        m.Quad(P(2,-d,low),P(2,d,low),P(2,d,high),P(2,-d,high),
            Blend(Ink,Sea,j/7.),Blend(Ink,Sea,(j+1.)/7.),normal);
        for(int s:{-1,1})
        {
            const P center(3,s*d*.82,low+44);
            m.Quad(center+Up(25),center+P(0,12,0),center-Up(25),center-P(0,12,0),
                Sea,Ice,normal);
        }
    }
    // Three inlaid chevrons, each with a shaded bevel.
    for(int k=0;k<3;k++)
    {
        const double z=base+153+k*172;
        const P joint(7,0,z+49);
        for(int s:{-1,1})
        {
            const P tip(7,s*(width*.59),z-10);
            m.Quad(joint-Up(56),tip-Up(44),tip+Up(7),joint+Up(7),Navy,Navy,normal);
            const P step(2,0,0);
            m.Quad(joint+step-Up(43),tip+step-Up(34),tip+step,joint+step,Gold,Honey,normal);
            m.Quad(joint+step,tip+step,tip+step-Up(9),joint+step-Up(12),Ivory,0xffed88,normal);
        }
    }
}
void Ramble(Batch& m,P at,int count,float phase)
{
    P p=at;
    for(int j=0;j<count;j++)
    {
        int sign=j%2?1:-1;
        P q=p+P(0,13*FMath::Sin(phase+j*.94),-29);
        m.Link(p,q,3.2,0x285f36,5);
        const P tip=q+P(2,sign*36,-37);
        const P fold=q+P(5,sign*25,-14);
        m.Face(q,q+P(1,sign*35,1),fold,0x7fc448,P(1,0,0));
        m.Face(fold,q+P(1,sign*35,1),tip,0x4eaf38,P(1,0,0));
        m.Face(q,tip,q-Up(22),0x1b7944,P(1,0,0));
        if(j==3 || (j==8 && count>10))
            Petals(m,q+P(6,-sign*14,4),P(1,0,0),19,j==3?Rosy:Ivory,Honey,6);
        p=q;
    }
}
}

void PracticeWall(Batch& b,const garden::Plot& plot)
{
    const double x=plot.extent.x,y=plot.extent.y,h=plot.extent.z;
    const double foot=14-plot.p.z;
    const int outside=plot.p.y<-2215?-1:1;
    b.Box(P(0,0,-h*.5-15),P(x-4,y-4,h*.5-15),0x49394e);
    b.Box(Up(-91),P(x-10,y-1,51),Teal);
    for(int s:{-1,1})
    {
        // Royal crests on each short end, framed by pale voussoirs.
        Batch end;
        for(int j=0;j<8;j++)
        {
            double z=foot+j*78+39;
            for(int k=-1;k<=1;k++)
            {
                double cy=k*139;
                end.Box(P(1,cy,z),P(4,68,37.5),Blend(Warm,Stone,.57+.13*((j+5+k)%3)));
            }
        }
        const P seat(7,0,foot+359);
        end.Box(seat-Up(136),P(4,145,137),Teal);
        end.Disc(seat+P(4.2,0,0),P(1,0,0),145,Teal,24);
        Arch(end,seat+P(6,0,0),144,34,7,Ivory,Stone,15);
        for(int e:{-1,1})
        {
            end.Box(seat+P(6,161*e,-138),P(8,16,138),Ivory);
            end.Box(seat+P(9,161*e,-12),P(9,24,14),Honey);
            end.Box(seat+P(10,161*e,-259),P(8,25,17),Gold);
        }
        Crest(end,seat+P(17,0,-46),114,Wine);
        for(int e:{-1,1})
            Ramble(end,P(24,e*176,-46),e==s?7:13,float(s*e));
        b.Add(end,P(s*(x-4),0,0),FRotator(0,s<0?180:0,0));

        Batch face;
        for(int j=0;j<6;j++) for(int k=-3;k<=3;k++)
        {
            const P c(1,k*139,foot+98+j*91);
            face.Box(c,P(3.5,68.4,44),Blend(0x235983,0x0a9d97,(j+1)*.089+((k+j+5)%3)*.046));
        }
        for(int j=-1;j<=1;j++)
        {
            const P p(5,j*317,foot+313);
            face.Box(p,P(2,124,267),Navy);
            for(int t:{-1,1})
            {
                face.Box(p+P(1,126*t,0),P(4,6,270),Gold);
                face.Box(p+P(1,143*t,0),P(3,5,278),Ivory);
            }
            Batch arrow;
            Runner(arrow,119,foot-6);
            face.Add(arrow,P(6,j*317,0));
        }
        for(int i=-3;i<=3;i+=2)
        {
            P p(7,i*158.5,foot);
            face.Link(p,p+Up(618),12,Stone,7);
            for(int k:{47,578}) face.Link(p+Up(k),p+Up(k+27),16,Honey,8);
            for(int k:{113,257,401,545}) face.Ball(p+P(8,0,k),P(7,11,18),Mint,6,4);
            if(s==outside) Ramble(face,P(26,i*158.5,-49),i>0?12:8,float(i));
        }
        b.Add(face,P(0,s*(y-4),0),FRotator(0,s*90,0));
    }

    // Top mosaic, kick-off lip, and lower stone plinth.
    b.Box(Up(foot+21),P(x+7,y+7,24),Stone);
    b.Box(Up(foot+46),P(x+9,y+9,7),Gold);
    b.Box(Up(-64),P(x+1,y+1,13),Navy);
    b.Box(Up(-46),P(x+8,y+8,11),Gold);
    b.Box(Up(-20),P(x+7,y+7,16),Ivory);
    b.Box(Up(-8),P(x-4,y-4,6),Teal);
    for(int j=-4;j<=4;j++) for(int k=-1;k<=1;k++)
        b.Box(P(j*107,k*131,-3.2),P(52.6,64,3.2),(j+k)%2==0?0xffcf67:0xffe396);
    Roundel(b,Up(.43),159,Teal);
    for(int j:{-1,1}) for(int k:{-1,1})
    {
        P at(399*j,114*k,.4);
        Spark(b,at,P(46,0,0),P(0,39,0),0xfff9dd);
        b.Disc(at+Up(.37),Up(1),9,Gold,8);
    }
}
}
