#include "BeetPawn.h"

void UHarvestSave::Validate()
{
    Seeds.SetNumZeroed(garden::CourseCount);
    Flowers.SetNumZeroed(garden::CourseCount);
    Flags.SetNumZeroed(garden::CourseCount);
    Completed&=(1<<garden::CourseCount)-1;
    Paint&=255;
    Current=FMath::Clamp(Current,-1,garden::CourseCount-1);
    for(int i=0;i<garden::CourseCount;i++)
    {
        const auto field=garden::makeCourse(i);
        Seeds[i]&=field.seeds>=32 ? -1 : int32((1u<<field.seeds)-1u);
        Flowers[i]&=15;
        Flags[i]=FMath::Clamp(Flags[i],0,field.flags);
    }
    if(Current>=0 && !(Keys()&(1<<(Current/4)))) Current=-1;
    Music=FMath::Clamp(Music,0,10);
    Effects=FMath::Clamp(Effects,0,10);
    Sense=FMath::Clamp(Sense,1,10);
    // Profiles made before per-device sliders inherit the player's look speed.
    PadSense=FMath::Clamp(PadSense?PadSense:Sense,1,10);
    SwipeSense=FMath::Clamp(SwipeSense?SwipeSense:Sense,1,10);
    CameraPull=FMath::IsFinite(CameraPull)?FMath::Clamp(CameraPull,-1.f,1.f):0.f;
    StickZone=FMath::Clamp(StickZone,0,2);
    Vibration=FMath::Clamp(Vibration,0,2);
    Quality=FMath::Clamp(Quality,0,2);
}

float UHarvestSave::CameraDistance(int course) const
{
    // Zero keeps the art-directed starting distance. Both the gallery and
    // course cameras can reach the same close and wide endpoints.
    const float start=course==garden::Hub?682.f:622.f;
    return FMath::Lerp(start,CameraPull<0?428.f:910.f,FMath::Abs(CameraPull));
}

garden::Progress UHarvestSave::Get(int id) const
{
    if(!Seeds.IsValidIndex(id)) return {};
    return {uint32(Seeds[id]),uint8(Flowers[id]),uint8(Flags[id]),bool(Completed&(1<<id))};
}

garden::Album UHarvestSave::Album() const
{
    garden::Album album;
    for(int j=0;j<garden::CourseCount;j++) album.pages[j]=Get(j);
    album.brassKey=BrassKey;
    return album;
}
int UHarvestSave::TotalSeeds() const { return Album().totalSeeds(); }
int UHarvestSave::TotalBabies() const { return Album().totalBabies(); }
int UHarvestSave::Keys() const { return Album().keys(); }
int UHarvestSave::Wards() const { return Album().wards(); }
int UHarvestSave::PaintCount() const
{
    garden::Progress data;
    data.seeds=uint32(Paint);
    return data.seedCount();
}
