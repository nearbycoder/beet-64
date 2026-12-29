#pragma once
#include "BiomeArtModels.h"

namespace orchard::alpine
{
using biome::Across;
using biome::Forward;
using biome::Yaw;
using biome::Dial;
using biome::Blade;
using biome::Gem;
using biome::Star;
using biome::Fir;
using biome::Honey;
using biome::Linen;
using biome::Snow;
using biome::Navy;
using biome::Vermilion;
using biome::Butter;
using biome::Lagoon;

// The models look down local +X. All dimensions are centimetres, with Z=0
// on the deck, lawn or waterline. A ledge is a distant, unplayable shore.
inline void Set(Batch& b,const Batch& shape,P p,double yaw=0,double size=1)
{
    b.Add(shape,p,Yaw(yaw),size);
}

inline void Beam(Batch& b,P a,P d,double halfWidth,double halfHeight,Color col)
{
    b.Box((a+d)*.5,P((d-a).Size()*.5,halfWidth,halfHeight),col,(d-a).Rotation());
}

inline void Band(Batch& b,P p,double bottom,double top,double radius,Color c,int sides=10)
{
    b.Link(p+Up(bottom),p+Up(top),radius,c,sides);
}

// Model a smooth bent tusk, pipe or tail. Tangents at the joints share a
// ring, so that the hollow of a bend has neither open seams nor flat caps.
struct Bend { P p; double radius; };
void Carve(Batch& b,const Bend* vertices,int count,P side,Color base,Color tip,int facets=8);
void Ledge(Batch& b,P p,double depth,double width,double yaw,Color wall,Color cap,Color band);
void Window(Batch& b,P p,double w,double h,Color trim,Color glass);
void Swag(Batch& b,P a,P d,double drop,Color line,Color first,Color second,int flags);

// Rims keep every plant on the flat part of a static lawn. Larger objects
// are individually placed, small accents fill only the unoccupied corners.
struct Rims
{
    Landscape& land;
    const garden::Course& course;
    struct Spot { P p; double radius; };
    TArray<Spot> taken;
    explicit Rims(Landscape& scenery,const garden::Course& level);
    bool Plant(const Batch& model,double x,double y,double angle,double scale,double radius);
    void Scatter(const Batch& a,const Batch& b,double radius);
};

void Snowcap(Landscape& land,Rims& rim);
void Clockwork(Landscape& land,Rims& rim);
void Aurora(Landscape& land,Rims& rim);
void Glacier(Landscape& land,Rims& rim);
void Caravan(Landscape& land,Rims& rim);
void Canyon(Landscape& land,Rims& rim);
void Kiln(Landscape& land,Rims& rim);
void Crucible(Landscape& land,Rims& rim);
}
