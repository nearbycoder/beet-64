#pragma once

#include "BiomeArtModels.h"

// The course art uses the same coordinates as the plots. Buildings face local
// +X, footings start at the water line, and a garden prop's origin is its foot.
namespace orchard::banks
{
using biome::Across;
using biome::Blade;
using biome::Dial;
using biome::Forward;
using biome::Yaw;
using biome::Linen;
using biome::Bark;
using biome::Honey;
using biome::Butter;
using biome::Navy;
using biome::Lagoon;
using biome::Vermilion;
constexpr double Sea = garden::WaterZ;

inline void Timber(Batch& b,P a,P d,double halfWidth,double halfDepth,Color color)
{
    b.Box((a+d)*.5,P((d-a).Size()*.5,halfWidth,halfDepth),color,(d-a).Rotation());
}

inline void Strut(Batch& b,P a,P d,double r,Color color)
{
    b.Tube(a,d,r,r,color,5,false);
}

inline void Boulder(Batch& b,P p,P size,Color stone,double yaw=0)
{
    b.Ball(p,size,stone,7,4,Yaw(yaw),true);
}

inline P Arc(P a,P d,double sag,double t)
{
    return a+(d-a)*t-Up(4*sag*t*(1-t));
}

void Cords(Batch& b,P a,P d,double sag,double radius,Color line,int panels=8);
void Wake(Batch& b,P p,double radius,Color foam,double turn=0);
void Bank(Batch& b,P top,double radius,Color base,Color soil,Color grass);
void Rosette(Batch& b,P p,double h,double turn,Color dark,Color light,int leaves=7);
void Margins(Landscape& land,const garden::Course& course);
void Inland(Landscape& land);
void Coast(Landscape& land);

// Small vignettes on a few specific lawns. Shrubs and shell beds are separate
// from these pieces so each region can budget its own geometry.
void GardenPatch(Batch& b,int course,int variant);
void BeachPatch(Batch& b,int course,int variant);
}
