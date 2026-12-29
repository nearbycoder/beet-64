#include "GardenArt.h"
#include "BiomeArt.h"
#include "Castle.h"

namespace orchard
{
void Landscape::Backdrop(const garden::Course& c)
{
    const bool variant=index>=3 && index<garden::Hub;
    const bool castle=index==garden::Hub;
    const bool night=index==2 || index==6 || index==10 || index==15 || (index>=20 && !castle);
    double border=0;
    for(const auto& plot : c.plots) border=FMath::Max(border,double(plot.p.x+plot.extent.x));
    // An inverted sky shared by every camera. Its radius is large enough to put
    // the cloud layers, luminaries, and paper-cut mountains entirely inside.
    constexpr int sides=64;
    const double heights[]={-1.,-.21,-.02,.08,.23,.45,.71,1.};
    const Color shades[]={ink.horizon,ink.mist,ink.mist,ink.horizon,
        Blend(ink.horizon,ink.sky,.49),ink.sky,Blend(ink.sky,0x222166,.28),Blend(ink.sky,0x180f53,.44)};
    for(int j=0;j<8;j++)
    {
        double h=heights[j];
        for(int k=0;k<sides;k++)
        {
            P v=Ray(k*UE_DOUBLE_TWO_PI/sides,FMath::Sqrt(1.-h*h),h);
            sky.Vertex(v*48000,-v,shades[j]);
        }
        if(!j) continue;
        for(int k=0;k<sides;k++)
        {
            int a=(j-1)*sides+k,b=(j-1)*sides+(k+1)%sides;
            sky.Triangle(a,b,b+sides); sky.Triangle(a,b+sides,a+sides);
        }
    }
    P sun=Ray(night?.22:-.55,castle?30100:12040,night?4360:castle?13050:5220);
    sky.Disc(sun,-sun,night?1055:castle?2325:930,night?0xfff6dc:0xfffbd2,48);
    if (night)
    {
        sky.Disc(sun+P(-70,310,280),-sun,907,Blend(ink.sky,ink.horizon,.21),48);
        for(int i=0;i<326;i++)
        {
            P v=Ray(rng.FRandRange(0,6.284f),11300,rng.FRandRange(840,8600));
            double w=rng.FRandRange(6,33);
            P a,b;
            v.GetSafeNormal().FindBestAxisVectors(a,b);
            Spark(sky,v,a*w*.72,b*w, i%4?0xfffada:0x81eeff);
        }
    }
    // Staggered bands preserve a continuous horizon as the player orbits.
    for(int i=0;i<39;i++)
    {
        double t=i*UE_DOUBLE_TWO_PI/39.;
        double r=rng.FRandRange(7200,10100), h=rng.FRandRange(1090,3380);
        double w=rng.FRandRange(730,1860);
        P p(variant ? FMath::Max(3200.,border-4000) : 3200,0,garden::WaterZ-170);
        p+=Ray(t,r)*P(variant?1.46:1.,1.,1.);
        if(castle && ((p.X>2450 && FMath::Abs(p.Y)<6800) || (p.X<400 && FMath::Abs(p.Y)<3500))) continue;
        Color foot=Blend(index==0?0x298da4:index==1?0x97578d:0x463f82,ink.mist,rng.FRandRange(.19f,.54f));
        Color top=Blend(foot,ink.mist,.22);
        far.Tube(p,p+Up(h*.77),w,w*.45,foot,9,false);
        far.Tube(p+Up(h*.77),p+Up(h*.92),w*.45,w*.325,top,9,false);
        far.Tube(p+Up(h*.92),p+Up(h),w*.325,w*.18,top,9);
        if(i%3==0) far.Ball(p+P(.2*w,0,.33*h),P(w*.94,w,1.1*h),Blend(foot,ink.mist,.12),9,7,FRotator::ZeroRotator,true);
    }
    for(int i=0;i<33;i++)
    {
        double a=i*UE_DOUBLE_TWO_PI/33;
        double d=rng.FRandRange(7300,11300),z=rng.FRandRange(1300,4440);
        if (i%4==0) z=1140;
        double farScale=castle?3.2:1.9;
        P c0=Ray(a,d,z)*farScale;
        double s=rng.FRandRange(.55,1.28)*farScale;
        for (int k=-2;k<=2;k++)
        {
            double f=(3-FMath::Abs(k))*.23+.23;
            double offset=s*k*390.;
            P p=c0+Ray(a+UE_DOUBLE_HALF_PI,offset,f*s*127);
            sky.Ball(p,P(570,620,430)*s*f,ink.cloud,10,6);
        }
        sky.Ball(c0-Up(117*s),P(780,1290,136)*s,ink.cloud,12,5,FRotator(0,FMath::RadiansToDegrees(a),0));
    }
    // Each course has its own skyline. A silhouette crowns the bell island.
    if(variant) BiomeVista(*this,c);
    else if(!castle)
    {
        const P gate=Vec(c.find(garden::Thing::Bell)->p);
        const P millBase=gate+P(479,-506,-17);
        Mill(millBase,160);
        P millFoot=millBase-Up(millBase.Z-garden::WaterZ+40);
        far.Tube(millFoot,millBase,446,371,ink.rock,14);
        far.Link(millBase-Up(53),millBase,390,ink.turf,14);
    }

    // The lagoon uses cellular caustics in the water channel of the terrain shader.
    const double z=garden::WaterZ;
    water.Quad(P(-22500,-15500,z),P(22500,-15500,z),P(22500,15500,z),P(-22500,15500,z),
               ink.water,ink.water,Up(1),0);
    for(int i=0;i<1040;i++)
    {
        P p(rng.FRandRange(-4600,10700),rng.FRandRange(-5640,5640),z+rng.FRandRange(2,9));
        glints.Ball(p,P(6,rng.FRandRange(10,81),1.91),i%3==0?ink.surf:Blend(ink.water,ink.surf,.37),6,3);
    }
    if(variant) return;
    for(int j=0;j<30;j++)
    {
        double angle=j*UE_DOUBLE_TWO_PI/30;
        P p=Ray(angle,rng.FRandRange(4470,5680))+P(3200,0,z-24);
        if (castle && ((p.X>2840 && FMath::Abs(p.Y)<5950) || (p.X<400 && FMath::Abs(p.Y)<3500))) continue;
        if (FMath::Abs(p.Y)<2700 && p.X>=-900 && p.X<=7830) continue;
        double h=rng.FRandRange(430,1830);
        double w=rng.FRandRange(388,910);
        far.Tube(p,p+Up(h*.68),w,w*.87,Blend(ink.leaf,ink.water,.19),10,false);
        far.Tube(p+Up(h*.68),p+Up(h),w*.87,w*.64,Blend(ink.leaf,ink.tip,.38),10,false);
        far.Ball(p+Up(h),P(w*.69,w*.69,w*.43),ink.tip,10,6,FRotator::ZeroRotator,true);
        if(j%2==1) for(int k=0;k<2;k++)
        {
            P tree=p+Ray(k*3.4,w*.32,h+w*.26);
            double size=rng.FRandRange(281,450);
            far.Tube(tree,tree+Up(size*1.42),size*.41,0,ink.leaf,7);
        }
    }
}

void Landscape::Mill(P p,double yaw)
{
    const Color trim=0x813245, roof=index==2?0x473c9b:0xe23932, wood=0x99522b;
    const P face=FRotator(0,yaw,0).Vector();
    far.Tube(p,p+Up(850),298,194,0xffe5ac,14);
    for(double h : {54.,378.,761.}) far.Tube(p+Up(h-19),p+Up(h+19),319-h*.122,319-h*.122,trim,14);
    far.Tube(p+Up(831),p+Up(915),275,231,trim,14);
    far.Tube(p+Up(912),p+Up(1194),237,38,roof,14);
    far.Ball(p+Up(1215),P(47),0xffcf41);
    for(int j=0;j<7;j++)
    {
        double a=UE_DOUBLE_TWO_PI*(j+.15)/7.;
        P v=Ray(a);
        P c=p+v*248.+Up(348);
        far.Ball(c,P(36,44,94),trim,10,7,v.Rotation());
        far.Ball(c+v*14.,P(33,36,78),index==2?0xffc233:0x2c5376,10,7,v.Rotation());
        far.Link(c+v*48-Up(66),c+v*48+Up(66),6,wood,6);
        far.Link(c+v*48-Ray(a+UE_DOUBLE_HALF_PI,36),c+v*48+Ray(a+UE_DOUBLE_HALF_PI,36),6,wood,6);
    }
    // The rotor is in local +X, facing across the play area.
    mill=p+face*337+Up(789);
    far.Link(p+Up(789),mill,49,trim,10);
    rotors.Ball(P(0),P(66,94,94),trim,14);
    rotors.Ball(P(47,0,0),P(47,65,65),0xffbc28,12);
    for (int i=0;i<4;i++)
    {
        double a=90.*i;
        FRotator turn(0,0,a);
        auto pt=[turn](double y,double z){return turn.RotateVector(P(0,y,z));};
        rotors.Link(P(0),pt(0,650),16,wood);
        rotors.Link(pt(126,206),pt(126,635),10,wood);
        for(int k=0;k<6;k++)
        {
            double lo=186+k*78;
            rotors.Box(pt(63,lo+37),P(7,62,37),k==5?roof:0xfff5d4,turn);
            rotors.Link(pt(-17,lo),pt(142,lo),7,wood,5);
        }
    }
}
}
