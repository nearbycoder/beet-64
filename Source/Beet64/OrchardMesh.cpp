#include "OrchardMesh.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "ProceduralMeshComponent.h"
#include "Serialization/MemoryReader.h"

namespace orchard
{
Color Blend(Color a, Color b, double t)
{
    t = FMath::Clamp(t,0.,1.);
    FColor ca=Paint(a), cb=Paint(b);
    auto lerp = [t](uint8 x, uint8 y) { return uint32(x + (y-x)*t+.5); };
    return (lerp(ca.R,cb.R)<<16) | (lerp(ca.G,cb.G)<<8) | lerp(ca.B,cb.B);
}

struct NurseryPart
{
    TArray<P> points, normals;
    TArray<int32> elements;
    double bottom=1.e8, top=-1.e8;
};

static NurseryPart Nursery[6];

void Batch::LoadNursery()
{
    if (Nursery[0].points.Num()) return;
    TArray<uint8> bytes;
    FString file = FPaths::ProjectContentDir()/TEXT("Garden/Nursery.bin");
    if (!FFileHelper::LoadFileToArray(bytes,*file) || bytes.Num()<4 || FMemory::Memcmp(bytes.GetData(),"B64M",4))
    {
        UE_LOG(LogTemp, Error, TEXT("Missing Bloodshot mesh file %s"),*file);
        return;
    }
    FMemoryReader reader(bytes);
    reader.Seek(4);
    for (auto& part : Nursery)
    {
        int32 count=0, elements=0;
        reader << count << elements;
        if (reader.IsError() || count <= 0 || count > 8192 || elements <= 0 || elements%3 || elements>65535 ||
            reader.TotalSize()-reader.Tell() < count*24 + elements*4)
        {
            UE_LOG(LogTemp, Error, TEXT("Invalid mesh bank at %lld"),reader.Tell());
            return;
        }
        for (int i=0;i<count;i++)
        {
            float x,y,z,nx,ny,nz;
            reader << x << y << z << nx << ny << nz;
            part.points.Emplace(x,y,z);
            part.normals.Emplace(nx,ny,nz);
            part.top=FMath::Max(part.top,double(z));
            part.bottom=FMath::Min(part.bottom,double(z));
        }
        for (int i=0;i<elements;i++)
        {
            int32 k;
            reader << k;
            if (!part.points.IsValidIndex(k)) { part.elements.Reset(); return; }
            part.elements.Add(k);
        }
    }
}

int Batch::Vertex(P point, P n, Color c, uint8 alpha)
{
    normal.Add(n);
    color.Add(Paint(c,alpha));
    const double tile = alpha==0 ? 644 : alpha==64 ? 256 : 344;
    uv.Emplace((point.X + point.Z*.53)/tile, (point.Y + point.Z*.81)/tile);
    return pos.Add(point);
}

void Batch::Triangle(int a,int b,int c)
{
    P cross = (pos[b]-pos[a]) ^ (pos[c]-pos[a]);
    if (cross.SizeSquared() < 1.e-10) return;
    if ((cross | (normal[a]+normal[b]+normal[c])) > 0) Swap(b,c);
    indices.Add(a); indices.Add(b); indices.Add(c);
}

void Batch::Face(P a,P b,P c,Color col,P out,bool both)
{
    P n = ((b-a)^(c-a)).GetSafeNormal();
    if ((n | out)<0) n = -n;
    int i = Vertex(a,n,col);
    Vertex(b,n,col); Vertex(c,n,col);
    Triangle(i,i+1,i+2);
    if (both) Face(a,b,c,col,-n,false);
}

void Batch::Quad(P a,P b,P c,P d,Color low,Color high,P out,uint8 channel)
{
    P n = ((b-a)^(d-a)).GetSafeNormal();
    if ((n | out)<0) n = -n;
    int i = Vertex(a,n,low,channel);
    Vertex(b,n,low,channel); Vertex(c,n,high,channel); Vertex(d,n,high,channel);
    Triangle(i,i+1,i+2); Triangle(i,i+2,i+3);
}

void Batch::Box(P center, P extent, Color col, FRotator rot)
{
    const FQuat q = rot.Quaternion();
    P axes[3] = {q.GetAxisX()*extent.X,q.GetAxisY()*extent.Y,q.GetAxisZ()*extent.Z};
    for (int k=0;k<3;++k)
    {
        for (int s : {-1,1})
        {
            P n=axes[k]*s, a=axes[(k+1)%3], b=axes[(k+2)%3];
            P o=center+n;
            Quad(o-a-b,o+a-b,o+a+b,o-a+b,col,col,n);
        }
    }
}

void Batch::Ball(P center,P scale,Color col,int n,int rings,FRotator rot,bool flat)
{
    FQuat q=rot.Quaternion();
    int start=pos.Num();
    for (int j=0;j<=rings;++j)
    {
        double latitude = UE_DOUBLE_PI * (double(j)/rings-.5);
        for (int k=0;k<n;k++)
        {
            P u = Ray(k*UE_DOUBLE_TWO_PI/n,FMath::Cos(latitude),FMath::Sin(latitude));
            P p = center + q.RotateVector(u*scale);
            if (!flat)
            {
                Vertex(p,q.RotateVector((u/scale).GetSafeNormal()),col);
            }
            else if (j)
            {
                double below=latitude-UE_DOUBLE_PI/rings, t=(k+1)*UE_DOUBLE_TWO_PI/n;
                auto pt=[&](double angle, double z){ return center+q.RotateVector(Ray(angle,FMath::Cos(z),FMath::Sin(z))*scale); };
                P a=pt(k*UE_DOUBLE_TWO_PI/n,below), b=pt(t,below), c=pt(t,latitude);
                if (j==1) Face(a,c,p,col,p-center);
                else if(j==rings) Face(a,b,p,col,a-center);
                else Quad(a,b,c,p,col,col,p-center);
            }
        }
    }
    if (!flat)
    {
        for (int j=0;j<rings;j++) for (int k=0;k<n;k++)
        {
            int a=start+n*j+k, b=start+n*j+(k+1)%n;
            Triangle(a,b,b+n); Triangle(a,b+n,a+n);
        }
    }
}

void Batch::Tube(P a,P b,double r1,double r2,Color col,int n,bool caps)
{
    if (a.Equals(b)) return;
    P dir=(b-a).GetSafeNormal(), s,t;
    dir.FindBestAxisVectors(s,t);
    P u=s;
    for (int k=1;k<=n;k++)
    {
        double angle = k*UE_DOUBLE_TWO_PI/n;
        P v=s*FMath::Cos(angle)+t*FMath::Sin(angle);
        if (r1<=0) Face(a,b+v*r2,b+u*r2,col,u+v);
        else if (r2<=0) Face(a+u*r1,a+v*r1,b,col,u+v);
        else Quad(a+u*r1,a+v*r1,b+v*r2,b+u*r2,col,col,u+v);
        if (caps)
        {
            if (r1>0) Face(a,a+u*r1,a+v*r1,col,-dir);
            if (r2>0) Face(b,b+u*r2,b+v*r2,col,dir);
        }
        u=v;
    }
}

void Batch::Hoop(P center,P axis,double radius,double width,Color col,int n,int sides)
{
    P dir=axis.GetSafeNormal(), s,t;
    dir.FindBestAxisVectors(s,t);
    int start=pos.Num();
    for (int k=0;k<n;++k)
    {
        double angle=k*UE_DOUBLE_TWO_PI/n;
        P u=s*FMath::Cos(angle)+t*FMath::Sin(angle);
        for (int i=0;i<sides;i++)
        {
            double a=i*UE_DOUBLE_TWO_PI/sides;
            P norm=u*FMath::Cos(a)+dir*FMath::Sin(a);
            Vertex(center+u*radius+norm*width,norm,col);
        }
    }
    for (int k=0;k<n;k++) for (int j=0;j<sides;j++)
    {
        int ka=start+k*sides, kb=start+((k+1)%n)*sides, i=(j+1)%sides;
        Triangle(ka+j,kb+j,kb+i); Triangle(ka+j,kb+i,ka+i);
    }
}

void Batch::Disc(P center,P axis,double radius,Color col,int n)
{
    P dir=axis.GetSafeNormal(),s,t;
    dir.FindBestAxisVectors(s,t);
    int o=Vertex(center,dir,col);
    for (int k=0;k<n;k++)
    {
        double a=k*UE_DOUBLE_TWO_PI/n;
        Vertex(center+(s*FMath::Cos(a)+t*FMath::Sin(a))*radius,dir,col);
    }
    for (int k=0;k<n;k++) Triangle(o,o+1+k,o+1+(k+1)%n);
}

void Batch::Shade(P center, double rx,double ry,uint8 alpha,Color col)
{
    const int n=20;
    int o=Vertex(center,Up(1),col,alpha);
    for (double f : {.68,1.}) for (int j=0;j<n;j++)
    {
        P offset=Ray(j*UE_DOUBLE_TWO_PI/n)*P(rx,ry,0)*f;
        Vertex(center+offset,Up(1),col,f<1 ? uint8(alpha*.82) : 0);
    }
    for (int k=0;k<n;k++)
    {
        int a=o+1+k, b=o+1+(k+1)%n;
        Triangle(o,a,b); Triangle(a,b,b+n); Triangle(a,b+n,a+n);
    }
}

void Batch::Model(Part part,P center,P scale,Color low,Color high,FRotator rot)
{
    const auto& src=Nursery[int(part)];
    int base=pos.Num();
    FQuat q=rot.Quaternion();
    for (int k=0;k<src.points.Num();++k)
    {
        P v=src.points[k];
        double f=(v.Z-src.bottom)/FMath::Max(.01,src.top-src.bottom);
        Vertex(center+q.RotateVector(scale*v),q.RotateVector((src.normals[k]/scale).GetSafeNormal()),Blend(low,high,f));
    }
    for (int k=0;k<src.elements.Num();k+=3)
        Triangle(base+src.elements[k],base+src.elements[k+1],base+src.elements[k+2]);
}

void Batch::Add(const Batch& other,P origin,FRotator rotation,double scale)
{
    int base=pos.Num();
    FQuat q=rotation.Quaternion();
    for (int k=0;k<other.pos.Num();k++)
    {
        pos.Add(origin+q.RotateVector(other.pos[k]*scale));
        normal.Add(q.RotateVector(other.normal[k]));
    }
    uv.Append(other.uv);
    color.Append(other.color);
    for (int i : other.indices) indices.Add(i+base);
}

void Batch::Upload(UProceduralMeshComponent* component) const
{
    if (indices.IsEmpty()) { component->ClearAllMeshSections(); return; }
    TArray<FProcMeshTangent> tangents;
    tangents.Reserve(normal.Num());
    for (const P& n : normal)
    {
        P s,t;
        n.FindBestAxisVectors(s,t);
        tangents.Emplace(s,false);
    }
    component->CreateMeshSection(0,pos,indices,normal,uv,color,tangents,false);
}
}
