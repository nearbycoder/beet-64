#include "LandscapeBake.h"
#include "CastleArt.h"

namespace orchard
{
void OrchardDetails(Landscape& land,const garden::Course& course);
void AlpineDetails(Landscape& land,const garden::Course& course);
void CelestialDetails(Landscape& land,const garden::Course& course);

void LandscapeBake::Partition(Batch& source)
{
    constexpr int budget=18300;
    if(source.pos.Num()<=budget) {scenery.Add(MoveTemp(source));return;}
    // Remap by vertex index, splitting only on triangle boundaries. Duplicate
    // the rare shared edge in two pieces so no triangle loses a normal or UV.
    TArray<int32> remap;
    remap.Init(-1,source.pos.Num());
    int32 base=0;
    Batch part;
    for(int j=0;j<source.indices.Num();j+=3)
    {
        if(part.pos.Num()+3>budget)
        {
            base+=part.pos.Num();
            scenery.Add(MoveTemp(part));
            part=Batch{};
        }
        for(int k=0;k<3;k++)
        {
            int i=source.indices[j+k];
            if(remap[i]<base)
            {
                remap[i]=base+part.pos.Add(source.pos[i]);
                part.normal.Add(source.normal[i]);
                part.uv.Add(source.uv[i]);
                part.color.Add(source.color[i]);
            }
            part.indices.Add(remap[i]-base);
        }
    }
    if(!part.pos.IsEmpty()) scenery.Add(MoveTemp(part));
    source=Batch{};
}

void LandscapeBake::Make(const garden::Course& level)
{
    land.Backdrop(level);
    land.Dress(level);
    if(land.index==garden::Hub) keep::Gardens(land);
    else if(land.index<8) OrchardDetails(land,level);
    else if(land.index<16) AlpineDetails(land,level);
    else CelestialDetails(land,level);
    if(land.index<garden::Hub && land.index%2==1) land.Arena(level);
    Partition(land.far);
    detailStart=scenery.Num();
    Partition(land.detail);
    terrain.Reserve(int(level.plots.size()));
    for(const auto& plot:level.plots)
    {
        Batch& b=terrain.AddDefaulted_GetRef();
        land.MakePlot(b,plot);
    }
}
}
