#include "OrchardDetails.h"

namespace orchard::banks
{
namespace
{
constexpr Color Cedar=0x974331, Straw=0xffbf47, Spruce=0x174e4e, Mint=0x74df7a, Plum=0x4f2844;
constexpr Color Leafy=0x308536, Chartreuse=0xabe844, Poppy=0xf54241, Berry=0xb51f48;

// Short petals have a raised ridge. Their silhouettes stay legible even
// when the garden is high above the camera on the opposite bank.
void Daisy(Batch& b,P center,P normal,double r,Color petal,Color eye,int n)
{
    P a,d;
    normal=normal.GetSafeNormal();
    normal.FindBestAxisVectors(a,d);
    for(int j=0;j<n;j++)
    {
        double t=j*UE_DOUBLE_TWO_PI/n;
        P v=(a*FMath::Cos(t)+d*FMath::Sin(t))*r;
        P wing=(normal^v)*(2.33/n);
        P mid=center+v*.68+normal*r*.091;
        Color hue=j%2?petal:Blend(petal,Butter,.24);
        b.Face(center,mid+wing,mid-wing,hue,normal,true);
        b.Face(mid+wing,mid-wing,center+v*1.052,Blend(hue,Linen,.26),normal,true);
    }
    b.Tube(center-normal*.12*r,center+normal*.15*r,.484*r,.422*r,eye,n);
    b.Disc(center+normal*.16*r,normal,.266*r,Blend(eye,Straw,.33),n);
}

void Sunflower(Batch& b,P p,double h,double turn)
{
    P stem=Ray(turn,h*.083,h)+p;
    Strut(b,p,stem,h*.03,Spruce);
    for(int i=0;i<3;i++)
    {
        P root=p+(stem-p)*(.23+i*.18);
        Blade(b,root,root+Ray(turn+1.36+i*2.84,.305,.119)*h,Up(1),.129*h,.071*h,Leafy,Chartreuse);
    }
    Daisy(b,stem,Ray(turn,1,.27),.286*h,0xffae17,Plum,12);
}

void RootCrop(Batch& b,P p,int kind,double s,double turn)
{
    if(kind==0)
    {
        // The two rows of leaves curl around the heart. A pale midrib
        // follows each fold, from the soil to the turned-over edge.
        b.Ball(p+Up(18*s),P(12,12,14)*s,0xc4ee62,8,5);
        for(int j=0;j<11;j++)
        {
            const bool inner=j>=6;
            const double a=turn+(inner?(j-6)*UE_DOUBLE_TWO_PI/5+.41:j*UE_DOUBLE_PI/3);
            const P radial=Ray(a),tangent=Up(1)^radial;
            const P root=p+(radial*4+Up(3))*s;
            const P fold=p+(radial*(inner?15:18)+Up(inner?17:13))*s;
            const P tip=p+(radial*(inner?8:17)+Up((inner?31:21)+j%3))*s;
            const Color edge=inner?0xa5e649:0x51c443;
            for(int side : {-1,1})
            {
                P wing=fold+(tangent*(side*10.)-radial*4+Up(3))*s;
                P lip=tip+(tangent*(side*7.)-radial*1.7-Up(2))*s;
                const Color shade=inner?0x4db534:0x177536;
                b.Face(root,wing,fold,shade,radial,true);
                const Color light=side>0?edge:Blend(edge,0x146e30,.24);
                b.Quad(fold,wing,lip,tip,shade,light,radial);
                b.Quad(fold,wing,lip,tip,shade,light,-radial);
            }
            const P ridge=fold+radial*(.65*s);
            b.Face(ridge-tangent*s,ridge+tangent*s,tip+radial*(.4*s),0xc1ef67,radial,true);
        }
    }
    else
    {
        const P stem=p+Up(22*s);
        const bool carrot=kind==1;
        b.Ball(p+Up(7*s),P(carrot?11:15,carrot?11:15,18)*s,carrot?0xff7218:0xe53154,7,4);
        b.Tube(stem-Up(4*s),stem+Up(4*s),7*s,5*s,Leafy,5,false);
        Rosette(b,stem,(carrot?31:23)*s,turn,0x0d753c,carrot?0xa6f53d:0x82e455,5);
    }
}

void ProduceBed(Batch& b,int crop)
{
    constexpr Color soil=0x753a2e;
    b.Box(Up(9),P(109,52,10),soil);
    for(int s : {-1,1})
    {
        b.Box(P(0,54*s,11),P(117,5,12),0xe99645);
        b.Box(P(111*s,0,11),P(5,51,12),0xbb6538);
        for(int t : {-1,1})
        {
            const P foot(108*s,54*t,0);
            b.Box(foot+Up(14),P(7,7,14),0xad572c);
            b.Box(foot+Up(26),P(7.7,7.7,3),Straw);
            b.Disc(foot+P(0,7.4*t,15),Across(t),2.6,Plum,6);
        }
    }
    for(int i=-2;i<=2;i++) for(int j : {-1,1})
    {
        P p(41*i+2*j,23*j,19);
        Boulder(b,p,P(22,20,7),i%2?0x944533:0xa15233,i*9.);
        RootCrop(b,p+Up(2),crop,.88+.08*FMath::Cos(i*2.7+j),i*2.4+j);
    }
}

void WateringCan(Batch& b)
{
    constexpr Color enamel=0x15b1af;
    b.Tube(P(0),Up(46),25,27,enamel,10);
    for(int h : {3,40}) b.Tube(Up(h),Up(h+5),28,28,Butter,10);
    b.Disc(Up(46.5),Up(1),23,Spruce,10);
    const P tip(0,66,47);
    b.Tube(P(0,12,7),tip,11,5,enamel,8);
    b.Tube(tip,tip+P(0,10,7),6,14,Straw,9);
    const P face=tip+P(0,10.3,7.2);
    b.Disc(face,P(0,10,7),11,Butter,9);
    for(int j=0;j<5;j++)
    {
        double t=j*UE_DOUBLE_TWO_PI/5;
        b.Disc(face+P(7*FMath::Sin(t),4.2*FMath::Cos(t)+.3,-5.9*FMath::Cos(t)+.3),P(0,10,7),1.6,Spruce,5);
    }
    b.Hoop(P(0,-24,27),Forward(1),21,4,0x16848d,11,4);
    Daisy(b,P(25.4,0,23),Forward(1),12,Linen,Straw,7);
}

void ReedBed(Batch& b,P p,double size)
{
    Rosette(b,p,33*size,.71,0x115472,0x5aefba);
    for(int j=0;j<3;j++)
    {
        P foot=p+Ray(j*2.2,12*size);
        P tip=foot+Ray(j*2.2,.12,1.-j*.16)*55*size;
        Strut(b,foot,tip,1.8*size,0x167b73);
        b.Tube(tip-Up(13*size),tip+Up(2*size),4*size,4.8*size,j?0xef739b:0xffb660,6);
        b.Tube(tip,tip+Up(7*size),2*size,0,Linen,5);
    }
}

void ButtonCaps(Batch& b,P p,double s,Color crown)
{
    for(int j=0;j<3;j++)
    {
        P foot=p+Ray(j*2.4,16*s);
        const double h=(43-8*j)*s;
        const P tip=foot+Ray(j*2.4,h*.13,h*.72);
        b.Tube(foot,tip,h*.12,h*.073,0xbbdaf6,6);
        b.Tube(tip-Up(h*.041),tip+Up(h*.066),h*.36,h*.43,0x9afffb,8);
        b.Tube(tip+Up(h*.066),tip+Up(h*.298),h*.43,h*.12,j?crown:0xff7eae,8);
    }
}

void OrchardFruit(Batch& b,P p,double s,int k)
{
    const Color fruit=k%2?0xd9233a:0xff5328;
    b.Ball(p+Up(s*.93),P(1,.97,1.03)*s,fruit,8,5);
    Strut(b,p+Up(s*1.73),p+P(0,.16,2.37)*s,.107*s,Plum);
    Blade(b,p+Up(2.04*s),p+P(.23,-.84,2.43)*s,Up(1),s*.29,s*.18,Leafy,Chartreuse);
    b.Ball(p+P(.75,.21,1.55)*s,P(.082,.17,.145)*s,0xffac6e,5,3);
}

void StrawBale(Batch& b,P p,double size,double yaw)
{
    Batch bale;
    bale.Box(Up(35),P(47,78,36),0xe89a2d);
    for(int j=0;j<4;j++) bale.Box(Up(9+17*j),P(49-j%2,80-j%2,6),j%2?0xffcf54:0xffb42d);
    for(int s : {-1,1}) bale.Box(P(0,39*s,35),P(50,5,37),0x9c562e);
    b.Add(bale,p,Yaw(yaw),size);
}

void WindowPane(Batch& b,P p,double width,double height,Color frame,Color glass)
{
    b.Box(p,P(6,width+6,height+6),frame);
    b.Box(p+Forward(6),P(3,width,height),glass);
    b.Box(p+Forward(10),P(3,3.5,height+1),frame);
    b.Box(p+Forward(10),P(3,width,3.5),frame);
    b.Box(p+P(9,0,-height-7),P(14,width+14,6),frame);
}

// Painted shadow lines and overlapping shingles follow the actual slope.
// A broken pitch gives the red barns their distinctive gambrel roof.
void Barn(Batch& b,Color paint,Color roof)
{
    constexpr double wall=298;
    const Color shade=Blend(paint,Plum,.36);
    b.Box(Up(149),P(226,256,149),paint);
    for(int j=0;j<4;j++)
    {
        Batch siding;
        const double half=j%2?226:256;
        for(int k=-5;k<=5;k++)
            siding.Box(P(2,k*half/6.,147),P(4,5,141),shade);
        siding.Box(Up(17),P(8,half+2,17),Plum);
        for(int side : {-1,1})
        {
            siding.Box(P(5,side*(half-11),151),P(9,12,151),Linen);
            if(j!=0) WindowPane(siding,P(9,side*half*.49,164),42,61,Linen,0x367691);
        }
        b.Add(siding,Ray(j*UE_DOUBLE_HALF_PI,j%2?256:226),Yaw(j*90.));
    }
    for(int s : {-1,1})
    {
        const P bottom(0,286*s,wall-21),joint(0,157*s,wall+154),ridge(0,0,wall+208);
        auto shingle=[&](P a,P d,int n)
        {
            const P step=(d-a)/n;
            for(int j=0;j<n;j++)
            {
                P left=a+step*j,right=left+step;
                b.Quad(left-Forward(260),left+Forward(260),right+Forward(260),right-Forward(260),
                       Blend(roof,Navy,.14),Blend(roof,Linen,.12),Up(1));
                b.Box(left,P(260,6,6),roof);
            }
            for(int end : {-1,1})
                Timber(b,a+Forward(257*end),d+Forward(257*end),9,9,Linen);
        };
        shingle(bottom,joint,4);
        shingle(joint,ridge,2);
        b.Box(bottom,P(264,10,13),Plum);
        P base(226*s,0,wall);
        b.Quad(base-Across(267),base+Across(267),base+P(0,157,154),base+P(0,-157,154),paint,shade,Forward(s));
        b.Face(base+P(0,-157,154),base+P(0,157,154),base+Up(208),shade,Forward(s));
        b.Box(base,P(16,271,12),Linen);
        b.Box(P(241,s*64,121),P(11,63,118),shade);
        for(int t : {-1,1})
            Timber(b,P(256,s*64-52,120+t*98),P(256,s*64+52,120-t*98),5,7,Linen);
        b.Box(P(253,133*s,122),P(10,9,122),Linen);
        WindowPane(b,P(239,s*190,172),30,43,Linen,0x285574);
    }
    b.Box(P(247,0,245),P(15,158,12),Linen);
    b.Box(P(254,0,119),P(9,7,119),Linen);
    WindowPane(b,P(236,0,382),48,47,Linen,0x1b5369);
    b.Box(Up(510),P(268,12,12),roof);
    // Ventilated cupola and a swallow-tail weather vane.
    const P vent(-73,0,507);
    b.Box(vent+Up(45),P(56,56,53),Linen);
    for(int j=0;j<4;j++)
        for(int h : {34,53,72}) b.Box(vent+Ray(j*UE_DOUBLE_HALF_PI,57,h),P(4,32,5),Plum,Yaw(90.*j));
    b.Tube(vent+Up(95),vent+Up(160),114,8,roof,4);
    Strut(b,vent+Up(146),vent+Up(258),5,Plum);
    const P vane=vent+Up(224);
    Strut(b,vane-Across(77),vane+Across(76),4,Plum);
    b.Face(vane+P(0,50,19),vane+P(0,50,-19),vane+Across(97),Straw,Forward(1),true);
    for(int s : {-1,1}) b.Face(vane-Across(36),vane+P(0,-91,28*s),vane-Across(71),Vermilion,Forward(1),true);
}

void Granary(Batch& b)
{
    constexpr Color tin=0x458ba2;
    b.Tube(P(0),Up(572),143,132,0xc8e1d7,14);
    for(int h=0;h<=560;h+=93)
        b.Tube(Up(h),Up(h+12),149-h*.019,149-h*.019,tin,14);
    b.Tube(Up(570),Up(612),153,132,0x9c303d,14);
    b.Tube(Up(612),Up(728),132,23,0xe63a3d,14);
    for(int j=0;j<14;j++)
    {
        P v=Ray(j*UE_DOUBLE_TWO_PI/14);
        Strut(b,v*134+Up(612),v*23+Up(729),4,0xff783c);
    }
    for(int s : {-1,1}) Strut(b,P(153,s*22,26),P(143,s*22,592),5,Plum);
    for(int k=0;k<16;k++) Strut(b,P(154-k*.66,-26,44+36*k),P(154-k*.66,26,44+36*k),4,Plum);
}

void FenceLine(Batch& b,P a,P d,int count,Color wood)
{
    for(int j=0;j<=count;j++)
    {
        P post=a+(d-a)*(double(j)/count);
        b.Box(post+Up(47),P(8,8,48),wood);
        b.Tube(post+Up(94),post+Up(113),12,0,Butter,4);
    }
    for(int z : {29,70}) Timber(b,a+Up(z),d+Up(z),6,9,Blend(wood,Butter,.18));
}

void Spill(Batch& b,P lip,double length,double halfWidth,Color foam)
{
    const Color water=0x29bce1;
    auto flow=[&](int k,double t)
    {
        return lip+P(length*t,k*halfWidth*(1.-t*.216),(Sea-lip.Z-6)*t*t);
    };
    for(int k=-1;k<1;k++) for(int i=0;i<7;i++)
    {
        const double u=i/7.,v=(i+1)/7.;
        P a=flow(k,u),d=flow(k+1,u),e=flow(k+1,v),f=flow(k,v);
        const P n=Forward(1)+Up(1);
        b.Quad(a,d,e,f,water,0x93fffb,n);
        b.Quad(a,d,e,f,0x0c7eb1,water,-n);
        if(k==-1) Strut(b,a,f,halfWidth*.16,foam);
        else Strut(b,d,e,halfWidth*.16,foam);
        if(k==0 && i%4!=2) Strut(b,a+Forward(4),f+Forward(4),halfWidth*.093,foam);
    }
    const P pool=flow(0,1);
    for(int j=0;j<8;j++)
        b.Ball(pool+Ray(j*2.4,halfWidth*1.25,j%3*9.),P(.92,1.31,.92)*halfWidth,foam,7,4);
    Wake(b,pool,4*halfWidth,foam);
}

void Pump(Batch& b,double h)
{
    constexpr Color iron=0x3c5161, copper=0xc25b24;
    for(int s : {-1,1})
    {
        for(int t : {-1,1})
        {
            const P a(99*s,99*t,Sea-16),d(76*s,76*t,h);
            Timber(b,a,d,15,15,Cedar);
            Timber(b,a+Up(121),P(78*s,-78*t,h-24),8,8,0xc07b3e);
            Timber(b,a+Up(121),P(-78*s,78*t,h-24),8,8,Bark);
        }
        b.Box(P(0,s*79,h),P(147,22,19),Cedar);
    }
    const P foot=Up(h+18);
    b.Tube(foot,foot+Up(231),131,136,0x1a9492,14);
    for(int j=0;j<14;j++)
    {
        P v=Ray(j*UE_DOUBLE_TWO_PI/14);
        Strut(b,foot+v*131,foot+Up(231)+v*136,5,0x47bdad);
    }
    for(int z : {1,56,192,224}) b.Tube(foot+Up(z),foot+Up(z+11),141,141,iron,14);
    b.Tube(foot+Up(235),foot+Up(315),163,26,Poppy,14);
    b.Ball(foot+Up(319),P(21),Straw,8,4);
    const P spout=foot+P(219,0,53);
    b.Link(foot+P(110,0,53),spout,38,copper,12);
    b.Link(spout-Forward(16),spout+Forward(6),46,iron,12);
    b.Disc(spout+Forward(7),Forward(1),33,Plum,12);
    Spill(b,spout+P(7,0,-6),119,25,0xdbffff);
    for(int j=0;j<4;j++)
    {
        const P f=Ray(j*1.571,142,Sea+21);
        Boulder(b,f,P(87,69,58),0x725343,j*11.);
        ReedBed(b,f+Up(39),1.31);
    }
    Wake(b,P(0),229,0x93fff4);
}

void Picnic(Batch& b)
{
    // A checkercloth, bread and a hinged wicker basket on Picnic Peak.
    for(int i=0;i<7;i++) for(int j=0;j<5;j++)
    {
        P p((i-3)*28,(j-2)*28,1.4),a=Forward(14),d=Across(14);
        Color cloth=(i+j)%2?Linen:i%2?Vermilion:0xfc7273;
        b.Quad(p-a-d,p+a-d,p+a+d,p-a+d,cloth,cloth,Up(1));
    }
    const P basket(-38,7,2);
    b.Box(basket+Up(17),P(28,42,17),0xb65b29);
    for(int j=0;j<4;j++) b.Box(basket+Up(6+j*9),P(29,43,3),0xe79c47);
    for(int s : {-1,1}) b.Box(basket+P(0,30*s,18),P(30,4,18),Cedar);
    for(int k=0;k<8;k++)
    {
        auto at=[&](int i){return basket+Up(30)+Dial(i*UE_DOUBLE_PI/8-UE_DOUBLE_HALF_PI,39);};
        Strut(b,at(k),at(k+1),3.6,Cedar);
    }
    b.Box(basket+P(-29,0,54),P(19,41,4),Straw,FRotator(-72,0,0));
    for(int i=0;i<3;i++) OrchardFruit(b,basket+P(7,(i-1)*23,31),11,i);
    b.Disc(P(44,-13,3),Up(1),34,Linen,14);
    b.Hoop(P(44,-13,4),Up(1),29,1.8,0x40929e,14,4);
    b.Ball(P(41,-14,13),P(13,26,11),0xd57a25,8,5);
    for(int k=-1;k<=1;k++) Strut(b,P(36,9*k-13,23),P(46,9*k-16,23),1.7,Butter);
}

void Farm(Landscape& land)
{
    Batch& field=land.far;
    Batch& lawn=land.detail;
    Batch barn,silo,pump,can,cloth;
    Barn(barn,0xe33936,0x294568);
    Granary(silo);
    Pump(pump,337);
    WateringCan(can);
    Picnic(cloth);
    // Cider-red barn to the right of the windmill. The independent tower
    // and the broad ridge remain visible across the central orchard trees.
    const P homestead(4630,2160,199);
    Bank(field,homestead,705,0xa65036,0xdf8b40,0x81c542);
    Batch yard;
    yard.Add(barn,P(-65,-127,0),Yaw(0),1.37);
    yard.Add(silo,P(-148,431,0),Yaw(-16),.95);
    for(int i=-2;i<=2;i++)
    {
        P p(361,143+88*i,0);
        StrawBale(yard,p,1.04,-83);
        if(i!=-2 && i!=2) StrawBale(yard,p+Up(73),.98,-89);
    }
    for(int s : {-1,1})
    {
        FenceLine(yard,P(365,s*348,0),P(474,s*231,0),2,0xffcc79);
        for(int j=0;j<5;j++)
            Sunflower(yard,P(329+j*35,s*(423-34*j),0),120+19*(j%3),.26*s);
    }
    field.Add(yard,homestead,Yaw(202));
    field.Add(pump,P(3810,1440,0),Yaw(201));
    // Packing shed opposite the main barn, with rows of cabbages and hay
    // sheaves reaching down to its stone foot. The roofs frame the mill.
    const P croft(4370,-1910,178);
    Bank(field,croft,670,0xa55a35,0xd29154,0x76bb3c);
    Batch shed;
    shed.Add(silo,P(-172,-253,0),Yaw(23),1.46);
    Batch blue;
    Barn(blue,0x26828a,0xaa3935);
    shed.Add(blue,P(-119,229,0),Yaw(-11),.91);
    for(int row=-1;row<=1;row++)
    {
        Batch bed;
        ProduceBed(bed,row+1);
        shed.Add(bed,P(302,row*302,0),Yaw(90),1.24);
    }
    FenceLine(shed,P(467,-260,0),P(467,260,0),5,Linen);
    for(int j=-2;j<=2;j++) Sunflower(shed,P(505,j*113,0),151+19*j,.17*j);
    field.Add(shed,croft,Yaw(154));
    // The irrigation gates below the first crossing.
    for(int s : {-1,1})
    {
        Batch gate;
        for(int t : {-1,1})
        {
            P p(0,t*109,Sea-15);
            gate.Tube(p,P(0,t*109,-42),15,12,Cedar,7);
            gate.Tube(P(0,t*109,-74),P(0,t*109,-52),16,16,Straw,7);
            ReedBed(gate,P(0,t*109,Sea-3),1.91);
        }
        gate.Box(P(0,0,-109),P(11,114,29),0xb76c37);
        gate.Box(P(15,0,-119),P(28,66,14),Cedar);
        Spill(gate,P(44,0,-115),52,45,0xcdffff);
        field.Add(gate,P(901,768*s,0),Yaw(90.*s));
    }
    for(int s : {-1,1})
    {
        Batch bed;
        ProduceBed(bed,s<0?1:0);
        const P p(s<0?-102:-69,s<0?-354:356,0);
        lawn.Add(bed,p,Yaw(5.*s));
        land.soft.Shade(p+Up(.9),135,79,87);
    }
    lawn.Add(can,P(102,353,0),Yaw(216));
    lawn.Add(cloth,P(2110,1802,506),Yaw(192),.90);
    for(P p : {P(548,295,0),P(624,283,0),P(1236,417,12),P(1302,485,12),
               P(2515,-1360,320),P(2430,-1298,320),P(3100,-557,182),P(3180,-619,182),
               P(5230,486,302),P(5303,444,302)})
        Sunflower(lawn,p,91+14*FMath::Cos(p.X),3.18+.44*FMath::Sin(p.Y));
    for(P p : {P(1393,-518,12),P(2100,367,12),P(3490,591,182),P(4860,-309,302)})
    {
        StrawBale(lawn,p,.78,8.);
        RootCrop(lawn,p+Up(55),2,.85,1.4);
    }
    // A field of tall flowers marks the reverse view from the first bridge.
    const P plot(-1470,-130,22);
    Bank(field,plot,425,0x8b4c31,0xcb7f32,0x74af38);
    for(int row=-2;row<=2;row++) for(int j=-2;j<=2;j++)
        Sunflower(field,plot+P(105*row,119*j,0),174-43*row+22*FMath::Sin(j*3.2+row),.31*FMath::Cos(double(row+j)));
    FenceLine(field,plot+P(278,-186,0),plot+P(278,190,0),4,Linen);
}


void HoneyBox(Batch& b,Color trim)
{
    for(int s : {-1,1}) for(int t : {-1,1}) b.Box(P(38*s,46*t,14),P(6,7,14),Bark);
    b.Box(Up(26),P(56,61,6),Plum);
    for(int j=0;j<3;j++)
    {
        b.Box(Up(45+34*j),P(48,58,17),j==1?trim:Butter);
        b.Box(Up(31+34*j),P(50,60,3),0xcb6736);
        for(int s : {-1,1}) b.Box(P(0,s*59,48+j*34),P(13,4,3),Bark);
    }
    b.Box(P(51,0,44),P(4,34,6),Plum);
    b.Box(P(66,0,36),P(20,41,3),trim);
    b.Box(Up(135),P(57,68,7),Bark);
    b.Box(Up(146),P(61,72,6),trim);
    b.Box(Up(154),P(47,60,3),Blend(trim,Linen,.29));
    Daisy(b,P(51,0,97),Forward(1),23,trim,Plum,7);
}

void HoneyPot(Batch& b,P p,double s,Color checked)
{
    b.Tube(p,p+Up(28*s),16*s,21*s,0xb95812,9);
    b.Tube(p+Up(28*s),p+Up(36*s),21*s,15*s,0xffaf1f,9);
    b.Tube(p+Up(10*s),p+Up(26*s),20*s,21*s,Linen,9);
    b.Tube(p+Up(36*s),p+Up(43*s),19*s,18*s,checked,9);
    b.Hoop(p+Up(40*s),Up(1),18*s,1.9*s,Butter,9,4);
    b.Disc(p+P(21,0,18)*s,Forward(1),6*s,checked,6);
    b.Ball(p+P(17,-10,29)*s,P(2,3,4)*s,Butter,6,3);
}

void HoneySign(Batch& b)
{
    for(int j=0;j<7;j++)
    {
        const P p=j?Dial((j-1)*UE_DOUBLE_PI/3.,71):P(0);
        b.Tube(p,p+Forward(11),41,41,0xa44725,6);
        b.Tube(p+Forward(10),p+Forward(14),34,34,j%3?0xff9b16:0xffd342,6);
    }
    for(int s : {-1,1})
    {
        b.Ball(P(28,s*27,45),P(12,24,46),0xb1fbfe,8,5,FRotator(0,0,32*s));
        b.Ball(P(32,s*44,-11),P(19,24,28),Plum,8,5);
    }
    b.Ball(P(34,0,-11),P(22,47,33),Straw,9,5);
    for(int s : {-1,1}) b.Ball(P(39,s*19,-11),P(21,7,32),Plum,8,5);
}

void HoneyHall(Batch& b)
{
    constexpr Color amber=0xe37c1c, willow=0x3f2554;
    // A hexagonal honey house with a woven dome, honey-glass windows and
    // scalloped eaves. Each facet carries its own framed pane or doorway.
    b.Tube(P(0),Up(371),316,316,0xf5a91e,6);
    for(int h : {0,311,356}) b.Tube(Up(h),Up(h+27),341,341,willow,6);
    for(int k=0;k<6;k++)
    {
        const double a=k*UE_DOUBLE_PI/3.;
        b.Tube(Ray(a,316),Ray(a,316,365),19,17,willow,7);
        Batch wall;
        for(int j=0;j<4;j++)
            wall.Box(P(1,0,62+63*j),P(3,156,4),amber);
        if(k==0 || k==3)
        {
            wall.Box(P(8,0,112),P(10,83,112),willow);
            wall.Disc(P(19,0,208),Forward(1),83,willow,16);
            wall.Box(P(20,0,97),P(5,64,93),0x218e89);
            wall.Disc(P(26,0,189),Forward(1),64,0x218e89,14);
            wall.Box(P(29,0,107),P(4,4,106),Spruce);
            for(int s : {-1,1})
            {
                wall.Ball(P(34,17*s,91),P(9),Butter,6,4);
                wall.Disc(P(34,33*s,174),Forward(1),19,Butter,6);
            }
            wall.Box(P(54,0,11),P(41,99,11),Cedar);
        }
        else
        {
            for(int j=0;j<3;j++)
            {
                P p(17,(j-1)*75,j%2?222:173);
                wall.Tube(p,p+Forward(13),52,52,willow,6);
                wall.Disc(p+Forward(14),Forward(1),43,j%2?Butter:0x48cac6,6);
            }
            wall.Box(P(24,0,96),P(24,133,14),willow);
        }
        for(int j=0;j<5;j++)
        {
            P end(54,64*j-128,337-23*(j%2));
            wall.Tube(end, P(54,64*j-128,376),24,32,Honey,7,false);
            wall.Ball(end,P(24),Honey,7,4);
        }
        b.Add(wall,Ray(a+UE_DOUBLE_PI/6,274),Yaw(30.+60*k));
    }
    b.Tube(Up(377),Up(445),393,324,0x248589,12);
    b.Tube(Up(445),Up(465),329,326,0x77f4cc,12);
    for(int j=0;j<6;j++)
    {
        double r=321-8*j*j;
        P root=Up(463+62*j);
        b.Tube(root,root+Up(66),r,r-11-15*j,amber,14);
        b.Hoop(root+Up(19),Up(1),r-13,31,j%2?0xffae18:0xffc52f,14,5);
    }
    b.Tube(Up(826),Up(891),82,18,0x23867b,9);
    biome::Pennant(b,Up(875),192,Vermilion);
    Batch crest;
    HoneySign(crest);
    b.Add(crest,Ray(UE_DOUBLE_PI/6,311,525),Yaw(30),1.19);
}

void PollenIsland(Batch& b,P p,double scale,Color petals,int count)
{
    // Flower stalks grow from a narrow, steep mound instead of a flat pad.
    P foot(p.X,p.Y,Sea-29);
    Boulder(b,foot,P(221,217,148)*scale,0xa75224,31);
    Boulder(b,foot+Up(95*scale),P(178,179,74)*scale,0x949128,3);
    for(int j=0;j<count;j++)
    {
        P root=foot+Ray(j*2.4,j?97:0,j?129:157)*scale;
        P stem=Ray(j*2.4,j?77:53,j?226+34*(j%3):408)*scale;
        const double r=(j?88:121)*scale;
        b.Tube(root,root+stem,12*scale,8*scale,0x517434,6,false);
        for(int s : {-1,1})
        {
            P a=root+stem*(s>0?.38:.58);
            Blade(b,a,a+Ray(j*2.4+s,109,48)*scale,Up(1),47*scale,27*scale,Spruce,Chartreuse);
        }
        Daisy(b,root+stem,Ray((p.Y>0?3.91:2.34)+.32*FMath::Cos(j*2.4),1,.47),r,j%2?Linen:petals,Plum,11);
    }
    Wake(b,foot,234*scale,0x92eaf3);
}

void Apiary(Landscape& land)
{
    Batch& b=land.far;
    Batch& nearArt=land.detail;
    Batch hall,boxes[3];
    HoneyHall(hall);
    HoneyBox(boxes[0],0x22aeae);
    HoneyBox(boxes[1],0xe54c53);
    HoneyBox(boxes[2],0xba6fcd);
    const P coop(2650,1740,136);
    Bank(b,coop,661,0x995127,0xe8a244,0xdda737);
    Batch court;
    court.Add(hall,P(-115,0,0),Yaw(-30),1.13);
    for(int side : {-1,1})
    {
        for(int j=0;j<3;j++)
        {
            const P site(409-102*j,side*(167+133*j),0);
            court.Add(boxes[(j+(side>0))%3],site,Yaw(-side*17.),1.11);
            Sunflower(court,site+P(74,side*78,0),144+22*j,.17*side);
        }
        FenceLine(court,P(495,side*48,0),P(495,side*245,0),2,Butter);
    }
    b.Add(court,coop,Yaw(206));
    // The west apiary is an open-air honey bottling porch. Its striped
    // shade and queues of differently painted supers contrast with the dome.
    const P stand(5350,-2080,407);
    Bank(b,stand,727,0xa4552c,0xf3a43b,0xebbd3e);
    Batch market;
    for(int s : {-1,1}) for(int t : {-1,1})
    {
        P p(159*s-125,341*t,0);
        market.Box(p+Up(206),P(19,19,206),Bark);
        Timber(market,p+Up(222),p+P(0,-117*t,373),13,14,Cedar);
    }
    for(int s : {-1,1})
    {
        market.Box(P(-125,s*345,384),P(215,21,19),Bark);
        market.Box(P(159*s-125,0,383),P(21,363,19),Cedar);
    }
    for(int j=-4;j<=4;j++)
    {
        Color stripe=j%2?Butter:0xdc4342;
        double y=j*85.;
        for(int s : {-1,1})
            Timber(market,P(-125,y,512),P(-125+243*s,y,377),42.7,9,stripe);
        market.Box(P(119,y,356),P(8,42.5,26),stripe);
        market.Ball(P(119,y,330),P(9,42.3,23),stripe,8,4);
    }
    Batch emblem;
    HoneySign(emblem);
    market.Add(emblem,P(132,0,457),Yaw(0),1.59);
    market.Box(P(36,0,68),P(69,328,68),0x4f3454);
    market.Box(P(38,0,141),P(81,339,9),Straw);
    for(int j=-5;j<=5;j++)
        HoneyPot(market,P(61,j*58,150),1.29,j%2?0x37bab7:0xea4b46);
    for(int j=-2;j<=2;j++)
    {
        P base(299,217*j,0);
        market.Add(boxes[(j+4)%3],base,Yaw(-8.*j),1.37);
        for(int side : {-1,1}) Sunflower(market,base+P(133,82*side,0),132+14*j,side*.51);
    }
    b.Add(market,stand,Yaw(146));
    for(P p : {P(1290,1080,.87),P(1145,-1170,.89),P(1830,-2100,1.21),P(3850,-2360,1.65),
               P(4230,-1380,.97),P(4630,826,.86),P(5790,2470,1.55),P(6790,1720,1.51),
               P(7160,-2010,1.77),P(-1110,830,1.06),P(-1270,-954,1.22)})
    {
        PollenIsland(b,p,p.Z,p.Y>0?0xff7847:0xec5f9c,p.X<2000?5:6);
    }
    // Honey jars are fixed on low shelves, unlike the floating golden seeds.
    for(int s : {-1,1})
    {
        Batch shelf;
        for(int side : {-1,1}) shelf.Box(P(0,side*64,18),P(24,7,18),Cedar);
        shelf.Box(Up(38),P(37,83,5),Straw);
        for(int k=-1;k<=1;k++) HoneyPot(shelf,P(0,k*48,43),k?.85:1.12,k?0xe23a48:Lagoon);
        const P p(s>0?-58:-107,s>0?358:-348,0);
        nearArt.Add(shelf,p,Yaw(90.*s+16.));
        land.soft.Shade(p+Up(1),97,44,72);
    }
    for(int j=0;j<3;j++)
    {
        const P p=j==0?P(389,-371,0):j==1?P(2490,-483,218):P(4930,1841,1000);
        nearArt.Add(boxes[j],p,Yaw(j==0?138:171),.7);
        land.soft.Shade(p+Up(1),56,49,83);
    }
    for(P p : {P(470,-237,0),P(495,-314,0),P(455,218,0),P(175,-283,0),P(239,-298,0),
               P(2010,362,218),P(2061,474,218),P(3410,-1436,500),P(4175,-438,310),
               P(4994,1900,1000),P(5066,1937,1000)})
        Sunflower(nearArt,p,94+11*FMath::Cos(p.Y),3.1+.54*FMath::Sin(p.X));
}


constexpr Color Bog=0x372657, Iris=0x9c4eb4, BlueWood=0x584378, Shine=0xffb861;

void MarshLamp(Batch& b,P eye,double r)
{
    // Squat ribbed pumpkin lamps hang from the eaves. The tall white
    // mission lanterns retain their own silhouette and glow material.
    for(int j=0;j<6;j++)
    {
        P v=Ray(j*UE_DOUBLE_PI/3.,.52)*r;
        b.Ball(eye+v,P(.59,.58,.78)*r,j%2?0xffbe62:0xffed9b,6,4);
    }
    for(int s : {-1,1}) b.Tube(eye+Up(s*.69*r),eye+Up(s*.89*r),r*.66,r*.45,Bog,7);
    b.Ball(eye-Up(r),P(r*.16),0x56efe7,6,4);
}

void StiltHouse(Batch& b,P site,double s,Color plank,Color tiles)
{
    const double height=site.Z-Sea;
    for(int j=0;j<8;j++)
    {
        double a=j*UE_DOUBLE_PI/4.;
        P v=Ray(a,207*s),leg=site+v-Up(13*s);
        b.Tube(leg-Up(height+44),leg,25*s,18*s,Bog,7);
        Strut(b,leg-Up(height*.55),site+Ray(a+UE_DOUBLE_PI/4,207*s,-31*s),11*s,BlueWood);
        for(double z : {53.,69.})
            b.Tube(leg-Up(z*s),leg-Up((z+9)*s),22*s,23*s,0xdd6fa0,7);
    }
    Wake(b,site,271*s,0x349fbb);
    Batch hut;
    hut.Tube(Up(-42),P(0),262,271,BlueWood,12);
    hut.Tube(Up(-31),Up(-17),272,278,0x20c7b2,12);
    hut.Tube(P(0),Up(243),177,208,plank,8);
    for(int j=0;j<8;j++)
    {
        const double a=j*UE_DOUBLE_PI/4;
        hut.Tube(Ray(a,177),Ray(a,208,241),12,16,Bog,7);
        Batch panel;
        if(j==0)
        {
            panel.Box(Up(82),P(11,52,81),Bog);
            panel.Disc(P(20,0,154),Forward(1),53,Bog,12);
            panel.Box(P(12,0,74),P(8,39,74),0xcc5481);
            panel.Disc(P(22,0,145),Forward(1),39,0xcc5481,12);
            panel.Disc(P(23,0,135),Forward(1),22,Butter,10);
            panel.Ball(P(23,-21,73),P(9),Shine,6,4);
            panel.Box(P(43,0,9),P(39,72,9),Iris);
        }
        else
        {
            WindowPane(panel,P(16,0,127),37,53,Bog,j%3?0xffc566:0xff8c87);
            panel.Box(P(28,0,68),P(21,57,7),0x35cfbd);
        }
        hut.Add(panel,Ray(a+UE_DOUBLE_PI/8,164),Yaw(22.5+45*j));
    }
    // Alternating curved roof plates pull up to an asymmetric finial.
    // A separate underside closes the flared, petal-shaped eaves.
    constexpr double radii[]={303,247,169,95,34,9},z[]={199,248,276,350,445,499};
    auto ring=[&](int j,int k)
    {
        double t=j*UE_DOUBLE_PI/12.;
        return Ray(t,radii[k],z[k]+(j%2?0:1)*(k==0?26:9))+P(-1.8*k*k,0,0);
    };
    for(int j=0;j<24;j++)
    {
        Color hue=Blend(tiles,0xff91ae,j%4<2?.21:.04);
        P v=Ray(j*UE_DOUBLE_PI/12.);
        hut.Face(Up(181),ring(j,0),ring(j+1,0),Bog,Up(-1));
        Strut(hut,ring(j,0),ring(j+1,0),8,0xf384ac);
        for(int k=0;k<5;k++)
        {
            hut.Quad(ring(j,k),ring(j+1,k),ring(j+1,k+1),ring(j,k+1),Blend(hue,Bog,.31),
                     Blend(hue,0xd58bff,.32),v+Up(1));
            if(j%4==0) Strut(hut,ring(j,k),ring(j,k+1),6,0xff88a1);
        }
        if(j%4==1)
        {
            const P hook=ring(j,0);
            Strut(hut,hook,hook-Up(56),3.8,Bog);
            MarshLamp(hut,hook-Up(71),25);
        }
    }
    hut.Ball(P(-45,0,498),P(26),Shine,7,4);
    // A continuous tapered crescent, with shared rings so the sky cannot
    // show through the bends of the narrow brass tips.
    Strut(hut,P(-45,0,495),P(-45,0,549),5,Bog);
    const P moon(-45,0,589);
    constexpr int arcs=16, sides=8;
    const int start=hut.pos.Num();
    for(int j=0;j<=arcs;j++)
    {
        const double u=double(j)/arcs;
        const double width=19*FMath::Sin(u*UE_DOUBLE_PI);
        const P radial=Dial(.49+4.71*u,1);
        for(int k=0;k<sides;k++)
        {
            const double a=k*UE_DOUBLE_TWO_PI/sides;
            const P n=radial*FMath::Cos(a)+Forward(FMath::Sin(a));
            hut.Vertex(moon+radial*51+n*width,n,Blend(0xffb848,Linen,.51-.43*FMath::Cos(a)));
        }
        if(j==0) continue;
        for(int k=0;k<sides;k++)
        {
            const int prev=start+(j-1)*sides;
            int left=prev+k,right=prev+(k+1)%sides;
            if(j>1) hut.Triangle(left,right,right+sides);
            if(j<arcs) hut.Triangle(left,right+sides,left+sides);
        }
    }
    b.Add(hut,site,Yaw(site.Y>0?193:111),s);
}

void PierLights(Batch& b,P a,P d)
{
    const P delta=d-a;
    const int n=FMath::Max(5,FMath::RoundToInt(delta.Size()/56.));
    P v=(Up(1)^delta).GetSafeNormal();
    for(int j=0;j<n;j++)
    {
        P p=a+delta*((j+.5)/n);
        Timber(b,p-delta*(.475/n),p+delta*(.475/n),68,11,j%2?BlueWood:0x924c7e);
    }
    const int posts=FMath::Max(2,FMath::RoundToInt(delta.Size()/287.));
    for(int s : {-1,1})
    {
        P edge=v*s*61.;
        Timber(b,a+edge-Up(26),d+edge-Up(26),12,17,Bog);
        for(int j=0;j<=posts;j++)
        {
            P p=a+delta*(double(j)/posts)+edge;
            bool high=s==1 && j%2==0;
            b.Tube(P(p.X,p.Y,Sea-48),p+Up(high?219:81),14,12,Bog,7);
            if(j) Cords(b,p-delta/posts+Up(71),p+Up(71),29,4,0xe26c92,5);
            if(!high) continue;
            Strut(b,p+Up(208),p+Up(208)+v*83,8,BlueWood);
            Strut(b,p+Up(175),p+Up(208)+v*41,6,BlueWood);
            const P hook=p+Up(208)+v*70;
            Strut(b,hook,hook-Up(31),3,Bog);
            MarshLamp(b,hook-Up(52),29);
        }
    }
}

void MarshPool(Batch& b,P p,double s)
{
    p.Z=Sea+4;
    Boulder(b,p-Up(26*s),P(143,97,75)*s,0x263e61,27);
    Boulder(b,p+P(78,36,-18)*s,P(94,84,51)*s,0x177074,-12);
    ReedBed(b,p+Up(34*s),s*2.58);
    ReedBed(b,p+P(82,33,23)*s,s*1.65);
    ButtonCaps(b,p+P(-49,-23,22)*s,s*1.72,0xdc5afb);
    for(int j=0;j<3;j++)
    {
        P flower=p+Ray(4.3+1.13*j,s*(173-26*(j%2)),2);
        const double r=s*(j?42:61);
        for(int k=0;k<8;k++)
            Blade(b,flower,flower+Ray(k*UE_DOUBLE_PI/4.,.97,k%2?.54:.91)*r,
                  Up(1),.37*r,.076*r,0xce4eb5,0xffd4eb);
        b.Ball(flower+Up(.3*r),P(.39,.38,.36)*r,Butter,7,4);
    }
    Wake(b,p,166*s,0x6ee0ea);
}

void Marsh(Landscape& land)
{
    Batch& b=land.far;
    // Moon lantern makers live on two raised boardwalks, one either side of
    // the crossing. The piers run along the banks, away from the lily route.
    P a(1470,1244,52),d(1910,2200,113),e(3100,2700,176);
    StiltHouse(b,a,1.04,0x228d89,0x713caa);
    StiltHouse(b,d,1.35,0x96477c,0x3259ab);
    StiltHouse(b,e,1.02,0x28788c,0x9d3796);
    auto connect=[&](P from,P to,double p,double q)
    {
        const P dir=(to-from).GetSafeNormal();
        P left=from+dir*p,right=to-dir*q;
        left.Z=from.Z-9; right.Z=to.Z-9;
        PierLights(b,left,right);
    };
    connect(a,d,246,321);
    connect(d,e,321,237);
    P f(4940,1850,295),g(5850,1350,507),h(6670,2010,361);
    StiltHouse(b,f,1.57,0x336c85,0x973e92);
    StiltHouse(b,g,1.86,0x9d497b,0x513599);
    StiltHouse(b,h,1.16,0x276a88,0x213887);
    connect(f,g,355,427);
    connect(g,h,428,264);
    P i(1670,-1840,46),j(5020,-1960,241),k(5925,-1473,334);
    StiltHouse(b,i,1.16,0xa94c7e,0x5341a2);
    StiltHouse(b,j,1.24,0x235571,0x8d478b);
    StiltHouse(b,k,1.74,0x386c87,0x6244a5);
    connect(j,k,281,397);
    for(P p : {P(1091,-862,1.31),P(965,771,.82),P(1340,805,.77),P(1307,-2280,1.42),
               P(2988,-821,1.15),P(3360,807,1.42),P(4550,-1487,1.18),P(4817,1052,1.13),
               P(5673,-681,1.27),P(6320,1216,1.29),P(7327,1558,1.52),P(-1179,459,1.52),
               P(-983,-831,1.34),P(-581,-1571,.93),P(-92,1501,1.54)})
        MarshPool(b,p,p.Z);
    for(P p : {P(-79,347,0),P(-133,-343,0),P(394,-328,0),P(403,211,0),P(2028,-515,95),
               P(2521,254,95),P(3884,-2083,814),P(4043,1519,408),P(4190,359,210),
               P(6696,469,970),P(6510,-392,970)})
    {
        Boulder(land.detail,p+Up(6),P(46,31,19),0x286077,27);
        ReedBed(land.detail,p+Up(15),1.24);
        ButtonCaps(land.detail,p+P(-35,2,2),.92,0xf061c5);
    }
}


constexpr Color Copper=0xd86029, Brass=0xffba43, Kettle=0x462641;

void Cask(Batch& b,P p,double s)
{
    constexpr double radius[]={31,37,39,36,31},heights[]={0,19,38,61,79};
    for(int j=0;j<12;j++)
    {
        const double a=j*UE_DOUBLE_PI/6.,u=a+UE_DOUBLE_PI/6.;
        auto at=[&](double t,int k){return p+Ray(t,radius[k],heights[k])*s;};
        for(int k=0;k<4;k++)
            b.Quad(at(a,k),at(u,k),at(u,k+1),at(a,k+1),j%2?0x9c422b:0xcb6030,
                   j%2?0xb45126:0xdf823a,Ray(a));
    }
    b.Disc(p+Up(79*s),Up(1),31*s,0xd18044,12);
    for(int k : {7,34,66})
    {
        const double r=(k==34?41:37)*s;
        b.Tube(p+Up(k*s),p+Up((k+7)*s),r,r,Kettle,12,false);
    }
    b.Disc(p+P(12,0,80)*s,Up(1),5*s,Kettle,7);
}

void Bottle(Batch& b,P p,double s,Color glass)
{
    b.Tube(p,p+Up(30*s),13*s,13*s,glass,8);
    b.Tube(p+Up(30*s),p+Up(38*s),13*s,6*s,glass,8,false);
    b.Tube(p+Up(38*s),p+Up(52*s),6*s,6*s,glass,8);
    b.Tube(p+Up(49*s),p+Up(55*s),7*s,7*s,Brass,8);
    b.Tube(p+Up(9*s),p+Up(27*s),13.9*s,13.9*s,Linen,8,false);
    b.Disc(p+P(14,0,17)*s,Forward(1),6*s,Poppy,7);
    Strut(b,p+P(11,-6,28)*s,p+P(5,-3,39)*s,1.4*s,Linen);
}

void Bottles(Batch& b)
{
    b.Box(Up(5),P(34,59,5),Bark);
    for(int s : {-1,1})
    {
        b.Box(P(34*s,0,15),P(3,61,11),0xbc6639);
        b.Box(P(0,57*s,19),P(33,3,15),0xe79849);
        b.Box(P(0,60*s,24),P(12,1.5,3),Kettle);
        for(int j=-1;j<=1;j++) Bottle(b,P(s*16,34*j,10),1.02,j*s>0?0x197750:0xa33a24);
    }
}

void Gauge(Batch& b,P center,double radius)
{
    const P face=Forward(1);
    b.Tube(center-face*(.12*radius),center+face*(.11*radius),radius,radius,Kettle,14);
    b.Disc(center+face*.12*radius,face,.873*radius,Linen,14);
    for(int j=-5;j<=5;j++)
    {
        const P a=Dial(j*.48,radius),v=center+face*.145*radius;
        Strut(b,v+a*.65,v+a*.79,.038*radius,j>=3?Poppy:Kettle);
    }
    Strut(b,center+face*.18*radius,center+face*.18*radius+Dial(.83,radius*.72),.067*radius,Poppy);
    b.Ball(center+face*.208*radius,P(radius*.113),Kettle,7,4);
}

void Fermenter(Batch& b,P p,double h,double r,Color metal)
{
    b.Tube(p,p+Up(h),r,r*.97,metal,14);
    b.Tube(p+Up(h),p+Up(h+r*.46),r*.99,r*.7,Blend(metal,Brass,.26),14);
    b.Tube(p+Up(h+r*.46),p+Up(h+r*.61),r*.7,r*.24,metal,14);
    for(double f : {.04,.23,.81,.99})
    {
        P band=p+Up(f*h);
        b.Tube(band-Up(11),band+Up(11),r*1.045,r*1.045,Kettle,14);
        b.Tube(band+Up(11),band+Up(17),r*1.049,r*1.049,Brass,14,false);
        for(int j=0;j<7;j++)
            b.Ball(band+Ray(j*UE_DOUBLE_PI/7.-1.35,r*1.042),P(7.5),Brass,6,3);
    }
    Gauge(b,p+P(r,0,h*.576),r*.57);
    const P spout=p+P(r,0,h*.19);
    b.Link(spout-Forward(10),spout+Forward(96),20,Kettle,9);
    b.Link(spout+Forward(83),spout+P(83,0,-65),19,Kettle,9);
    b.Hoop(spout+Forward(52),Up(1),42,6,Poppy,11,4);
    b.Link(spout+Forward(52),spout+P(52,0,35),7,Brass,7);
    for(int j=0;j<5;j++) Strut(b,spout+Forward(52),spout+Forward(52)+Ray(1.257*j,42),4,Poppy);
}

void Pipe(Batch& b,P a,P d,double r)
{
    const P u=(d-a).GetSafeNormal();
    b.Link(a,d,r,Copper,9);
    for(int k=0;k<=1;k++)
    {
        P p=k?a+u*r:d-u*r;
        b.Tube(p-u*r*.26,p+u*r*.26,r*1.25,r*1.25,Brass,9);
    }
    b.Ball(a,P(1.12*r),Bark,8,4);
    b.Ball(d,P(1.12*r),Bark,8,4);
}

void Press(Batch& b)
{
    for(int s : {-1,1})
    {
        b.Box(P(0,227*s,319),P(49,44,321),Cedar);
        b.Box(P(0,227*s,43),P(74,68,45),Kettle);
        b.Box(P(0,227*s,551),P(54,51,18),Brass);
        for(int t : {-1,1})
        {
            Timber(b,P(0,s*227,284),P(171*t,s*227,19),17,19,0xb55530);
            b.Box(P(0,227*s,22),P(199,59,22),Kettle);
        }
    }
    b.Box(Up(592),P(64,317,47),Bark);
    b.Box(Up(639),P(69,324,11),Brass);
    b.Box(Up(67),P(156,215,44),Plum);
    b.Tube(Up(101),Up(134),212,212,Copper,16);
    b.Tube(Up(125),Up(317),149,149,Cedar,14);
    for(int k=0;k<14;k++)
    {
        P v=Ray(k*UE_DOUBLE_PI/7.,148,217);
        b.Box(v,P(14,27,93),k%2?0xdf7c32:0xf9a83a,Yaw(k*360./14));
        OrchardFruit(b,Ray(k*UE_DOUBLE_PI/7.,127,301),24,k);
    }
    for(int z : {151,269})
        b.Tube(Up(z),Up(z+25),168,168,Kettle,14,false);
    b.Tube(Up(339),Up(377),161,161,Plum,14);
    b.Tube(Up(376),Up(414),145,85,Brass,12);
    b.Link(Up(406),Up(765),31,Kettle,10);
    for(int k=0;k<10;k++)
        b.Tube(Up(421+k*34),Up(439+k*34),43,41,Blend(Plum,Linen,.33),10);
    b.Link(P(0,-225,766),P(0,225,766),21,Brass,10);
    for(int s : {-1,1}) b.Ball(P(0,s*225,766),P(34),Poppy,8,5);
    Gauge(b,P(78,0,582),92);
}

void AppleBarge(Batch& b,P p,double yaw,double s)
{
    Batch craft;
    craft.Box(Up(8),P(96,209,30),Kettle);
    for(int side : {-1,1})
    {
        craft.Box(P(89*side,0,44),P(9,222,26),Cedar);
        craft.Box(P(89*side,0,67),P(12,224,8),Brass);
        craft.Box(P(0,213*side,42),P(84,8,24),0xcf5b2c);
        Cask(craft,P(0,side*152,38),1.24);
        craft.Hoop(P(103,side*141,31),Forward(1),29,8,0x282544,10,5);
    }
    for(int j=-1;j<=1;j++) for(int k=-2;k<=2;k++)
        OrchardFruit(craft,P(j*48,k*46,37),24,j+k);
    for(int j=-1;j<=1;j++) OrchardFruit(craft,P(0,j*49,76),28,j);
    for(int j=-2;j<=2;j++) craft.Box(P(100,82*j,40),P(6,6,27),Copper);
    b.Add(craft,p,Yaw(yaw),s);
    Wake(b,p,232*s,0xa3e9ed);
}

void CiderYard(Landscape& land)
{
    Batch& b=land.far;
    Batch press,bottles;
    Press(press);
    Bottles(bottles);
    const P cellar(4340,2510,229);
    Bank(b,cellar,643,0x9c3f37,0xd6753a,0x986433);
    Batch finish;
    // Three copper tanks run to a common feed line at different heights.
    for(int j=-1;j<=1;j++)
    {
        double h=j==0?691:j<0?418:525;
        P base(-163,j*329,0);
        Fermenter(finish,base,h,142,j?0xb94d2b:0xe37a31);
        Pipe(finish,base+Up(h+58),base+Up(887),31);
        Cask(finish,P(141,j*329,0),1.66);
        Cask(finish,P(128,121+j*329,0),1.34);
    }
    Pipe(finish,P(-163,-333,887),P(-163,333,887),38);
    Pipe(finish,P(-163,-333,887),P(-163,-487,887),38);
    Pipe(finish,P(-163,-487,887),P(-163,-487,177),38);
    for(int j=-2;j<=2;j++) finish.Add(bottles,P(374,j*155,0),Yaw(3.*j),1.19);
    FenceLine(finish,P(467,-284,0),P(467,284,0),6,Cedar);
    b.Add(finish,cellar,Yaw(210));
    // The screw press is visible above the loft and from the return bridge.
    const P loft(6420,1940,406);
    Bank(b,loft,585,0x8f4633,0xce6a38,0xa5643a);
    Batch loading;
    loading.Add(press,P(-18,0,0),Yaw(0),1.48);
    for(int s : {-1,1})
    {
        for(int j=0;j<3;j++) Cask(loading,P(317,s*(132+101*j),0),1.16);
        loading.Add(bottles,P(301,346*s,93),Yaw(4.),.68);
    }
    b.Add(loading,loft,Yaw(202));
    // A smaller press feeds a sloped sorting chute. The chute faces the
    // water and ends at a piped sluice, well beyond the gears and lift.
    const P crush(2990,-2930,314);
    Bank(b,crush,569,0x895139,0xd56b31,0xa06939);
    Batch input;
    input.Add(press,P(-94,-78,0),Yaw(-5),1.07);
    for(int j=-1;j<=1;j++) Cask(input,P(274,j*136-111,0),1.51);
    for(int s : {-1,1}) input.Box(P(252,314+57*s,132),P(17,14,132),Plum);
    const P high(-275,316,503),low(387,316,186);
    for(int j=0;j<=10;j++)
    {
        P p=high+(low-high)*(j/10.);
        input.Box(p,P(35,77,9),j%2?Cedar:0xdc9346,(low-high).Rotation());
        OrchardFruit(input,p+Up(11),31,j);
    }
    for(int s : {-1,1}) Timber(input,high+P(0,66*s,24),low+P(0,66*s,24),10,26,Brass);
    for(int s : {-1,1}) input.Box(P(-253,316+54*s,248),P(17,14,249),Plum);
    b.Add(input,crush,Yaw(118));
    AppleBarge(b,P(982,1130,Sea),74,1.29);
    AppleBarge(b,P(2710,698,Sea),-77,.85);
    AppleBarge(b,P(4000,-1110,Sea),49,.84);
    AppleBarge(b,P(5690,-1140,Sea),-37,.93);
    AppleBarge(b,P(-1061,-624,Sea),4,1.38);
    for(P p : {P(-57,-334,0),P(83,319,0),P(1349,-446,12),P(1930,419,12),
               P(1880,1710,28),P(3030,1672,28),P(3660,-485,230),P(5555,1324,827)})
    {
        const int sign=p.Y<0?-1:1;
        land.detail.Add(bottles,p,Yaw(sign*64.),.96);
        land.soft.Shade(p+Up(1),87,51,67);
    }
    for(P p : {P(62,-326,0),P(-44,337,0),P(428,249,0),P(1411,467,12),
               P(2342,1714,28),P(2454,1714,28),P(2554,1714,28),P(3174,357,230)})
    {
        Cask(land.detail,p,.91);
        OrchardFruit(land.detail,p+P(4,4,72),13,1);
        land.soft.Shade(p+Up(1.1),49,46,89);
    }
}


} // namespace

void GardenPatch(Batch& b,int course,int variant)
{
    if(course==0)
    {
        Rosette(b,P(0),39,variant,0x115b49,0x94dc37);
        Rosette(b,Across(-35),23,1.21,0x157144,0xa9ec40,5);
        if(variant==0)
            for(int i=0;i<3;i++)
            {
                P berry=Ray(i*2.4,20,12+4*i);
                b.Ball(berry,P(8,8,11),i?0xdb243c:0xff5031,6,4);
                Rosette(b,berry+Up(8),6,i*2.4,Leafy,Chartreuse,4);
            }
        else if(variant==1) RootCrop(b,Across(36),2,.92,3.5);
        else Daisy(b,P(3,0,29),P(.74,0,1),25,Linen,0xe47823,7);
    }
    else if(course==1)
    {
        if(variant==0) Sunflower(b,P(0),67,.25);
        else
        {
            Rosette(b,P(0),34,1.4,0x58631b,0xb3ce36);
            for(int j=0;j<3;j++)
            {
                const P root(0,24*(j-1),0),tip=root+P(-8,j*7-6,43+12*(j%2));
                Strut(b,root,tip,2,Leafy);
                if(variant==1) Daisy(b,tip,P(.67,.1,1),19,j%2?0xff86ac:Linen,Plum,7);
                else
                {
                    for(int k=0;k<4;k++)
                        b.Tube(tip-Up(k*6),tip-Up(k*6-7),6+k,4+k,k%2?0x995aee:0xd592fe,6,false);
                    b.Ball(tip+Up(7),P(5),0xffaefd,6,3);
                }
            }
        }
    }
    else if(course==2)
    {
        if(variant==0) ReedBed(b,P(0),.95);
        else if(variant==1) ButtonCaps(b,P(0),1.07,0x64dfef);
        else
        {
            Rosette(b,P(0),42,.7,0x614c93,0x4fe8ae);
            Rosette(b,Across(-36),23,1.4,0x0b586b,0x55eeeb,5);
            Daisy(b,Up(27),P(.5,0,1),23,0xf8acfe,0xff7b91,7);
        }
    }
    else
    {
        Rosette(b,P(0),31,variant,0x155639,0xacdb31);
        if(variant==1) OrchardFruit(b,Across(33),15,variant);
        else if(!variant)
        {
            for(int j=-1;j<=1;j++)
            {
                const P tip(9,17*j,43-j*8);
                Strut(b,Across(13*j),tip,2,Cedar);
                for(int k=0;k<4;k++)
                    Blade(b,tip-Up(k*6),tip+P(2,k%2?10:-10,13-k*6),Forward(1),6,3,0xf39525,0xffec86);
            }
        }
        else Daisy(b,Up(20),P(.4,0,1),24,0xffc6bf,Straw,6);
    }
}

void Inland(Landscape& land)
{
    switch(land.index)
    {
    case 0: Farm(land); break;
    case 1: Apiary(land); break;
    case 2: Marsh(land); break;
    case 3: CiderYard(land); break;
    }
}
} // namespace orchard::banks
