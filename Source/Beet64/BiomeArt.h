#pragma once

#include "GardenArt.h"

namespace orchard
{
Palette BiomeColors(int index);
void BiomeVista(Landscape& land, const garden::Course& c);
void BiomeDress(Landscape& land, const garden::Course& c);
bool BiomePlatform(Batch& b, const garden::Plot& plot, int index);
}
