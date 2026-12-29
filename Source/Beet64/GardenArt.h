#pragma once
#include "OrchardMesh.h"

namespace orchard
{
struct Palette
{
    Color turf, edge, loam, rock, leaf, tip, water, surf, mist, horizon, sky, cloud;
};

Palette Colors(int index);

struct Landscape
{
    Palette ink;
    int index;
    FRandomStream rng;
    Batch sky, far, water, detail, soft, rotors, glints;
    P mill;
    explicit Landscape(int course);
    void Backdrop(const garden::Course& c);
    void MakePlot(Batch& shape, const garden::Plot& plot);
    void Dress(const garden::Course& c);
    void Arena(const garden::Course& c);
    void Tree(P p,double size,int kind);
    void Blossom(P p,double size,Color petals);
    void Mill(P p,double yaw);
    void Fence(P a, P b);
};

enum class Costume { Normal, Harvest, Painter };
void Body(Batch& m,Costume suit);
void Eyes(Batch& m);
void Top(Batch& m, int i, Costume suit);
void Boot(Batch& m,int side,Costume suit);
void Arm(Batch& m,int side,Costume suit);
void Prop(Batch& m, garden::Thing kind, int value, int course);
void Leaf(Batch& m,P base,P tip,P normal,double width,double arch,Color green, Color lime, bool veins);
void Petals(Batch& m,P c,P normal,double width,Color col,Color core,int count=8);
void Spark(Batch& m,P p,P right,P up,Color c);
}
