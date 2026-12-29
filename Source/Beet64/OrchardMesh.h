#pragma once
#include "CoreMinimal.h"
#include "Garden.h"

class UProceduralMeshComponent;

namespace orchard
{
using P = FVector;
using Color = uint32;
inline P Vec(garden::V v) { return {v.x,v.y,v.z}; }
inline P Up(double h) { return {0,0,h}; }
inline P Ray(double a, double d = 1, double z = 0) { return {d*FMath::Cos(a),d*FMath::Sin(a),z}; }
inline FColor Paint(Color c, uint8 mask = 255) { return FColor(c>>16, (c>>8)&255, c&255, mask); }
Color Blend(Color a, Color b, double t);

enum class Part { Bulb, Pip, Bell, Pot, Hive, Cap };
enum class Paper : uint8 { Water = 0, Dirt = 64, Grass = 128, Plain = 255 };

// Triangle batches are flat for cliffs/architecture and smooth on hero pieces.
// The fourth vertex channel selects a painted surface, or alpha on decals.
struct Batch
{
    TArray<P> pos, normal;
    TArray<int32> indices;
    TArray<FColor> color;
    TArray<FVector2D> uv;
    static void LoadNursery();
    int Vertex(P point, P n, Color c, uint8 alpha = 255);
    void Triangle(int a, int b, int c);
    void Face(P a, P b, P c, Color col, P out, bool both=false);
    void Quad(P a, P b, P c, P d, Color low, Color high, P out, uint8 channel=255);
    void Box(P center, P extent, Color col, FRotator rot = FRotator::ZeroRotator);
    void Ball(P center, P scale, Color col, int n=10, int rings=6, FRotator rot=FRotator::ZeroRotator, bool flat=false);
    void Tube(P a, P b, double r1, double r2, Color col, int n=8, bool caps=true);
    void Link(P a, P b, double r, Color col, int n=7) { Tube(a,b,r,r,col,n); }
    void Hoop(P center, P axis, double radius, double width, Color col, int n=16, int sides=6);
    void Disc(P center, P axis, double radius, Color col, int n=20);
    void Shade(P center, double rx, double ry, uint8 alpha, Color col=0x37274b);
    void Model(Part part, P center, P scale, Color low, Color high, FRotator rot=FRotator::ZeroRotator);
    void Add(const Batch& other, P origin, FRotator rotation=FRotator::ZeroRotator, double scale=1);
    void Upload(UProceduralMeshComponent* component) const;
};
}
