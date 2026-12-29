#include "BeetPawn.h"
#include "Castle.h"
#include "Camera/CameraTypes.h"
#include "Components/ExponentialHeightFogComponent.h"
#include "Components/PlanarReflectionComponent.h"

void ABeetPawn::Atmosphere()
{
    bool indoors=Run.index==garden::Hub && Run.beet.p.x>garden::GateX+180;
    int quality=Book->Quality;
    // The exterior lagoon is hidden by the castle floor. Disable its extra
    // view inside, while a live destination can be rendering in a canvas.
    int reflection=indoors ? 0 : quality;
    if(reflection!=ReflectionQuality)
    {
        if(Mirror) { Mirror->DestroyComponent(); Mirror=nullptr; }
        if(reflection)
        {
            Mirror=NewObject<UPlanarReflectionComponent>(this);
            Mirror->SetMobility(EComponentMobility::Movable);
            Mirror->ScreenPercentage=reflection==2?54:32;
            Mirror->DistanceFromPlaneFadeoutStart=2;
            Mirror->DistanceFromPlaneFadeoutEnd=24;
            Mirror->AngleFromPlaneFadeStart=19;
            Mirror->AngleFromPlaneFadeEnd=38;
            Mirror->NormalDistortionStrength=58;
            Mirror->ExtraFOV=3;
            Mirror->PrefilterRoughness=.018f;
            Mirror->PrefilterRoughnessDistance=725;
            Mirror->SetWorldScale3D(FVector(34,26,1));
            Mirror->SetWorldLocation(WorldArt.origin+FVector(4000,0,garden::WaterZ));
            Mirror->RegisterComponent();
        }
        ReflectionQuality=reflection;
    }
    if(!Haze)
    {
        Haze=NewObject<UExponentialHeightFogComponent>(this);
        Haze->SetMobility(EComponentMobility::Movable);
        Haze->SetWorldLocation(FVector(0,0,71));
        Haze->RegisterComponent();
    }
    int climate=Run.index+(indoors?32:0)+quality*64;
    const bool crossing=Page==EPage::Warp && Run.portal>=0;
    if(!crossing && ClimateId==climate) return;
    ClimateId=crossing?-1:climate;
    if(Mirror) Mirror->SetWorldLocation(WorldArt.origin+FVector(4000,0,garden::WaterZ));
    // Both views share the same world lighting. Let the gallery borrow the
    // destination's sun and fog just as the frame expands beyond the screen.
    const float amount=crossing?FMath::SmoothStep(.32f,.91f,Age/WarpDuration):0.f;
    const int target=crossing?Run.portal:Run.index;
    const bool night=orchard::Scene::Night(target);
    if(crossing && night) WorldArt.Daylight(amount);
    auto mist=[](int course)
    {
        return FLinearColor::FromSRGBColor(orchard::Paint(orchard::Colors(course).mist));
    };
    const FLinearColor light=FMath::Lerp(mist(Run.index),mist(target),amount);
    const float inside=indoors?1.f-amount:0.f;
    Haze->SetFogDensity(FMath::Lerp(night?.0085f:.0062f,.0027f,inside));
    Haze->SetFogHeightFalloff(.16f);
    Haze->SetFogMaxOpacity(.33f);
    Haze->SetStartDistance(720);
    Haze->SetFogInscatteringColor(light*.63f);
    Haze->SetDirectionalInscatteringColor(FMath::Lerp(light*.82f,FLinearColor(.92f,.61f,.29f),inside));
    Haze->SetDirectionalInscatteringExponent(7);
    Haze->SetVolumetricFog(quality>0);
    Haze->SetVolumetricFogStartDistance(193);
    Haze->SetVolumetricFogNearFadeInDistance(465);
    Haze->SetVolumetricFogDistance(quality==2?9250:5450);
    Haze->SetVolumetricFogScatteringDistribution(.47f);
    Haze->SetVolumetricFogExtinctionScale(FMath::Lerp(.95f,1.27f,inside));
    Haze->SetVolumetricFogAlbedo(FColor(225+int(30*inside),235-int(22*inside),255-int(85*inside)));
}

void ABeetPawn::Optics(FMinimalViewInfo& out) const
{
    auto& pp=out.PostProcessSettings;
    int quality=Book?Book->Quality:2;
    // Unreal's ACES filmic curve, with a lifted toe to retain the painted
    // darks in the castle. Keep clipping gentle on the emissive crystals.
    pp.bOverride_FilmSlope=true; pp.FilmSlope=.88f;
    pp.bOverride_FilmToe=true; pp.FilmToe=.415f;
    pp.bOverride_FilmShoulder=true; pp.FilmShoulder=.26f;
    pp.bOverride_FilmBlackClip=true; pp.FilmBlackClip=0;
    pp.bOverride_FilmWhiteClip=true; pp.FilmWhiteClip=.041f;
    pp.bOverride_BloomIntensity=true; pp.BloomIntensity=quality?.37f:.14f;
    pp.bOverride_BloomThreshold=true; pp.BloomThreshold=1.14f;
    pp.bOverride_BloomSizeScale=true; pp.BloomSizeScale=.82f;
    pp.bOverride_AmbientOcclusionIntensity=true; pp.AmbientOcclusionIntensity=quality?.73f:.34f;
    pp.bOverride_AmbientOcclusionPower=true; pp.AmbientOcclusionPower=1.34f;
    pp.bOverride_AmbientOcclusionRadiusInWS=true; pp.AmbientOcclusionRadiusInWS=true;
    pp.bOverride_AmbientOcclusionRadius=true; pp.AmbientOcclusionRadius=104;
    pp.bOverride_AmbientOcclusionQuality=true; pp.AmbientOcclusionQuality=quality==2?83:46;
}
