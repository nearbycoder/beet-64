#include "CastArt.h"
#include "GardenArt.h"

namespace orchard
{
namespace cast
{
constexpr Color Plum=0x271837, Soot=0x1c1936, Snow=0xfffcf0, Ivory=0xffecba;
constexpr Color Honey=0xffc32e, Lemon=0xffed7d, Bronze=0xb35221, Rose=0xf32c59;
const P Fwd(1,0,0), Across(0,1,0);

// Ring profiles allow the paint to follow the silhouette, including hard
// transitions at the hem of a coat, a shell seam or a bumblebee stripe.
struct Ring
{
    double z, depth, width;
    Color color;
    double x=0;
};

template<int N>
void Turn(Batch& m,const Ring (&profile)[N],int sides=16)
{
    const int start=m.pos.Num();
    for(int j=0;j<N;++j)
    {
        const Ring& row=profile[j];
        const Ring& lo=profile[j>0 ? j-1 : j];
        const Ring& hi=profile[j<N-1 ? j+1 : j];
        for(int k=0;k<sides;++k)
        {
            P r=Ray(k*UE_DOUBLE_TWO_PI/sides);
            P v(row.x+r.X*row.depth,r.Y*row.width,row.z);
            P along(hi.x-lo.x+r.X*(hi.depth-lo.depth),r.Y*(hi.width-lo.width),hi.z-lo.z);
            P around(-r.Y*FMath::Max(.01,row.depth),r.X*FMath::Max(.01,row.width),0);
            m.Vertex(v,(around^along).GetSafeNormal(),row.color);
        }
        if(!j) continue;
        for(int k=0;k<sides;++k)
        {
            int a=start+(j-1)*sides+k,b=start+(j-1)*sides+(k+1)%sides;
            m.Triangle(a,b,b+sides);
            m.Triangle(a,b+sides,a+sides);
        }
    }
}

// A continuous, tapering sweep for tusks, tentacles, curled roots and brows.
// Carry the cross-section along the path to avoid twists at the bends.
struct Knot { P p; double r; Color paint; };

template<int N>
void Curl(Batch& m,const Knot (&path)[N],int sides=8)
{
    const int start=m.pos.Num();
    P cross=Fwd;
    for(int j=0;j<N;++j)
    {
        const Knot& row=path[j];
        const Knot& lo=path[j>0 ? j-1 : j];
        const Knot& hi=path[j<N-1 ? j+1 : j];
        P forward=(hi.p-lo.p).GetSafeNormal();
        P lateral=(forward^cross).GetSafeNormal();
        if(lateral.SizeSquared()<.1) forward.FindBestAxisVectors(cross,lateral);
        cross=(lateral^forward).GetSafeNormal();
        const double slope=(lo.r-hi.r)/FMath::Max(.01,(hi.p-lo.p).Size());
        for(int k=0;k<sides;++k)
        {
            double t=k*UE_DOUBLE_TWO_PI/sides;
            P u=cross*FMath::Cos(t)+lateral*FMath::Sin(t);
            m.Vertex(row.p+u*row.r,(u+forward*slope).GetSafeNormal(),row.paint);
        }
        if(!j) continue;
        for(int k=0;k<sides;++k)
        {
            int a=start+(j-1)*sides+k,b=start+(j-1)*sides+(k+1)%sides;
            m.Triangle(a,b,b+sides);
            m.Triangle(a,b+sides,a+sides);
        }
    }
    for(int j : {0,N-1}) if(path[j].r>0)
    {
        int a=start+j*sides;
        P dir=path[j].p-path[j==0 ? 1 : j-1].p;
        for(int k=0;k<sides;++k)
            m.Face(path[j].p,m.pos[a+k],m.pos[a+(k+1)%sides],path[j].paint,dir);
    }
}

// Creased, double-sided blades for the folded plumage, flukes and collars.
void Blade(Batch& m,P base,P elbow,P tip,double width,Color dark,Color light,P normal=Fwd)
{
    P side=(normal^(tip-base)).GetSafeNormal()*width;
    P ridge=elbow+normal.GetSafeNormal()*(.42*width);
    for(int s : {-1,1})
    {
        P edge=elbow+side*s;
        Color paint=s>0 ? dark : Blend(dark,light,.31);
        m.Face(base,edge,ridge,paint,normal);
        m.Face(ridge,edge,tip,s>0 ? Blend(dark,light,.65) : light,normal);
        m.Face(base,edge,elbow,dark,-normal);
        m.Face(elbow,edge,tip,paint,-normal);
    }
}

void Gem(Batch& m,P p,double w,double h,Color dark,Color light)
{
    P crest=p+Fwd*w*.54;
    for(int s : {-1,1})
    {
        P a=p+Across*(s*w);
        m.Face(p+Up(h),a,crest,s<0 ? light : Blend(light,Snow,.43),Fwd);
        m.Face(p-Up(h),a,crest,s<0 ? dark : Blend(dark,light,.58),Fwd);
        P seat=p-Fwd*w*.86;
        m.Face(p+Up(h),a,seat,dark,-Fwd);
        m.Face(p-Up(h),a,seat,dark,-Fwd);
    }
}

// The pupils sit slightly inward and the catchlights share one light source.
void Eye(Batch& m,P p,int s,double w,double h,Color iris,double slant=0,Color white=Snow)
{
    FRotator tilt(5,s*14,-s*slant);
    P n=tilt.Vector();
    m.Ball(p-n*(.105*w),P(w*.59,w*1.11,h*1.1),Plum,12,6,tilt);
    m.Ball(p,P(w*.62,w,h),white,12,7,tilt);
    P pupil=p+n*(w*.47)-Across*(s*w*.12)-Up(h*.05);
    m.Ball(pupil,P(w*.32,w*.68,h*.79),iris,10,6,tilt);
    m.Ball(pupil+n*(w*.14)+Up(.048*h),P(w*.27,w*.49,h*.61),Soot,10,6,tilt);
    m.Ball(pupil+n*(w*.37)+P(.04,w*.18,h*.30),P(w*.135,w*.208,h*.193),0xffffff,7,4);
}

void Brow(Batch& m,P p,int s,double length,double thickness,double rise,Color c)
{
    Curl(m,{{p,thickness*.72,c},
        {p+P(.5,s*length*.4,rise*.44),thickness,c},
        {p+P(-2,s*length*.82,rise*.82),thickness*.82,c},
        {p+P(-5,s*length,rise),0,c}},7);
}

void Buckle(Batch& m,P p,double r,Color enamel)
{
    m.Ball(p,P(.44,1,1)*r,Bronze,10,5);
    m.Ball(p+Fwd*r*.16,P(.43,.95,.95)*r,Honey,10,5);
    m.Ball(p+Fwd*r*.42,P(.35,.67,.67)*r,enamel,10,5);
    m.Ball(p+P(.7,.18,.24)*r,P(.1,.15,.17)*r,Snow,6,4);
}

void Crown(Batch& m,P base,double r,double h,int peaks,Color jewel)
{
    m.Tube(base,base+Up(h*.48),r*.89,r,Honey,peaks*2);
    m.Hoop(base+Up(h*.08),Up(1),r*.9,r*.11,Bronze,peaks*2,5);
    m.Hoop(base+Up(h*.16),Up(1),r*.93,r*.092,Lemon,peaks*2,5);
    m.Hoop(base+Up(h*.47),Up(1),r,r*.065,0xff9621,peaks*2,5);
    for(int k=0;k<peaks;++k)
    {
        double angle=k*UE_DOUBLE_TWO_PI/peaks;
        P dir=Ray(angle);
        P tip=base+dir*(r*1.16)+Up(h*(k ? .86 : 1));
        P l=base+Ray(angle-UE_DOUBLE_PI/peaks,r,h*.46);
        P b=base+Ray(angle+UE_DOUBLE_PI/peaks,r,h*.46);
        P mid=base+dir*r+Up(h*.46);
        m.Face(l,mid,tip,Honey,dir,true);
        m.Face(mid,b,tip,Lemon,dir,true);
        m.Ball(tip,P(r*.106),Lemon,7,4);
    }
    Gem(m,base+P(r*1.02,0,h*.40),r*.27,h*.26,0x7d1738,jewel);
}

void Baron(Batch& m,Batch& wings)
{
    constexpr Color fur=0x352242,Sun=0xffb512;
    Turn(m,{{11,0,0,Plum,-12},{15,26,25,Plum,-11},{26,40,38,fur,-9},
        {27,41,39,0xf98a12,-9},{42,48,46,Honey,-7},{43,48,46,Plum,-7},
        {56,48,47,fur,-6},{57,48,47,Sun,-6},{70,42,44,Lemon,-5},
        {71,41,43,Plum,-5},{91,27,35,Plum},{94,0,0,fur}},20);
    m.Tube(P(-39,0,45),P(-78,0,18),15,0,Soot);
    m.Ball(P(6,0,107),P(43,46,37),fur,18,10);
    m.Ball(P(26,0,104),P(29,40,31),Sun,16,9);
    m.Ball(P(54,0,89),P(4,10,6),Plum);
    m.Ball(P(57,0,87),P(2,6,2.6),Rose,8,4);
    for(int s : {-1,1})
    {
        P wrist(19,s*54,61);
        m.Link(P(-1,34*s,78),wrist,10,Plum);
        m.Hoop(wrist,P(1,s,-1),11,4,Honey,10);
        m.Ball(P(26,59*s,54),P(15,14,16),fur,10,6);
        m.Ball(P(36,55*s,61),P(8),0x52355a,8,5);
        m.Ball(P(7,s*22,11),P(20,14,11),Plum,10,6);
        m.Tube(P(1,22*s,10),P(-5,22*s,26),12,10,Plum);
        m.Hoop(P(-3,22*s,20),Up(1),11,2.4,Sun,10,5);
        for(int j=0;j<3;++j)
            m.Ball(P(37-j*14,s*(12+j*13),72+j*5),P(13,15,10),j==1 ? Ivory : Snow,9,5);

        Eye(m,P(48,s*15,112),s,12,14,0x965036,8);
        Brow(m,P(56,3*s,118),s,30,4.4,13,Plum);
        Curl(m,{{P(53,0,97),4,Plum},{P(57,12*s,98),7,fur},{P(55,23*s,94),6,Plum},
                {P(51,34*s,97),4,Plum},{P(50,38*s,105),0,fur}});
        Curl(m,{{P(6,22*s,130),3.3,Plum},{P(9,34*s,145),2.8,Plum},{P(16,48*s,151),2.2,Plum}},6);
        m.Ball(P(16,48*s,151),P(6),Sun,9,5);
        m.Ball(P(20,48*s,154),P(2),Lemon,6,4);

        // Two pairs of opaque celadon wings with a raised vein.
        for(int k : {-1,1})
        {
            P root(-24,19*s,84), end=k>0 ? P(-43,88*s,142) : P(-50,80*s,65);
            P dir=end-root;
            P mid=root+dir*.56;
            wings.Ball(mid,P(dir.Size()*.54,6,k>0 ? 21 : 16),0x69c7df,12,6,dir.Rotation());
            wings.Ball(mid+Fwd*3,P(dir.Size()*.49,5,k>0 ? 18 : 13),0xb8f5ff,12,6,dir.Rotation());
            P normal=dir.Rotation().Quaternion().GetAxisY()*-s;
            Curl(wings,{{root+dir*.19+Fwd*3+normal*3.6,1.9,Snow},
                {mid+Fwd*3+normal*5.5,1.6,Snow},{root+dir*.9+Fwd*3+normal*3.6,0,Snow}},6);
        }
    }
    m.Ball(P(57,0,101),P(7,8,5),0xff7724);
    Buckle(m,P(45,0,71),10,Rose);
    Crown(m,P(4,0,136),20,27,7,Rose);
}

void Crusher(Batch& m,Batch& jaws)
{
    constexpr Color shell=0xc71840,red=0xff3820,iron=0x342942,edge=0x625674;
    // Twin apple-red wing cases and a broad, low, six-legged chassis.
    m.Ball(P(-6,0,79),P(83,78,51),iron,18,8);
    for(int s : {-1,1})
    {
        int first=m.pos.Num();
        m.Ball(P(-24,32*s,113),P(70,49,68),shell,16,9,FRotator(-12,0,0));
        for(int i=first;i<m.pos.Num();++i)
            m.color[i]=Paint(Blend(shell,red,(m.pos[i].Z-90)/75));
        m.Ball(P(-34,40*s,177),P(18,8,3.5),0xff9954,9,5,FRotator(1,26*s,0));
        for(int j=-1;j<=1;++j)
        {
            double x=j*51-6,y=(j ? 55 : 69)*s;
            P foot(x,y,16),knee(x-5,y*1.15,50);
            m.Tube(P(.79*x,.68*y,64),knee,14,12,iron);
            m.Tube(knee,foot,13,16,edge);
            m.Ball(knee,P(17,16,17),shell,9,5);
            m.Ball(knee+Across*12*s,P(9,6,9),Honey,8,4);
            m.Ball(foot,P(25,20,16),Soot,10,6);
            m.Ball(foot+P(0,0,7),P(24,19,15),iron,10,6);
            m.Tube(foot+P(12,0,3),foot+P(32,0,-7),10,0,Ivory,6);
            m.Ball(P(x-7,s*(j?70:80),100),P(6),Honey,8,4);
        }
    }
    m.Ball(P(36,0,110),P(51,65,54),iron,18,9);
    m.Ball(P(41,0,134),P(48,64,36),shell,18,8);
    m.Ball(P(65,0,84),P(26,45,22),edge,14,7);
    m.Ball(P(87,0,87),P(7,33,11),Plum,14,6);
    for(int j=-2;j<=2;++j)
    {
        m.Box(P(93-j*j*.42,j*10,87+j*j*.48),P(2.5,4.5,6-j*j*.5),Ivory,FRotator(0,j*6,0));
    }
    for(int s : {-1,1})
    {
        Eye(m,P(80,22*s,117),s,18,17,0xe14217,17,Lemon);
        Brow(m,P(94,3*s,122),s,44,7.6,19,Soot);
        m.Ball(P(70,49*s,136),P(10,8,9),Honey,8,5);
        Curl(jaws,{{P(41,s*37,82),16,iron},{P(63,56*s,80),17,edge},
            {P(78,68*s,90),14,iron},{P(87,72*s,110),11,edge},
            {P(93,65*s,133),7,Honey},{P(96,54*s,149),0,Lemon}},9);
        jaws.Tube(P(83,71*s,108),P(91,54*s,112),9,0,Ivory,6);
    }
    // The split end of the rhinoceros horn forms a Y above the visor.
    Curl(m,{{P(63,0,140),19,iron},{P(78,0,158),15,edge},{P(88,0,183),12,iron},
        {P(84,0,198),8,edge}});
    for(int s : {-1,1})
        Curl(m,{{P(87,2*s,184),10,iron},{P(83,s*11,195),9,edge},
            {P(76,20*s,206),6,Honey},{P(64,27*s,220),0,Lemon}});
    Gem(m,P(94,0,157),9,12,0xff731e,Lemon);
    m.Tube(P(-27,0,156),P(-44,0,196),8,5,0x5c2933,7);
    Leaf(m,P(-39,0,186),P(-57,-43,206),P(.7,0,1),14,7,0x157249,0xb9ed32,true);
}

void Corsair(Batch& m,Batch& claws)
{
    constexpr Color coral=0xfd3821,burnt=0xba1730, orange=0xff8227, navy=0x243777;
    // A sea-glass shell. The last turn of the spiral sits proud of its dome.
    int first=m.pos.Num();
    m.Ball(P(-21,-3,104),P(50,53,58),0x1385a0,18,10);
    for(int i=first;i<m.pos.Num();++i)
        m.color[i]=Paint(Blend(0x12699a,0x3fe7c3,(m.pos[i].X+71)/100));
    for(int s : {-1,1})
    {
        Knot coil[23];
        for(int k=0;k<23;++k)
        {
            double t=k*.47+.25,r=.98-k*.0425;
            double x=-21+s*(50*FMath::Sqrt(1-r*r)-3);
            coil[k]={P(x,-3+53*r*FMath::Cos(t),104+58*r*FMath::Sin(t)),k ? 7.9-k*.245 : 0,
                Blend(k<13 ? 0xffac56 : 0xf8814a,0xfff3ba,k%3 ? .79 : .38)};
        }
        Curl(m,coil,8);
        P star(-21,51*s-3,110);
        for(int j=0;j<5;++j)
        {
            double a=j*UE_DOUBLE_TWO_PI/5;
            P point=star+P(16*FMath::Sin(a),s,16*FMath::Cos(a));
            m.Tube(star,point,5.2,0,orange,6);
        }
        m.Ball(star+Across*4*s,P(4.6),Honey,7,4);
        for(int j=-1;j<=1;++j)
        {
            double x=4+29*j;
            P hinge(x,s*(j?50:56),35-j*4), toe(x+10*j,s*(j?66:75),0);
            m.Tube(P(x*.76,25*s,46),hinge,9,8.5,burnt,7);
            m.Ball(hinge,P(9.3),coral,8,4);
            Curl(m,{{hinge,8,coral},{hinge+P(5*j,11*s,-13),7,orange},{toe,0,0xffcd68}},7);
        }
    }
    m.Ball(P(17,0,54),P(39,52,35),coral,16,8);
    m.Ball(P(36,0,51),P(24,40,23),orange,14,7);
    m.Ball(P(57,0,52),P(6,22,10),Plum,12,6,FRotator(0,0,-7));
    for(int k=-2;k<=2;++k)
        if(k!=1) m.Box(P(62-.58*k*k,k*7.3,55+k),P(1.5,3.45,3),Ivory,FRotator(0,k*7,-7));
    for(int k=-1;k<=1;++k)
        Blade(m,P(52,k*7,40),P(56,k*8,33),P(56,k*5,22+4*k*k),6,Plum,0x60344a);
    for(int s : {-1,1})
    {
        P eye(44,s*21,96);
        m.Tube(P(26,s*17,65),eye,10,8,burnt);
        m.Ball(eye,P(15.5,16,17),coral,10,6);
        if(s>0)
        {
            Eye(m,eye+Fwd*9,s,12.6,14,0x3e8ea0);
            Brow(m,eye+P(18,-11,6),s,29,4.6,10,Plum);
            m.Hoop(eye+P(1,15,-13),Fwd,7,2.2,Honey,10,5);
        }
        else
        {
            m.Link(eye+P(11,-14,12),eye+P(14,19,-10),2.8,Plum);
            m.Ball(eye+Fwd*11,P(7,15,14),Soot,12,6,FRotator(0,-12,12));
            m.Link(eye+P(17,4,5),eye+P(18,-4,-4),1.35,Honey,5);
            m.Link(eye+P(17,-4,5),eye+P(18,4,-4),1.35,Honey,5);
        }
        for(int j=0;j<3;j++)
            m.Ball(P(48-j*2,s*(27+j*3),54+(j%2)*5),P(2.25),Ivory,6,4);

        // One oversized crusher and a smaller, quicker off-hand claw.
        P palm(36,s*(s>0 ? 65 : 62),s>0 ? 69 : 50);
        double size=s>0 ? 1 : .8;
        P elbow(9,s*48,51),wrist=palm-P(10,8*s,12);
        claws.Link(P(6,32*s,48),elbow,10,burnt);
        claws.Link(elbow,palm,9,orange);
        claws.Hoop(wrist,palm-wrist,10,3,Honey,10);
        auto at=[&](double y,double z){ return palm+P(4,s*y,z)*size; };
        claws.Ball(palm,P(22,22,20)*size,coral,12,6);
        Curl(claws,{{at(11,3),14*size,burnt},{at(17,17),13*size,coral},
            {at(16,33),10*size,orange},{at(8,44),6*size,Ivory},{at(-2,51),0,Snow}});
        Curl(claws,{{at(-10,4),12*size,coral},{at(-13,21),9*size,orange},
            {at(-9,30),6*size,Ivory},{at(-3,37),0,Snow}});
        claws.Ball(palm+P(19,s*7,6)*size,P(2,4,6)*size,0xff9870,8,4);
    }
    m.Ball(P(25,0,76),P(31,49,11),navy,16,6);
    for(int j=-3;j<=3;j++)
    {
        double t=j*.32;
        m.Ball(P(25+31*FMath::Cos(t),48*FMath::Sin(t),76),P(3),Snow,7,4);
    }
    m.Ball(P(14,-48,79),P(10),navy,9,5);
    Blade(m,P(12,-47,79),P(14,-60,91),P(7,-74,96),8,navy,0x516df1);
    Blade(m,P(12,-47,79),P(11,-53,100),P(5,-56,113),7,navy,0x516df1);
}

void Captain(Batch& m,Batch& arms)
{
    constexpr Color ink=0x462075,grape=0x882ec0,mauve=0xc461ed,pink=0xff74ad;
    constexpr Color navy=0x1a2245,denim=0x304376;
    Turn(m,{{23,0,0,ink},{28,37,43,ink},{49,55,63,grape},
        {80,51,60,mauve},{111,54,64,grape},{142,52,61,0xa44bd7},
        {162,42,54,grape},{175,0,0,ink}},20);
    for(int k=0;k<6;++k)
    {
        double t=UE_DOUBLE_TWO_PI*(k+.5)/6.;
        auto at=[&](double r,double z,double turn){return Ray(t+turn,r,z);};
        Curl(m,{{at(31,54,0),24,grape},{at(53,32,0),23,grape},{at(72,19,.05),19,ink},
            {at(88,15,.16),15,grape},{at(99,20,.29),11,mauve},
            {at(105,33,.38),8,pink},{at(102,44,.42),5,mauve},{at(94,49,.41),0,grape}},10);
        for(int j=0;j<3;++j)
        {
            P sucker=at(84+8*j,12+4*j*j,.12+.13*j)+Ray(t+1.78,13-j*3);
            m.Ball(sucker,P(6-j,6-j,5-j),pink,8,4);
        }
    }
    for(int s : {-1,1})
    {
        Curl(arms,{{P(0,39*s,49),20,ink},{P(4,67*s,45),19,grape},
            {P(10,86*s,57),17,grape},{P(16,95*s,82),15,mauve},
            {P(20,92*s,107),13,grape},{P(19,85*s,129),10,mauve},
            {P(18,87*s,143),8,pink},{P(17,99*s,148),6,mauve},
            {P(18,108*s,140),4,grape},{P(21,106*s,131),0,ink}},10);
        for(int j=0;j<5;++j)
        {
            P pad(28+5*FMath::Sin(j*.68),s*(83+10*FMath::Sin(.87*j)),59+j*17);
            double r=8-j*.8;
            arms.Ball(pad,P(.54,1,1)*r,pink,8,4);
            arms.Disc(pad+Fwd*(r*.55),Fwd,r*.56,0x95286f,8);
        }
        Eye(m,P(48,22*s,115+s*3),s,17,20,0x1eacbc,s>0 ? 15 : 4);
        Brow(m,P(60,5*s,123+s*3),s,40,6.7,s>0 ? 18 : 11,navy);
        m.Hoop(P(15,58*s,100),Fwd,11,3.1,Honey,12);
        for(int j=0;j<3;++j)
            m.Ball(P(43-j*5.7,s*(35+j*6),95+j*4),P(3.6-j*.45),pink,7,4);
    }
    m.Tube(P(40,0,83),P(69,0,83),22,16,grape,14);
    m.Hoop(P(69,0,83),Fwd,16,6.7,pink,16);
    m.Disc(P(70,0,83),Fwd,13,Plum,14);
    m.Disc(P(71,0,80),Fwd,7.5,0x7e255d,12);

    // Fold up both sides of the bicorne, leaving a crest for the insignia.
    Turn(m,{{143,0,0,navy},{150,51,58,navy},{171,52,58,navy},
        {191,45,39,denim},{200,36,26,navy},{204,0,0,denim}},16);
    m.Hoop(Up(149),Up(1),54,6,0xc62252,18);
    for(int s : {-1,1})
    {
        P top[]={P(54*s,0,210),P(51*s,23,206),P(47*s,40,188),
            P(35*s,59,178),P(18*s,77,179),P(0,91,189)};
        for(int j : {-1,1})
        {
            for(int k=0;k<5;++k)
            {
                auto upper=[&](int i){ return top[i]*P(1,j,1); };
                auto lower=[&](int i)
                {
                    P p=upper(i);
                    return P(p.X*.99,p.Y*.91,149+i*i*.96);
                };
                m.Quad(lower(k),lower(k+1),upper(k+1),upper(k),navy,denim,Fwd*s);
                m.Quad(upper(k),upper(k+1),lower(k+1),lower(k),navy,navy,-Fwd*s);
                m.Link(upper(k),upper(k+1),4,Honey,7);
                m.Link(lower(k),lower(k+1),2.1,0xcb681c,6);
            }
        }
    }
    for(int s : {-1,1})
    {
        m.Link(P(56,17*s,175),P(56,-17*s,159),2.6,Ivory,6);
        for(int z : {159,175}) m.Ball(P(56,17*s,z),P(3.6),Snow,7,4);
    }
    m.Ball(P(57,0,186),P(6,15,12),Snow,12,6);
    m.Box(P(59,0,175),P(3,8.5,5),Ivory);
    for(int s : {-1,1}) m.Ball(P(62,6*s,185),P(2,4.2,5),navy,8,5);
    Blade(m,P(23,57,176),P(17,66,204),P(5,89,217),14,0xe22b53,0xff9b72);
    Buckle(m,P(39,58,181),10,Rose);
}

void TickTock(Batch& m,Batch& mitts)
{
    constexpr Color wool=0xda193b,blue=0x234068,copper=0xc66f2b,ice=0xd4faff;
    Turn(m,{{0,0,0,0x8dc5f2},{0,31,33,0x9bd4ff},{12,42,43,0xc0e8ff},
        {34,46,48,ice},{54,42,44,Snow},{70,32,35,Snow},{76,0,0,ice}});
    m.Ball(Up(100),P(35,38,33),Snow,16,8);
    m.Hoop(Up(72),Up(1),32,9,wool,18);
    m.Hoop(Up(76),Up(1),32,5,0xfd3a36,18);
    m.Ball(P(17,-31,73),P(10,11,10),wool);
    Blade(m,P(15,-33,72),P(11,-49,57),P(9,-49,33),10,wool,0xff4d40);
    Blade(m,P(15,-33,72),P(10,-57,71),P(4,-75,59),8,wool,0xfc392e);

    // An oversized pocket watch set into the lower snowball.
    P dial(49,0,36);
    m.Tube(dial-Fwd*11,dial,25,27,copper,18);
    m.Hoop(dial,Fwd,24,3.5,Honey,18);
    m.Disc(dial+Fwd,Fwd,22,Ivory,18);
    for(int j=0;j<12;++j)
    {
        double t=UE_DOUBLE_TWO_PI*j/12;
        P n(0,FMath::Sin(t),FMath::Cos(t));
        m.Link(dial+Fwd*2+n*15.5,dial+Fwd*2+n*20,j%3?1:1.8,blue,5);
    }
    m.Link(dial+Fwd*3,dial+P(3,-11,10),2,blue,6);
    m.Link(dial+Fwd*4,dial+P(4,9,6),2.4,blue,6);
    m.Ball(dial+Fwd*5,P(3.6),wool,8,4);

    m.Tube(Up(124),Up(129),42,42,blue,16);
    m.Tube(Up(128),Up(131),42,39,Honey,16);
    m.Tube(Up(129),Up(160),26,31,blue,14);
    m.Tube(Up(131),Up(140),26.9,28.2,wool,14);
    m.Tube(Up(158),Up(164),32,33,copper,14);
    m.Hoop(Up(163),Up(1),31,2.4,Honey,14,5);
    Buckle(m,P(28,0,141),9,0x19ccd8);
    P stem(-9,25,127),end(-9,56,144);
    m.Tube(stem,end,5,4,copper,8);
    for(int s : {-1,1})
    {
        m.Hoop(end+P(0,-s*4.1,s*7.2),Fwd,8.5,3.4,Honey,10);
        P elbow(0,s*54,66),hand(4,72*s,95+s*8);
        mitts.Link(P(0,27*s,56),elbow,6,blue);
        mitts.Ball(elbow,P(8),copper,8,5);
        mitts.Link(elbow,hand,5.5,blue);
        mitts.Hoop(hand-(hand-elbow).GetSafeNormal()*12,hand-elbow,10,4,ice,10);
        mitts.Ball(hand,P(12,13,16),wool,10,6,FRotator(0,0,s*16));
        mitts.Ball(hand+P(5,-s*9,0),P(7),0xff3c40,8,5);
        Spark(mitts,hand+Fwd*12.4,Across*5.6,Up(8),Ivory);
    }
    Eye(m,P(31,13,106),1,9.2,11,0x507bbc);
    Brow(m,P(37,4,110),1,22,3.1,10,blue);
    // The other eye is a toothed brass monocle with a blue glass lens.
    P lens(35,-14,106);
    for(int j=0;j<10;++j)
    {
        double t=j*UE_DOUBLE_TWO_PI/10;
        m.Box(lens+P(0,14*FMath::Sin(t),14*FMath::Cos(t)),P(3,2.6,3),copper,FRotator(0,0,j*36));
    }
    m.Hoop(lens,Fwd,12,3.2,Honey,12);
    m.Ball(lens,P(4,11,11),0x0f537b,12,6);
    m.Ball(lens+Fwd*3,P(2,5,8),0x32edff,9,5);
    m.Ball(lens+P(5,2,3),P(1.4,2.5,2.5),Snow,7,4);
    m.Tube(P(31,0,99),P(63,4,94),7.6,0,0xff7519,9);
    for(int j=-3;j<=3;++j)
        m.Ball(P(32-.32*j*j,5.25*j,87+.61*j*j),P(2.3),Plum,7,4);
}

void IceSpire(Batch& m,P base,P tip,double r)
{
    P dir=(tip-base).GetSafeNormal(),u,v;
    dir.FindBestAxisVectors(u,v);
    P crown=base+(tip-base)*.66;
    for(int j=0;j<5;++j)
    {
        auto edge=[&](int k){return (u*FMath::Cos(k*UE_DOUBLE_TWO_PI/5)+v*FMath::Sin(k*UE_DOUBLE_TWO_PI/5))*r;};
        P a=edge(j),b=edge(j+1);
        Color c=j%2 ? 0x53d7ff : 0x9cffff;
        m.Quad(base+a,base+b,crown+b*.73,crown+a*.73,0x2781cc,c,a+b);
        m.Face(crown+a*.73,crown+b*.73,tip,j%2 ? Snow : c,dir);
    }
}

void Mammoth(Batch& m,Batch& trunk)
{
    constexpr Color fur=0x294687,blue=0x387ac2,wool=0x64b9e3,ice=0xbafaff;
    Turn(m,{{31,0,0,fur,-12},{39,47,45,fur,-13},{65,72,65,fur,-14},
        {101,84,76,0x305b9c,-15},{136,79,72,blue,-19},
        {162,59,57,blue,-22},{181,32,36,wool,-23},{186,0,0,wool,-24}},18);
    for(int s : {-1,1})
    {
        for(int j : {-1,1})
        {
            P foot(j*49-8,s*43,0);
            m.Tube(foot,foot+Up(89),26,23,fur,11);
            m.Hoop(foot+Up(26),Up(1),24,5,wool,11);
            for(int k=-1;k<=1;++k)
            {
                P toe=foot+P(21-6*k*k,k*14,8);
                m.Ball(toe,P(8,8.5,8),ice,8,4);
            }
            for(int k=-1;k<=1;++k)
            {
                P a=foot+P(k*14,11*s,78);
                Curl(m,{{a,12,0x305b9c},{a+P(1,9*s,-16),11,blue},
                    {a+P(3,12*s,-28),7,blue},{a+P(5,14*s,-42+5*k*k),0,wool}},7);
            }
        }
        IceSpire(m,P(-21,34*s,150),P(-35,48*s,202),17);
        IceSpire(m,P(-57,16*s,144),P(-83,29*s,189),15);
        m.Ball(P(16,66*s,131),P(18,31,45),fur,12,7,FRotator(0,0,-24*s));
        m.Ball(P(26,69*s,130),P(12,25,36),0x6877bc,12,6,FRotator(0,0,-24*s));
        m.Hoop(P(31,80*s,102),Fwd,10,3,Honey,12,5);
    }
    IceSpire(m,P(-14,0,161),P(-27,0,221),20);
    m.Ball(P(37,0,128),P(51,62,60),blue,16,9);
    for(int s : {-1,1})
    {
        for(int j=0;j<3;++j)
        {
            P a(33+j*6,(45+j*5)*s,153-12*j);
            Curl(m,{{a,13,blue},{a+P(10,s*8,-20),13,blue},
                {a+P(15,s*12,-38),8,wool},{a+P(17,s*15,-49),0,ice}},7);
        }
        Eye(m,P(81,24*s,132),s,14,16,0xeb5824,12,Lemon);
        Brow(m,P(93,7*s,137),s,39,7.4,16,fur);
        P base(66,35*s,106);
        m.Ball(base,P(21,21,19),fur,10,6);
        Curl(m,{{base,15,0xffcf87},{P(82,44*s,80),14,Ivory},
            {P(93,59*s,66),12,Snow},{P(98,76*s,65),10,Snow},
            {P(98,88*s,78),8,ice},{P(94,92*s,100),5,ice},{P(86,91*s,123),0,Snow}},10);
        m.Hoop(P(74,40*s,93),P(16,9*s,-26),15,3.7,Honey,10,5);
        Blade(m,P(27,24*s,175),P(57,37*s,172),P(75,50*s,143),20,wool,ice);
        Blade(m,P(38,7*s,178),P(68,17*s,171),P(80,23*s,146),17,0x78ccfa,ice);
    }
    Gem(m,P(73,0,164),14,21,0x1e58c3,0x39fafa);
    // The whole prehensile trunk swings as one piece below the brow.
    Curl(trunk,{{P(66,0,127),23,fur},{P(84,0,111),21,blue},
        {P(89,0,84),17,blue},{P(94,2,60),15,wool},
        {P(99,10,46),14,blue},{P(104,24,47),12,wool},
        {P(110,29,59),13,ice}},12);
    for(int j=0;j<3;++j)
        trunk.Hoop(P(86+j*2.6,0,103-j*13),P(.21,0,-1),19-j*1.65,1.6,fur,12,5);
    P snout(110,29,59), axis=P(6,5,12).GetSafeNormal();
    trunk.Hoop(snout,axis,11,3,ice,12,5);
    for(int s : {-1,1}) trunk.Disc(snout+axis+P(0,5*s,-2*s),axis,3.7,fur,8);
    Curl(m,{{P(-84,0,109),6,blue},{P(-96,4,82),4,fur},{P(-95,12,54),5,fur},{P(-88,21,35),0,wool}});
}

void Scorpion(Batch& m,Batch& claws)
{
    constexpr Color sand=0xf79425,bronze=0x9b4131,aqua=0x2cfbcc,violet=0x582266,amethyst=0x974498;
    // Place the tail off-axis so the arched sting is visible head-on.
    const P chain[]={P(-30,0,40),P(-48,18,62),P(-55,29,87),P(-53,34,113),
        P(-39,29,135),P(-19,14,148),P(0,-8,148),P(13,-27,141)};
    for(int k=0;k<7;++k)
    {
        P p=chain[k],d=chain[k+1]-p;
        double r=16-.8*k;
        m.Tube(p,p+d,r*.87,r*.79,violet,9);
        m.Ball(p+d*.52,P(d.Size()*.57,r,r),k%2?sand:Honey,10,5,d.Rotation());
        m.Hoop(p+d*.79,d,r*.87,2.1,bronze,9,5);
    }
    P sting=chain[7];
    m.Ball(sting,P(19,18,20),violet,10,6);
    m.Hoop(sting+P(2,-6,-5),P(5,-8,-12),17,3.6,Honey,10,5);
    Curl(m,{{P(16,-34,136),13,0x00958b},{P(22,-45,128),11,aqua},
        {P(29,-48,115),7,0x88ffd3},{P(35,-43,99),0,Lemon}});
    Gem(m,P(32,-26,145),6,9,0x00758b,aqua);

    m.Ball(P(-13,0,46),P(49,42,32),violet,14,7);
    for(int j=0;j<3;++j)
        m.Ball(P(-39+17*j,0,49+4*j),P(19,32+5*j,25),j%2 ? amethyst : violet,12,6);
    for(int s : {-1,1})
    {
        for(int j=0;j<4;++j)
        {
            double x=j*23-43;
            P hip(x*.74,23*s,37),elbow(x,s*(44+6*j),33+j),foot(x*1.42,s*(49+11*j),0);
            m.Tube(hip,elbow,7,5,violet,7);
            m.Ball(elbow,P(8),sand,7,4);
            Curl(m,{{elbow,6,bronze},{elbow+P(j*3-4,8*s,-11),5,Honey},{foot,0,Plum}},6);
        }
        P hand(44,62*s,51),elbow(13,53*s,47);
        claws.Link(P(7,27*s,47),elbow,9,amethyst);
        claws.Link(elbow,hand,11,violet);
        claws.Hoop(P(30,58*s,49),hand-elbow,12,3,aqua,9,5);
        claws.Ball(hand,P(18,20,16),sand,10,6);
        Curl(claws,{{P(40,70*s,49),13,bronze},{P(46,79*s,62),12,sand},
            {P(52,78*s,83),10,Honey},{P(56,66*s,100),5,Lemon},{P(56,55*s,109),0,Ivory}},7);
        Curl(claws,{{P(48,51*s,51),10,bronze},{P(57,46*s,66),8,sand},
            {P(62,52*s,82),5,Honey},{P(61,52*s,94),0,Ivory}},7);
        claws.Tube(P(52,77*s,77),P(55,63*s,71),6,0,Lemon,6);
        Gem(claws,P(62,63*s,51),7,10,0x006086,aqua);
    }
    m.Ball(P(25,0,59),P(36,47,32),amethyst,14,7);
    m.Ball(P(36,0,55),P(30,43,26),violet,14,7);
    for(int s : {-1,1})
    {
        // Two principal eyes and two tiny jewel-like secondary eyes.
        m.Ball(P(61,15*s,62),P(8,14,10),Lemon,12,6,FRotator(0,15*s,-22*s));
        m.Ball(P(68,14*s,62),P(2.8,4.9,8.4),Plum,9,5);
        m.Ball(P(70,15*s,65),P(1.6),Snow,6,4);
        m.Ball(P(53,32*s,62),P(4.5),aqua,8,5);
        Brow(m,P(69,3*s,64),s,32,5,16,Plum);
        Curl(m,{{P(46,18*s,43),9,Plum},{P(60,16*s,38),8,bronze},
            {P(68,12*s,30),5,Ivory},{P(70,5*s,24),0,Lemon}},7);
        Blade(m,P(11,14*s,73),P(15,35*s,86),P(2,44*s,108),13,bronze,Honey);
    }
    m.Ball(P(24,0,82),P(27,34,11),0x009a93,12,6);
    m.Hoop(P(25,0,83),Up(1),27,3,Honey,14,5);
    Gem(m,P(56,0,84),11,14,0x007678,aqua);
}

void Dragon(Batch& m,Batch& wings)
{
    constexpr Color scale=0x55253d,scute=0x32223b,red=0xc92431,flame=0xff5c14,fire=0xff9f0c;
    Curl(m,{{P(-29,0,58),28,scale},{P(-62,12,48),22,red},
        {P(-87,38,45),16,scale},{P(-93,64,54),12,red},
        {P(-87,79,74),8,scale},{P(-82,84,91),4,flame}},10);
    Blade(m,P(-85,81,78),P(-80,87,100),P(-73,76,133),16,flame,Lemon);
    Blade(m,P(-82,83,81),P(-78,99,96),P(-68,102,115),9,red,fire);
    Turn(m,{{22,0,0,scute},{28,36,44,scute},{52,56,62,scale},
        {83,55,64,red},{109,45,57,red},{134,34,43,scale},{139,0,0,scute}},18);

    // A hot iron grille over a lemon-to-orange furnace belly.
    Batch grille;
    Turn(grille,{{30,0,0,scute},{36,46,43,scute},{47,46,42,scute},
        {54,41,37,scute},{55,40,36,flame},{64,30,27,fire},
        {68,17,15,Lemon},{69,0,0,Lemon}},16);
    m.Add(grille,Up(76),FRotator(-90,0,0));
    for(int j=-2;j<=2;++j)
    {
        double height=j*13,w=37*FMath::Sqrt(1-height*height/(41*41));
        auto rail=[&](double u)
        {
            double t=u*u*w*w/(37*37)+height*height/(41*41);
            return P(70-8*t-6*t*t,u*w,76+height);
        };
        Curl(m,{{rail(-1),3,scale},{rail(-.69),3.4,scale},{rail(-.34),3.6,scute},
            {rail(0),3.6,scute},{rail(.34),3.6,scute},{rail(.69),3.4,scale},{rail(1),3,scale}},7);
    }
    for(int s : {-1,1})
    {
        m.Ball(P(-4,47*s,42),P(36,30,35),scale,12,6);
        m.Ball(P(17,48*s,17),P(36,26,17),red,12,6);
        for(int j=-1;j<=1;++j)
            m.Tube(P(39-j*j*5,(48+j*13)*s,16),P(61-j*j*5,(48+15*j)*s,4),9,0,Ivory,7);
        m.Tube(P(1,42*s,113),P(30,72*s,82),18,14,scale,10);
        m.Hoop(P(26,68*s,87),P(29,30*s,-31),16,4,fire,10);
        m.Ball(P(41,71*s,73),P(19,18,19),red,10,6);
        for(int j=-1;j<=1;++j)
            m.Tube(P(52,(71+j*10)*s,71),P(65,(71+j*12)*s,56),6,0,Lemon,6);

        // Pleats in the membrane run from the wrist to the scalloped edge.
        P root(-28,28*s,98),wrist(-27,86*s,176);
        P rib[]={P(-17,42*s,78),P(-33,57*s,100),P(-48,76*s,69),
            P(-50,86*s,102),P(-51,107*s,89),P(-38,105*s,121),P(-24,118*s,121)};
        for(int j=0;j<6;++j)
        {
            wings.Face(wrist,rib[j],rib[j+1],j%2 ? flame : red,Fwd,true);
            if(!(j%2)) wings.Tube(wrist,rib[j],5,2.5,scute,7);
        }
        wings.Face(root,rib[0],wrist,flame,Fwd,true);
        Curl(wings,{{root,11,scale},{P(-18,64*s,161),8,red},{wrist,7,scale},
            {P(-25,106*s,156),6,scale},{rib[6],3,scute}},8);
        wings.Tube(wrist,P(-23,93*s,196),7,0,Lemon,7);
    }

    m.Ball(P(20,0,146),P(54,59,46),red,16,9);
    m.Ball(P(60,0,125),P(41,46,18),scale,14,7);
    m.Ball(P(68,0,131),P(36,42,14),Plum,14,7);
    m.Ball(P(72,0,145),P(33,42,20),0xf14424,14,7);
    for(int s : {-1,1})
    {
        Curl(m,{{P(0,34*s,167),18,scute},{P(-5,49*s,183),14,scale},
            {P(-15,58*s,203),9,fire},{P(-32,58*s,220),0,Lemon}},9);
        for(int j=0;j<2;++j)
        {
            P p(9+j*9,48*s,155-j*21);
            m.Tube(p,p+P(-16,33*s,18-j*8),14,0,scute,7);
        }
        m.Ball(P(65,24*s,166),P(10,15,16),Lemon,12,7,FRotator(0,16*s,-17*s));
        m.Ball(P(73,23*s,166),P(4,5,13),Plum,10,6);
        m.Ball(P(76,24*s,170),P(2.5),Snow,7,4);
        Brow(m,P(77,4*s,170),s,44,7,19,scute);
        P nose(96,16*s,153);
        m.Ball(nose,P(8,9,6),red,10,5,FRotator(15,21*s,0));
        m.Ball(nose+P(5,2*s,2),P(3,5,3.2),Plum,9,5,FRotator(15,21*s,0));
        m.Tube(P(89,28*s,139),P(93,29*s,119),6.5,0,Ivory,7);
        m.Tube(P(100,12*s,136),P(101,13*s,125),5,0,Snow,6);
        m.Tube(P(87,36*s,122),P(93,40*s,143),7,0,Lemon,7);
    }
    for(int j=0;j<4;++j)
    {
        P a(17-16*j,0,180-7*j*j);
        m.Tube(a,a+P(-15,0,26),12,0,fire,7);
    }
    m.Ball(P(53,0,178),P(9,11,15),scute,10,6,FRotator(30,0,0));
    Gem(m,P(61,0,179),9,13,0xd53015,Lemon);
}

void Drone(Batch& m,Batch& rotor)
{
    constexpr Color hull=0xff741d,metal=0x2d3150,aqua=0x28ffdf,teal=0x00899b;
    Batch balloon;
    Turn(balloon,{{-78,0,0,metal},{-73,14,18,teal},{-54,29,41,hull},
        {-40,36,49,Honey},{-39,36,49,Ivory},{-29,40,53,Snow},{-28,40,53,hull},
        {-4,44,57,Honey},{24,42,54,hull},{25,42,54,Ivory},
        {35,38,51,Snow},{36,38,51,hull},{52,30,43,0xfe8022},{65,0,0,hull}},18);
    m.Add(balloon,Up(97),FRotator(-90,0,0));
    m.Ball(P(-3,0,38),P(45,33,24),teal,12,6);
    m.Ball(P(0,0,39),P(46,34,16),metal,12,6);
    Batch visor;
    Turn(visor,{{30,0,0,teal},{39,36,47,teal},{51,37,48,teal},
        {57,33,46,teal},{58,33,46,metal},{62,31,43,metal},{63,30,42,0x151835},
        {73,22,32,0x141830},{79,12,17,0x151835},{81,0,0,0x151835}},18);
    m.Add(visor,Up(94),FRotator(-90,0,0));
    for(int s : {-1,1})
    {
        Curl(m,{{P(-43,23*s,11),4,metal},{P(-33,23*s,4),4,metal},
            {P(29,23*s,4),4,metal},{P(42,23*s,13),4,Honey}},8);
        for(int j : {-1,1}) m.Link(P(23*j,23*s,4),P(18*j,17*s,31),3.5,Honey,7);
        Blade(m,P(-40,21*s,96),P(-64,42*s,103),P(-88,61*s,108),20,teal,0x56e5e2);
        m.Link(P(-5,15*s,43),P(0,62*s,58),7,metal);
        P pod(0,61*s,62);
        m.Tube(pod-Fwd*24,pod+Fwd*16,12,17,hull,10);
        m.Hoop(pod+Fwd*16,Fwd,15,3.4,Honey,12);
        m.Disc(pod+Fwd*17,Fwd,13,metal,12);
        m.Disc(pod+Fwd*18,Fwd,9,aqua,10);
        m.Ball(pod+Fwd*19,P(5),Snow,8,4);
        for(int j=-1;j<=1;++j)
            m.Ball(P(j*15,(56-2*j*j)*s,98),P(3.8),Ivory,7,4);

        // Angry wedge-shaped eyes and little scan lines on the dark glass.
        Curl(m,{{P(79,6*s,94),2,aqua},{P(79,13*s,96),5,aqua},
            {P(75,22*s,101),6,aqua},{P(69,32*s,108),2,aqua}},7);
        m.Tube(P(79,15*s,89),P(76,26*s,94),1.6,1.6,0x1abed8,5);
        m.Ball(P(51,44*s,94),P(10),Honey,8,5);
    }
    for(int j=-2;j<=2;++j) m.Box(P(80-j*j*.5,j*5,83),P(1.5,1.4,2.5-j*j*.25),aqua);
    Blade(m,P(-49,0,116),P(-65,0,131),P(-83,0,147),17,teal,aqua,Across);
    m.Tube(Up(132),Up(148),14,10,metal,10);
    m.Tube(Up(146),Up(155),7,7,Honey,10);
    rotor.Ball(Up(154),P(13,13,10),hull,12,6);
    rotor.Ball(Up(161),P(7,7,5),Lemon,9,5);
    for(int k=0;k<3;++k)
    {
        double t=UE_DOUBLE_TWO_PI*k/3+.37;
        P dir=Ray(t),side=Ray(t+UE_DOUBLE_PI*.5);
        // Pitched blades show their broad surface even from a low camera.
        auto at=[&](double length,double w){return Up(154+w*.43)+dir*length+side*(w-length*.09);};
        const double r[]={6,44,66,73,82},width[]={4,13,12,11,7};
        constexpr Color paint[]={metal,teal,Ivory,hull};
        for(int j=0;j<4;++j)
        {
            P a=at(r[j],-width[j]),b=at(r[j],width[j]);
            P c=at(r[j+1],width[j+1]),d=at(r[j+1],-width[j+1]);
            rotor.Quad(a,b,c,d,paint[j],paint[j],Up(1));
            rotor.Quad(d,c,b,a,paint[j],paint[j],Up(-1));
            rotor.Link(a,d,1.6,paint[j],5);
        }
    }
}

void Thunderbird(Batch& m,Batch& wings)
{
    constexpr Color navy=0x1c2255,blue=0x264dc7,sky=0x00bdea,cloud=0xcafbff;
    for(int s : {-1,1})
    {
        for(int j=0;j<3;++j)
        {
            P end(-104+6*j,(20+j*23)*s,13+11*j);
            Blade(m,P(-20,12*s,94),P(-70,(13+14*j)*s,53),end,20,navy,j==1 ? sky : blue,Up(1));
        }
        m.Link(P(-3,22*s,61),P(9,27*s,21),11,0xe58b0f,9);
        m.Hoop(P(7,26*s,31),Up(1),11,4,Lemon,10);
        m.Ball(P(16,28*s,12),P(24,20,12),Honey,10,6);
        for(int j=-1;j<=1;++j)
        {
            P toe(26,(29+j*11)*s,11);
            Curl(m,{{toe,7,Honey},{toe+P(13,j*5*s,0),6,Honey},
                {toe+P(21,j*7*s,-2),4,navy},{toe+P(24,j*8*s,-11),0,Soot}},7);
        }
    }
    Turn(m,{{34,0,0,navy},{41,31,35,navy},{68,48,54,blue},
        {91,49,54,sky},{113,40,45,blue},{132,0,0,navy}});
    for(int s : {-1,1})
    {
        P root(-5,31*s,93),elbow(-19,72*s,112),wrist(-11,86*s,149);
        Curl(wings,{{root,22,navy},{elbow,21,blue},{wrist,10,sky},
            {P(-15,98*s,163),0,cloud}},9);
        // Each primary feather has a folded blue vane and a light tip.
        for(int j=0;j<6;++j)
        {
            P base(-20,52*s,84+6*j);
            P tip(-27+j*3,s*(96+9*j-1.1*j*j),40+29*j);
            P bend(-10,s*(81+j*3),74+15*j);
            Blade(wings,base,bend,tip,16,navy,j%2 ? blue : sky);
            Blade(wings,P(-29,54*s,91+6*j),P(-37,(76+2*j)*s,82+13*j),
                P(-27,(93+3*j)*s,56+21*j),13,navy,blue,-Fwd);
        }
        for(int j=0;j<4;++j)
            Blade(wings,P(-4,49*s,93+5*j),P(6,(69+3*j)*s,91+12*j),
                P(1,(93+4*j)*s,71+27*j),12,blue,sky);

        // The bright zigzag is cut across the leading edge of each wing.
        P p(12,55*s,91),q(11,85*s,118),r(9,74*s,119),t(5,110*s,167);
        wings.Face(p,q,r,Lemon,Fwd,true);
        wings.Face(q,r,t,Honey,Fwd,true);
        wings.Face(p,P(9,75*s,106),r,Honey,Fwd,true);

        for(int j=0;j<3;++j)
        {
            P top(32-j*8,(9+j*14)*s,117);
            Blade(m,top,top+P(13,5*s,-18),top+P(19-j*5,11*s,-49+j*9),15,cloud,Snow);
        }
    }
    Blade(m,P(39,0,110),P(51,0,86),P(50,0,56),19,cloud,Snow);
    m.Hoop(Up(109),Up(1),42,5,Honey,14);
    Buckle(m,P(47,0,108),13,0x00c1e3);
    m.Ball(P(5,0,145),P(49,55,42),navy,16,8);
    m.Ball(P(-3,0,162),P(47,54,31),blue,14,7);
    for(int s : {-1,1})
    {
        Blade(m,P(-13,8*s,160),P(-21,28*s,190),P(-33,58*s,212),18,blue,sky);
        Blade(m,P(-14,19*s,156),P(-17,49*s,174),P(-29,72*s,187),14,navy,sky);
        for(int j=0;j<3;++j)
        {
            P root(26-j*5,29*s,144-9*j);
            Blade(m,root,root+P(2,19*s,0),root+P(-15,39*s,11-10*j),12,sky,cloud);
        }
        Eye(m,P(48,19*s,152),s,15,16,0x7033c9,19,Lemon);
        Brow(m,P(59,4*s,157),s,43,6,17,cloud);
        Blade(m,P(51,24*s,164),P(42,43*s,178),P(12,67*s,193),8,cloud,Snow);
    }
    Blade(m,P(10,0,171),P(2,0,199),P(-13,0,223),17,Honey,Lemon);
    m.Ball(P(37,0,177),P(10,12,17),navy,10,6,FRotator(24,0,0));
    Gem(m,P(46,0,179),10,15,0xff5e13,Lemon);

    m.Ball(P(53,0,128),P(19,20,9),0xf28212,10,5);
    Curl(m,{{P(42,0,140),19,Honey},{P(58,0,142),18,Lemon},
        {P(72,0,137),12,Honey},{P(78,0,127),6,0xff9016},{P(75,0,117),0,Bronze}},9);
    for(int s : {-1,1}) m.Ball(P(65,11*s,151),P(3.2,2.1,2.1),Bronze,7,4);
}

void Lantern(Batch& m,Batch& hands)
{
    constexpr Color iron=0x31204b,rim=0x814ab1,glow=0xcafe99,ghost=0x48ffd2,teal=0x058daa;
    Curl(m,{{P(-4,0,41),15,teal},{P(-5,0,27),12,ghost},
        {P(-8,10,16),8,0xbffff3},{P(-13,9,7),5,ghost},{P(-15,-3,0),0,teal}});
    Turn(m,{{32,0,0,iron},{37,30,30,iron},{43,41,41,rim},{49,39,39,iron},
        {53,32,32,teal},{62,42,42,ghost},{79,47,47,glow},{94,47,47,glow},
        {111,40,40,ghost},{117,33,33,teal},{121,42,42,iron},{126,41,41,rim},
        {139,17,17,iron},{142,10,10,rim},{142,0,0,iron}},18);
    m.Hoop(Up(146),Fwd,16,4,Honey,14);
    m.Hoop(Up(121),Up(1),43,3.5,iron,18);
    m.Hoop(Up(47),Up(1),40,3.3,iron,18);
    for(int z : {42,126}) m.Hoop(Up(z),Up(1),41,1.65,Honey,18,5);
    for(int k=1;k<6;++k)
    {
        double t=k*UE_DOUBLE_TWO_PI/6;
        Curl(m,{{Ray(t,34,48),4,rim},{Ray(t,44,64),3.5,iron},
            {Ray(t,48,86),3,iron},{Ray(t,43,108),3.5,iron},{Ray(t,34,120),4,rim}},6);
        m.Ball(Ray(t,46,88),P(5.7),Honey,7,4);
    }
    for(int s : {-1,1})
    {
        m.Ball(P(42,17*s,96),P(7,13.7,16),iron,12,6,FRotator(0,s*24,-s*22));
        m.Ball(P(47,16*s,97),P(5,6,10),0xffb325,10,6);
        m.Ball(P(50,15*s,98),P(3.2,3.2,7),Snow,8,5);
        Brow(m,P(50,4*s,101),s,31,4.8,14,iron);
        P palm(21,s*64,73);
        Curl(hands,{{P(0,37*s,82),8,teal},{P(3,50*s,67),9,ghost},{palm,11,ghost}},9);
        hands.Hoop(palm+P(-6,-4*s,-2),P(1,s,.3),11,3.2,iron,10,5);
        hands.Ball(palm,P(14,13,14),ghost,10,6);
        for(int j=-1;j<=1;++j)
        {
            P p=palm+P(5,j*8*s,4);
            Curl(hands,{{p,5.7,ghost},{p+P(1,3*j*s,12),5.2,0xaeffda},
                {p+P(3,6*j*s,20-j*j*3),3.5,glow},{p+P(9,5*j*s,25-j*j*4),0,Snow}},7);
        }
        Curl(hands,{{palm+Fwd*6,6,ghost},{palm+P(15,-5*s,4),5,glow},
            {palm+P(21,-6*s,13),0,Snow}},7);
        Blade(m,P(5,28*s,122),P(6,39*s,132),P(1,46*s,145),8,iron,rim);
    }
    // Sawtooth grin wrapped around the glass rather than a floating plane.
    auto grin=[](int k,bool lower)
    {
        double t=k*.13;
        double z=67+k*k*.17+(lower ? -4.7 : 4.7)+(k%2 ? 2.3 : -1.6);
        double radius=z<79 ? 47-(79-z)*.294 : 47;
        return Ray(t,radius+1.5,z);
    };
    for(int k=-5;k<5;++k)
        m.Quad(grin(k,true),grin(k+1,true),grin(k+1,false),grin(k,false),iron,Plum,Fwd);
    Gem(m,P(47,0,124),7,11,0xda417c,0xff94df);
    Gem(m,P(42,0,45),6,8,0x05698e,ghost);
}

void Nightshade(Batch& m,Batch& arms)
{
    constexpr Color bark=0x471738,root=0x771548,beet=0xb22057,coat=0x3e1e76,lining=0xcb2247;
    constexpr Color vine=0x135048,leaf=0x15955c,acid=0xb5ff39;
    // Root toes, a bell-shaped velvet mantle and its double gold hem.
    const Ring robe[]={{16,0,0,Plum,-9},{18,63,72,Plum,-9},{24,63,71,Honey,-9},
        {27,61,69,coat,-8},{54,50,58,0x6831a1,-7},{91,43,53,coat,-4},
        {107,50,64,coat,-5},{115,0,0,lining,-5}};
    Turn(m,robe,20);
    // Lay the inset and its piping onto the same rings as the fabric.
    auto panel=[&](int row,double u)
    {
        const Ring& r=robe[row];
        double angle=u*(.94-r.z*.0056);
        return P(r.x+(r.depth+1.5)*FMath::Cos(angle),(r.width+1.5)*FMath::Sin(angle),r.z);
    };
    for(int row=2;row<6;++row)
    {
        for(int k=-4;k<4;++k)
        {
            double a=k*.25,b=(k+1)*.25;
            m.Quad(panel(row,a),panel(row,b),panel(row+1,b),panel(row+1,a),
                Blend(lining,root,(row-2)*.25),Blend(lining,root,(row-1)*.25),Fwd);
            if(row==2) m.Link(panel(row,a),panel(row,b),2.2,Honey,6);
        }
        for(int s : {-1,1}) m.Link(panel(row,s),panel(row+1,s),2.8,Honey,7);
    }
    for(int s : {-1,1})
    {
        m.Ball(P(23,s*33,12),P(30,23,12),bark,12,6);
        for(int j=-1;j<=1;++j)
        {
            P toe(36,(33+12*j)*s,10);
            Curl(m,{{toe,9,root},{toe+P(13,3*j*s,-3),7,bark},{toe+P(28,6*j*s,-6),0,Plum}},7);
        }
        Blade(m,P(-56,0,62),P(-57,13*s,75),P(-50,24*s,85),7,Honey,Lemon,-Fwd);
        Blade(m,P(-64,0,42),P(-59,11*s,52),P(-55,0,67),8,lining,Rose,-Fwd);
        for(int j=0;j<3;++j)
        {
            P p(-30+18*j,(29+10*j)*s,96+3*j);
            Blade(m,p,p+P(-15,22*s,28),p+P(-26,37*s,71-14*j),22,vine,leaf);
        }

        // Thorn antlers and two unfurling shoots echo the little beets.
        Curl(m,{{P(-5,32*s,137),14,vine},{P(-12,66*s,142),11,bark},
            {P(-22,79*s,158),9,vine},{P(-33,74*s,178),6,leaf},
            {P(-36,60*s,193),0,acid}},8);
        m.Tube(P(-14,67*s,145),P(-5,92*s,138),9,0,root,7);
        m.Tube(P(-24,77*s,162),P(-18,94*s,175),7,0,beet,7);
        Leaf(m,P(-18,29*s,158),P(-28,70*s,202),P(1,0,.3),13,6,vine,0x76c824,true);
    }
    m.Hoop(Up(103),Up(1),53,8,0xf6c264,18);
    m.Ball(P(4,0,139),P(53,59,48),root,18,9);
    m.Ball(P(18,0,143),P(45,54,39),beet,18,9);
    for(int s : {-1,1})
    {
        m.Ball(P(54,21*s,147),P(10,21,18),Plum,12,6,FRotator(0,s*20,-19*s));
        m.Ball(P(59,20*s,148),P(9,17,12.5),acid,12,6,FRotator(0,s*20,-19*s));
        m.Ball(P(66,18*s,148),P(4.3,5.1,11),Plum,9,6);
        m.Ball(P(69,19*s,152),P(2.1),Snow,7,4);
        Brow(m,P(69,3*s,151),s,44,7.6,22,Plum);
        Blade(m,P(55,28*s,165),P(50,46*s,171),P(20,68*s,178),9,Plum,bark);
        for(int j=0;j<3;++j)
        {
            P p(41-8*j,(27+8*j)*s,128+j*3);
            Blade(m,p,p+P(9,7*s,-13),p+P(8,13*s,-31),11,bark,root);
        }
    }
    m.Ball(P(57,0,124),P(9,28,13),Plum,14,7);
    m.Ball(P(64,0,119),P(2.8,15,5),lining,10,5);
    for(int s : {-1,1})
        m.Tube(P(62,17*s,132),P(65,15*s,117),5.4,0,Ivory,7);
    for(int j=-1;j<=1;++j)
    {
        P p(52,12*j,115);
        Curl(m,{{p,11,bark},{p+P(7,3*j,-11),9,root},
            {p+P(5,j,-23+4*j*j),6,bark},{p+P(10,-5*j,-37+10*j*j),0,Plum}},7);
    }
    Buckle(m,P(43,0,66),11,leaf);
    Gem(m,P(51,0,66),6.3,9,0x319844,acid);
    Crown(m,P(1,0,171),40,47,9,0xff3862);
    for(int s : {-1,1})
    {
        P elbow(11,70*s,71),wrist(41,79*s,s>0 ? 82 : 89);
        arms.Tube(P(-2,41*s,96),elbow,20,16,coat,10);
        arms.Tube(elbow,wrist,17,20,0x5e2c8b,10);
        arms.Hoop(wrist,wrist-elbow,18,4.5,Honey,12);
        arms.Ball(wrist+P(8,3*s,5),P(17),bark,10,6);
    }

    // A forked staff on the king's left and a grasping root hand opposite.
    P orb(51,84,157);
    arms.Tube(P(51,84,14),P(51,84,141),5.8,5,bark,9);
    for(int z : {22,122,133}) arms.Hoop(P(51,84,z),Up(1),6.4,2.8,Honey,10);
    arms.Ball(orb,P(17),0x28bc83,12,7);
    arms.Ball(orb+P(7,0,2),P(13),acid,10,6);
    Spark(arms,orb+P(20,2,4),Across*5,Up(9),Snow);
    for(int s : {-1,1})
    {
        Curl(arms,{{P(51,84,130),7,vine},{orb+P(1,16*s,-17),6,leaf},
            {orb+P(0,23*s,0),5,vine},{orb+P(1,19*s,16),4,Honey},
            {orb+P(2,9*s,25),0,Lemon}},7);
        arms.Tube(orb+P(1,22*s,2),orb+P(0,34*s,12),4,0,leaf,6);
    }
    for(int j=-1;j<=1;++j)
    {
        P knuckle(54,85,87+j*8);
        arms.Ball(knuckle,P(9,11,5),root,8,4);
        P finger(54,-82+j*9,101);
        Curl(arms,{{finger,6,root},{finger+P(5,j*4,13),5,bark},
            {finger+P(11,j*6,19-j*j*3),3.6,Honey},{finger+P(19,j*6,14-j*j*3),0,Lemon}},7);
    }
    arms.Ball(P(58,-70,96),P(9,8,8),root,8,4);
}

void Sprout(Batch& m,int variant)
{
    struct Colors { Color root,flush,scarf,trim,tip; };
    constexpr Colors family[]={
        {0x9a0d52,0xff345d,0x07598f,0x39e6df,0x98ee30},
        {0xc3360e,0xffbc1f,0x6d309a,0xff8bea,0xb7f539},
        {0xa3166a,0xff6a9f,0x047b73,0xa8f752,0x6af48e},
        {0x631588,0xc449fb,0xcb372c,0xffca26,0x58eb91}
    };
    const int i=variant&3;
    const Colors& c=family[i];
    m.Model(Part::Bulb,Up(4),P(.52,.56,.49),c.root,c.flush);
    m.Hoop(Up(14),Up(1),14.7,3.2,c.scarf,16,5);
    m.Hoop(Up(15.5),Up(1),15.9,2,c.trim,16,5);
    m.Ball(P(17,0,14.5),P(2.2,4,4),Honey,8,4);
    m.Ball(P(-17,0,15),P(4.3),c.trim,8,4);
    for(int s : {-1,1})
    {
        Blade(m,P(-16,0,15),P(-21,s*6,12),P(-21,s*10,6),4,c.scarf,c.trim,-Fwd);
        m.Ball(P(4,9*s,4),P(10,7.9,4),Ivory,9,4);
        m.Ball(P(3,9*s,6.5),P(9.7,7.9,5.7),c.scarf,10,5);
        m.Ball(P(9.6,9*s,6),P(4.6,6.3,4.1),c.trim,8,4);
        bool wave=(i==1 && s<0) || i==2;
        P hand(wave?4:6,s*(wave?26:22),wave?29:17);
        m.Link(P(1,s*16,20),hand,3.5,c.root,7);
        m.Ball(hand,P(5.6,5.1,6.1),Snow,9,5);
        m.Ball(hand+P(3.9,-s*1.3,1.6),P(2.9),Ivory,7,4);

        P e(19.3,7.35*s,30.6);
        if(i==2 || (i==1 && s<0))
        {
            Curl(m,{{e+P(2,-s*4,-1),.8,Plum},{e+P(2.6,-s*1.4,1.6),1.3,Plum},
                {e+P(1.3,2*s,1.8),1.4,Plum},{e+P(0,5*s,-1.1),.75,Plum}},6);
        }
        else Eye(m,e,s,5.5,i==3 ? 7.7 : 7.1,0x674474);
        m.Ball(P(16.7,13.4*s,24),P(2.1,4.3,2.4),i==1?0xff653d:0xff8790,8,5,FRotator(-6,37*s,0));
        m.Ball(P(18.8,13*s,24.6),P(.84),Ivory,6,4);

        double height=i==3 ? 67 : i==2 ? 59 : s<0 ? 60 : 67;
        P base(0,1.4*s,39),stem(-1,6*s,47);
        m.Tube(base,stem,2.5,1.8,c.flush,7);
        P start=stem-P(0,2*s,2),tip(-6,s*(i==3?13:24),height),normal(1,-s*.19,.51);
        Leaf(m,start,tip,normal,i==3?7:8.7,4,0x08754b,c.tip,false);
        P dir=(tip-start).GetSafeNormal();
        P ridge=(normal-dir*(dir|normal)).GetSafeNormal();
        auto vein=[&](double t){return start+(tip-start)*t+ridge*(.26+4*FMath::Sin(t*UE_DOUBLE_PI));};
        Curl(m,{{vein(0),1,c.flush},{vein(.28),.8,0xe3e657},
            {vein(.57),.58,0xe3e657},{vein(.86),0,0xecff91}},5);
    }
    if(i==2)
    {
        m.Tube(Up(39),P(3,-3,58),2.2,1.6,0x36a668,6);
        Petals(m,P(4,-3,58),Fwd,10,0xfff9c5,0xff972b,5);
    }
    if(i==3) m.Ball(P(20.6,0,22.8),P(1.7,2.2,2.9),Plum,8,5);
    else
    {
        m.Ball(P(20,0,22.5),P(2,4.5,3.3),Plum,10,5,FRotator(-12,0,0));
        m.Ball(P(21.55,0,21.4),P(.68,2.8,1.3),0xff7793,8,4);
        if(i==1) m.Ball(P(21.8,1,24),P(.6,1.2,1.4),Snow,7,4);
    }
    m.Ball(P(10,10,39.4),P(4,2,1.1),Blend(c.flush,Snow,.53),8,4,FRotator(-15,41,0));
}

void Key(Batch& m)
{
    // Chamfered gold bow. Baked bands keep it bright on an unlit pickup too.
    const P center=Up(23);
    constexpr int count=20;
    constexpr double radius[]={11.2,11.2,14,19.5,22.8,22.8};
    constexpr double depth[]={0,3.3,6,6,3.2,0};
    constexpr Color band[]={0xbb4a0b,0xf6970c,0xffdf39,0xffc124,0xffed96,0xe97a08};
    for(int s : {-1,1})
    {
        for(int j=0;j<5;++j)
        {
            auto at=[&](int a,int b)
            {
                double t=a*UE_DOUBLE_TWO_PI/count;
                return center+P(depth[b]*s,radius[b]*FMath::Cos(t),radius[b]*FMath::Sin(t));
            };
            for(int k=0;k<count;++k)
            {
                double t=(k+.5)*UE_DOUBLE_TWO_PI/count;
                P normal=Fwd*s*.7+P(0,FMath::Cos(t),FMath::Sin(t))*(j-2);
                double gleam=FMath::Max(0.,FMath::Cos(t*3-1.4));
                m.Quad(at(k,j),at(k+1,j),at(k+1,j+1),at(k,j+1),
                    Blend(band[j],Snow,.29*gleam),Blend(band[j+1],Lemon,.32*gleam),normal);
            }
        }
        for(int a : {-1,1})
            Blade(m,P(3*s,0,40),P(4*s,a*9,45),P(0,a*17,52),5.8,0xef780c,Lemon,Fwd*s);
        Spark(m,center+P(6.6*s,14,10),Across*4,Up(6),Snow);
    }
    m.Tube(Up(39),Up(55),8,0,Lemon,6);
    Gem(m,P(6,0,44),5.2,7,0x116c65,0x40ef92);
    m.Tube(Up(-55),Up(6),5.8,6.2,Honey,10);
    m.Link(P(5,1,-52),P(5,1,4),1.38,Lemon,6);
    for(int z : {1,-7,-52})
    {
        m.Tube(Up(z-2.5),Up(z+1),8.1,8.1,0xe5780e,10);
        m.Tube(Up(z),Up(z+2.6),8.5,7.6,Lemon,10);
    }
    for(int j=0;j<2;++j)
    {
        double z=-46+17*j, w=j ? 8 : 10;
        m.Box(P(0,w,z),P(4.8,w+2,5),0xec8212);
        m.Box(P(0,w,z+1),P(5,w+1.5,4),Honey);
        m.Box(P(0,2*w,z+1),P(5.4,2.8,5.6),Lemon);
    }
}
}

void BabyModel(Batch& m,int variant)
{
    cast::Sprout(m,variant);
}

void CastleKeyModel(Batch& m)
{
    cast::Key(m);
}

namespace
{
struct CastEntry
{
    const TCHAR* name;
    void (*draw)(Batch&,Batch&);
};
constexpr CastEntry Roster[]={
    {TEXT("Baron Buzzle"),cast::Baron},
    {TEXT("Cider Crusher"),cast::Crusher},
    {TEXT("Clawbeard"),cast::Corsair},
    {TEXT("Captain Inkwell"),cast::Captain},
    {TEXT("Tick Tock Frost"),cast::TickTock},
    {TEXT("Tundra Tusk"),cast::Mammoth},
    {TEXT("Sultan Sting"),cast::Scorpion},
    {TEXT("Cindermaw"),cast::Dragon},
    {TEXT("Rotor Puff"),cast::Drone},
    {TEXT("Queen Thunderplume"),cast::Thunderbird},
    {TEXT("Wick o' Wisp"),cast::Lantern},
    {TEXT("King Nightshade"),cast::Nightshade}
};
}

void BossModel(Batch& body,Batch& appendages,int id)
{
    if(id>=0 && id<int(UE_ARRAY_COUNT(Roster))) Roster[id].draw(body,appendages);
}

const TCHAR* BossName(int id)
{
    return id>=0 && id<int(UE_ARRAY_COUNT(Roster)) ? Roster[id].name : TEXT("");
}
}
