#pragma once
#include "GardenArt.h"

namespace orchard
{
Color Heraldry(int wing);
void Seal(Batch& m);

namespace keep
{
constexpr Color Gold=0xf5a52e, Honey=0xffda69, Ivory=0xffefd7, Stone=0xe2c6a2,
    Warm=0xac6e53, Plum=0x58234c, Wine=0x951e50, Rosy=0xe93a5e, Navy=0x222451,
    Teal=0x08717e, Mint=0x48cab2;
void Arch(Batch& m,P seat,double rad,double width,double depth,Color a,Color b,int n=19);
void Crest(Batch& m,P at,double r,Color velvet);
void Glass(Batch& m,P at,double radius,Color hue);
void Roundel(Batch& m,P at,double radius,Color color);
void Hall(Batch& stone,Batch& glow,Batch& shade);
void Gallery(Batch& stone,Batch& glow,Batch& shade,int wing);
void Exterior(Batch& stone,Batch& glow);
void Gardens(Landscape& land);
void PracticeWall(Batch& m,const garden::Plot& plot);
void Exhibits(Batch& m,Batch& shine,int wing);
}
}
