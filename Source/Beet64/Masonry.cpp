#include "CastleArt.h"
#include "Castle.h"
#include "BeetScene.h"
#include "ProceduralMeshComponent.h"

namespace orchard
{
Color Heraldry(int wing)
{
    constexpr Color inks[]={0x228953,0x0e90b6,0x5062cd,0xeb562c,0xc859ac,0x6e349f};
    return inks[FMath::Clamp(wing,0,5)];
}

namespace keep
{
const P Front(1,0,0), Across(0,1,0);
void Arch(Batch& m,P seat,double rad,double width,double depth,Color a,Color b,int n)
{
    for(int j=0;j<n;j++)
    {
        double u=(j+.017)*UE_DOUBLE_PI/n,v=(j+.983)*UE_DOUBLE_PI/n;
        auto pt=[&](double t,double r){return seat+P(depth,r*FMath::Cos(t),r*FMath::Sin(t));};
        P i=pt(u,rad),k=pt(v,rad),l=pt(v,rad+width),q=pt(u,rad+width);
        P z=Front*(-2*depth),r=seat+Front*depth-(i+k)*.5;
        Color color=j%2==0?a:b;
        m.Quad(i,k,l,q,color,color,Front);
        m.Quad(i+z,k+z,l+z,q+z,color,color,-Front);
        m.Quad(i,k,k+z,i+z,color,color,r);
        m.Quad(l,q,q+z,l+z,color,color,-r);
        m.Quad(i,q,q+z,i+z,color,color,k-i);
        m.Quad(k,l,l+z,k+z,color,color,i-k);
    }
}

void Crest(Batch& m,P at,double r,Color velvet)
{
    m.Link(at-Front*r*.18,at,r*1.04,Plum,24);
    m.Disc(at+Front*r*.01,Front,r,velvet,24);
    m.Hoop(at+Front*r*.04,Front,r,.083*r,Gold,24);
    m.Hoop(at+Front*r*.09,Front,.91*r,.026*r,Honey,24,5);
    for(int j=0;j<12;j++)
    {
        double t=j*UE_DOUBLE_TWO_PI/12;
        m.Ball(at+P(.14,.98*FMath::Sin(t),.98*FMath::Cos(t))*r,P(r*.053),Ivory,6,4);
    }
    P p=at+P(.19,0,-.13)*r;
    m.Ball(p,P(.155,.445,.391)*r,Gold,14,8);
    m.Ball(p+Front*(.069*r),P(.124,.396,.35)*r,Honey,14,8);
    m.Tube(p-Up(.21*r),p+P(.08,.14,-.622)*r,.18*r,0,Honey,7);
    for(int j=-1;j<=1;j++)
    {
        P start=at+P(.16,0,.17)*r;
        P end=at+P(.18,j*.54,j?.56:.82)*r;
        Leaf(m,start,end,Front,.166*r,.087*r,Gold,0xfff380,true);
    }
    for(int s:{-1,1}) Spark(m,at+P(.24,s*.663,-.065)*r,Across*.086*r,Up(.17*r),Ivory);
}

void Glass(Batch& m,P at,double radius,Color hue)
{
    m.Link(at-Front*8.,at,1.1*radius,Plum,32);
    m.Hoop(at+Front*4.,Front,1.03*radius,.055*radius,Gold,32);
    m.Disc(at+Front*8.,Front,radius,Navy,32);
    for(int j=0;j<16;j++)
    {
        double a=UE_DOUBLE_TWO_PI*j/16;
        auto pt=[&](double t,double d){return at+P(11,radius*d*FMath::Cos(t),radius*d*FMath::Sin(t));};
        m.Quad(pt(a+.016,.74),pt(a+.373,.74),pt(a+.373,.94),pt(a+.016,.94),
            j%2?0x80dee8:0xffbce6,j%2?0xa3fff5:0xffdf7a,Front);
        P o=pt(a,.11),v=pt(a,.69),s=pt(a+.17,.49),z=pt(a-.17,.49);
        Color col=Blend(hue,j%2?0x51ecff:0xffdfce,.58);
        m.Quad(o,s,v,z,hue,col,Front);
    }
    m.Hoop(at+Front*12.,Front,.716*radius,.021*radius,Honey,32,5);
    m.Disc(at+Front*19.,Front,.215*radius,0xffba46,16);
    Spark(m,at+Front*22.,Across*(.16*radius),Up(.19*radius),Ivory);
}

void Roundel(Batch& m,P at,double r,Color velvet)
{
    m.Disc(at,Up(1),r,velvet,40);
    m.Hoop(at+Up(.85),Up(1),r*.956,3.2,Honey,40,5);
    m.Hoop(at+Up(1),Up(1),r*.78,2.1,Gold,40,5);
    for(int j=0;j<12;j++)
    {
        double a=UE_DOUBLE_TWO_PI*j/12;
        P middle=at+Ray(a,r*.875,1.1);
        Spark(m,middle,Ray(a+UE_DOUBLE_HALF_PI,r*.044),Ray(a,r*.066),Honey);
        P tip=at+Ray(a,r*.697,1.63);
        m.Quad(at+Up(1.64),at+Ray(a-.224,r*.43,1.65),tip,at+Ray(a+.224,r*.43,1.65),
            j%2?velvet:Honey,j%2?Blend(velvet,Ivory,.43):Gold,Up(1));
    }
    m.Disc(at+Up(2.2),Up(1),r*.21,Honey,20);
    m.Disc(at+Up(2.36),Up(1),r*.162,velvet,20);
}

void Padlock(Batch& m,P at,double s)
{
    auto o=[&](double x,double y,double z){return at+P(x,y,z)*s;};
    m.Hoop(o(0,0,36),Front,41*s,11*s,Plum,20);
    m.Hoop(o(5,0,36),Front,41*s,8*s,Honey,20);
    m.Box(at,P(12,64,48)*s,Plum);
    m.Box(o(8,0,2),P(11,59,46)*s,Gold);
    m.Box(o(17,0,4),P(6,54,38)*s,Honey);
    m.Disc(o(24,0,11),Front,13*s,Navy,16);
    m.Face(o(25,-12,-21),o(25,12,-21),o(25,0,17),Navy,Front);
    for(int side:{-1,1}) m.Ball(o(23,side*43,0),P(5)*s,Gold,6,4);
}
}

void Seal(Batch& m)
{
    using namespace keep;
    for(int s:{-1,1})
    {
        for(int k=-6;k<=6;k++)
        {
            P p=P(78+k%2*4,k*54,294+s*k*28);
            FRotator rot(0,0,-s*27);
            P d(0,24,12.5*s);
            m.Link(p-d,p+d,14,Navy,6);
            m.Box(p,P(15,k%2==0?29:22,k%2==0?13:24),k%2?0xa46fa8:0x613966,rot);
            m.Box(p+P(7,0,0),P(12,17,7),Plum,rot);
        }
    }
    Padlock(m,P(116,0,294),1.61);
}

void Scene::Doorway(const garden::Game& game,int wing)
{
    using namespace keep;
    const P originDoor=Vec(garden::Door(wing));
    double side=garden::Side(wing);
    Color cloth=Heraldry(wing);
    for(int k=0;k<2;k++)
    {
        double s=k*2-1;
        Batch m;
        m.Box(P(171.7*s,0,306),P(171.8,39,306),Plum);
        for(int j=0;j<7;j++)
        {
            double x=(j+.5)*48.6*s;
            m.Box(P(x,0,311),P(23.3,43,301),Blend(cloth,Navy,.18+j%3*.046));
        }
        for(double z:{44.,179.,463.,579.})
        {
            m.Box(P(174*s,0,z),P(166,49,14),Warm);
            m.Box(P(174*s,0,z+3),P(163,51,7),Gold);
            for(int j=0;j<4;j++) m.Ball(P((49+j*79)*s,-side*53,z+3),P(8),Honey,7,4);
        }
        for(int edge:{14,322}) m.Box(P(edge*s,0,306),P(12,48,306),Gold);
        for(int j=0;j<2;j++)
        {
            P p(165*s,-side*49,100+j*420);
            m.Box(p,P(33,6,33),Gold,FRotator(45,0,0));
            m.Box(p+P(0,-side*8,0),P(23,6,23),cloth,FRotator(45,0,0));
        }
        m.Ball(P(48*s,-side*52,274),P(20,19,20),Honey,10,6);
        m.Hoop(P(48*s,-side*68,252),Across,24,6,Gold,14);
        doors[wing][k]=Piece(m);
        doors[wing][k]->SetRelativeLocation(originDoor);
    }
    Batch lock;
    Padlock(lock,P(0),1.97);
    locks[wing]=Piece(lock);
    locks[wing]->SetRelativeLocationAndRotation(originDoor+P(0,-side*91,287),FRotator(0,-side*90,0));
    locks[wing]->SetVisibility((game.keys&(1<<wing))==0);
}

void Scene::Keep(const garden::Game& game)
{
    using namespace keep;
    {
        Batch rock,illuminated;
        Exterior(rock,illuminated);
        Piece(rock,lit,true);
        Piece(illuminated,glow,false);
    }
    {
        Batch rock,illuminated,ambient;
        Hall(rock,illuminated,ambient);
        Piece(rock,lit,false);
        Piece(illuminated,glow,false);
        Piece(ambient,shadow,false);
    }
    for(int k=0;k<garden::WingCount;k++)
    {
        Batch rock,illuminated,ambient;
        Gallery(rock,illuminated,ambient,k);
        Piece(rock,lit,false);
        Piece(illuminated,glow,false);
        Piece(ambient,shadow,false);
    }
}
}
