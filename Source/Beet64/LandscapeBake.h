#pragma once
#include "GardenArt.h"

namespace orchard
{
// This data holds CPU geometry only. A worker may tessellate a course without
// accessing actors, render resources, textures or any UObject.
struct LandscapeBake
{
    Landscape land;
    TArray<Batch> terrain,scenery;
    int upload=0,detailStart=0;
    explicit LandscapeBake(int course):land(course){}
    void Make(const garden::Course& level);
    void Partition(Batch& source);
};
using Draft=TSharedPtr<LandscapeBake,ESPMode::ThreadSafe>;
}
