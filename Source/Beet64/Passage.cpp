#include "BeetPawn.h"
#include "Async/Async.h"
#include "Castle.h"
#include "Camera/CameraTypes.h"
#include "Components/SceneCaptureComponent2D.h"
#include "Components/DirectionalLightComponent.h"
#include "Engine/TextureRenderTarget2D.h"
#include "GameFramework/PlayerController.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "ProceduralMeshComponent.h"

using orchard::Vec;
using orchard::Up;

// The player's FOV is horizontal at 4:3 with UE's MaintainYFOV.
// The render target uses a fixed horizontal FOV. At the crossing the
// visible region of the canvas must subtend the same rays on both cameras.
double ABeetPawn::PortalLens() const
{
    int32 width=0,height=0;
    if(const auto* pc=Cast<APlayerController>(Controller)) pc->GetViewportSize(width,height);
    const double aspect=height>0 ? double(width)/height : 16./9.;
    return FMath::Max(16./9.,aspect)*.75;
}

// The textured quad is 722 by 406 cm. Trim less than a pixel on each edge
// at the render target's native resolution to hide the frame at handoff.
static constexpr double CanvasHalfWidth=360.5;

static float CaptureAngle(double playerFov,double lens)
{
    const double tangent=FMath::Tan(FMath::DegreesToRadians(playerFov*.5))*lens;
    return float(FMath::RadiansToDegrees(FMath::Atan(tangent))*2);
}

void ABeetPawn::FRoom::Cancel()
{
    Requested=-1;
    Worker=TFuture<orchard::Draft>();
    Draft.Reset();
    Scene.Reset();
}
void ABeetPawn::ReleaseScenes()
{
    if(PortalCamera) PortalCamera->ClearShowOnlyComponents();
    for(auto& room:Rooms) room.Cancel();
    KeepArt.Reset();
    ReadyCastle.Reset();
    WorldArt.Reset();
    PreviewId=-1; PreviewOpen=false;
    PreviewBlend=WarmTime=0;
}

void ABeetPawn::EnterCastle()
{
    if(KeepArt.owner)
    {
        const int course=WorldArt.id;
        auto& room=Rooms[course%4];
        room.Cancel();
        room.Game.load(course,Book->Get(course));
        WorldArt.Show(false);
        WorldArt.rescueTime=0;
        WorldArt.particles.Reset();
        WorldArt.lastFlag=WorldArt.lastFlowers=-1;
        Swap(WorldArt,room.Scene);
        room.Requested=course;
        Swap(KeepArt,WorldArt);
        WorldArt.Show(true);
        WorldArt.Dress(CrownWorn,Book->Paint==255);
        WorldArt.travelTime=WorldArt.warpAlpha=0;
        WorldArt.particles.Reset();
        for(auto* paint:WorldArt.paints) if(paint)
        {
            paint->SetScalarParameterValue(TEXT("Blend"),0);
            paint->SetScalarParameterValue(TEXT("Pulse"),.12f);
        }
    }
    else if(ReadyCastle.owner)
    {
        WorldArt.Reset();
        Swap(WorldArt,ReadyCastle);
        WorldArt.Show(true);
        WorldArt.Dress(CrownWorn,Book->Paint==255);
    }
    else WorldArt.Build(this,Run,CrownWorn,Book->Paint==255);
    WorldArt.Reunite(Book->Album());
    PreviewId=-1; PreviewOpen=false;
    PreviewBlend=0;
    WarmTime=.25f;
    MakePreview();
}

void ABeetPawn::EnterStage(int id,garden::Progress data,bool replay)
{
    if(PortalCamera) PortalCamera->ClearShowOnlyComponents();
    bool castle=WorldArt.id==garden::Hub;
    auto& room=Rooms[id%4];
    if(castle)
    {
        WorldArt.Show(false);
        Swap(KeepArt,WorldArt);
    }
    if(castle && !replay && room.Scene.id==id && room.Scene.body)
    {
        Swap(WorldArt,room.Scene);
        Run=MoveTemp(room.Game);
        room.Requested=-1;
        WorldArt.Show(true);
        WorldArt.warpAlpha=0;
        WorldArt.Dress(Book->Crown && Book->TotalSeeds()>=64,Book->Paint==255);
    }
    else
    {
        Run.load(id,data);
        if(KeepArt.owner) room.Cancel();
        // The castle can be resident under the title screen as well as in
        // KeepArt. Reserve its origin for it even on direct course starts.
        const FVector location(114000.*(1+id%4),0,0);
        WorldArt.Build(this,Run,Book->Crown && Book->TotalSeeds()>=64,Book->Paint==255,location);
    }
    PreviewId=-1; PreviewOpen=false;
}

bool ABeetPawn::Prepare(int id,bool immediate)
{
    auto& room=Rooms[id%4];
    if(room.Scene.id==id && room.Scene.body) return true;
    if(room.Requested!=id)
    {
        room.Cancel();
        room.Requested=id;
        room.Game.load(id,Book->Get(id));
        room.Worker=Async(EAsyncExecution::ThreadPool,[id,level=room.Game.level]() -> orchard::Draft
        {
            auto draft=MakeShared<orchard::LandscapeBake,ESPMode::ThreadSafe>(id);
            draft->Make(level);
            return draft;
        });
    }
    if(!room.Draft)
    {
        if(!immediate && !room.Worker.IsReady()) return false;
        room.Draft=room.Worker.Get();
        room.Worker=TFuture<orchard::Draft>();
        room.Scene.BeginGeometry(this,room.Game,room.Draft->land,FVector(114000.*(1+id%4),0,0),true);
        if(!immediate) return false;
    }
    if(!room.Scene.UploadGeometry(*room.Draft,room.Game,immediate?0:.0026)) return false;
    room.Scene.FinishGeometry(room.Game,CrownWorn,Book->Paint==255);
    room.Draft.Reset();
    return true;
}

// Prewarm canvases as the gallery door opens. Limit registration to one scene
// at a time. The live painting renders only its destination's mesh list.
void ABeetPawn::WarmGallery(float dt)
{
    WarmTime-=dt;
    int closest=-1;
    float best=1230;
    for(const auto& frame:Run.level.items)
    {
        if(frame.type!=garden::Thing::Painting || !Run.frameOpen(frame.value)) continue;
        garden::V d=Run.beet.p-frame.p;
        float distance=d.flat().size();
        if(distance<best && d.dot(frame.travel)>0)
        {
            best=distance;
            closest=frame.value;
        }
    }
    if(PreviewId!=closest && PreviewId>=0)
    {
        auto* mat=WorldArt.paints[PreviewId];
        mat->SetScalarParameterValue(TEXT("Blend"),0);
        mat->SetScalarParameterValue(TEXT("Pulse"),.12f);
        Rooms[PreviewId%4].Scene.Show(false);
        PreviewId=-1; PreviewOpen=false;
        PreviewBlend=0;
    }
    if(closest>=0)
    {
        if(!Prepare(closest)) return;
        Capture(closest,dt,false);
        // A short hysteresis band prevents the painting from flickering
        // when the player stops at the edge of its reveal.
        PreviewOpen=best<(PreviewOpen?928.f:807.f);
        PreviewBlend=FMath::FInterpConstantTo(PreviewBlend,PreviewOpen?1.f:0.f,dt,2.82f);
        auto* mat=WorldArt.paints[closest];
        mat->SetScalarParameterValue(TEXT("Blend"),PreviewBlend);
        mat->SetScalarParameterValue(TEXT("Pulse"),.12f+PreviewBlend*.18f+2.1f*PreviewBlend*(1-PreviewBlend));
    }
    if(WarmTime>0) return;
    int wing=NearestWing();
    if(wing<0 || !(Run.keys&(1<<wing))) return;
    if((Run.beet.p-garden::Door(wing)).flat().size()>2910) return;
    for(int j=0;j<4;j++)
    {
        int id=wing*4+j;
        if(Run.frameOpen(id) && (Rooms[j].Scene.id!=id || !Rooms[j].Scene.body))
        {
            if(Prepare(id)) WarmTime=.035f;
            break;
        }
    }
}

void ABeetPawn::Capture(int id,float dt,bool moving)
{
    if(!Prepare(id,moving)) return;
    auto& room=Rooms[id%4];
    MakePreview();
    PortalCamera->FOVAngle=CaptureAngle(76,PortalLens());
    if(PreviewId!=id)
    {
        if(PreviewId>=0)
        {
            WorldArt.paints[PreviewId]->SetScalarParameterValue(TEXT("Blend"),0);
            Rooms[PreviewId%4].Scene.Show(false);
        }
        PortalCamera->ClearShowOnlyComponents();
        for(auto* mesh:room.Scene.pieces) PortalCamera->ShowOnlyComponent(mesh);
        PreviewId=id;
        PreviewOpen=false;
        CaptureTime=0;
        WorldArt.paints[id]->SetTextureParameterValue(TEXT("Preview"),Preview);
    }
    CaptureTime-=dt;
    if(CaptureTime>0 && !moving) return;
    CaptureTime=1.f/24;
    FVector feet=Vec(room.Game.beet.p);
    FRotator angle(-21,0,0);
    const float distance=Book->CameraDistance(id);
    float reach=distance;
    FVector eye=room.Scene.FollowCamera(room.Game,feet,angle,distance,reach,0);
    // Only one beet crosses the frame. Its castle pose winds down over
    // .61 s, then its destination pose grows from the last glimmer.
    room.Scene.warpAlpha=moving && Page==EPage::Warp ? 1.f-FMath::SmoothStep(.565f,.804f,Age) : 1.f;
    room.Scene.Animate(room.Game,dt,Clock,false,false,eye);
    PortalCamera->SetWorldLocationAndRotation(eye+room.Scene.origin,angle);
    PortalCamera->CaptureScene();
}

void ABeetPawn::MakePreview()
{
    if(!PortalCamera)
    {
        Preview=NewObject<UTextureRenderTarget2D>(this);
        Preview->ClearColor=FLinearColor(.19f,.58f,.89f);
        Preview->InitCustomFormat(1600,900,PF_FloatRGBA,true);
        Preview->UpdateResourceImmediate(true);
        PortalCamera=NewObject<USceneCaptureComponent2D>(this);
        PortalCamera->bCaptureEveryFrame=false;
        PortalCamera->bCaptureOnMovement=false;
        PortalCamera->bAlwaysPersistRenderingState=true;
        PortalCamera->CaptureSource=SCS_SceneColorHDR;
        PortalCamera->PrimitiveRenderMode=ESceneCapturePrimitiveRenderMode::PRM_UseShowOnlyList;
        PortalCamera->TextureTarget=Preview;
        PortalCamera->FOVAngle=CaptureAngle(76,PortalLens());
        PortalCamera->RegisterComponent();
    }
}

void ABeetPawn::ReturnToGallery()
{
    if(Run.index==garden::Hub) return;
    const int exit=Run.index;
    if(Book->Gentle || !KeepArt.owner) { Garden(exit); return; }
    MakePreview();
    PortalCamera->FOVAngle=CaptureAngle(Zoom,PortalLens());
    PortalCamera->ClearShowOnlyComponents();
    for(auto* mesh:WorldArt.pieces)
        if(!WorldArt.TravellingPart(mesh)) PortalCamera->ShowOnlyComponent(mesh);
    PortalCamera->SetWorldLocationAndRotation(Eye+WorldArt.origin,View);
    PortalCamera->CaptureScene();
    PortalCamera->ClearShowOnlyComponents();
    Garden(exit);
    Returning=exit;
    auto* paint=WorldArt.paints[exit];
    paint->SetTextureParameterValue(TEXT("Preview"),Preview);
    paint->SetScalarParameterValue(TEXT("Blend"),1);
    paint->SetScalarParameterValue(TEXT("Pulse"),0);
    PlaySound(TEXT("Swoosh"),.8f,.83f);
    Open(EPage::Return);
    ReturnCamera();
}

void ABeetPawn::ReturnCamera()
{
    const auto* frame=Run.level.find(garden::Thing::Painting,Returning);
    FVector n=Vec(frame->travel),a(n.Y,-n.X,0);
    FVector door=Vec(frame->p);
    FVector center=door+Up(294)+n*34;
    FVector seat=Vec(Run.beet.p)+n*71+Up(89);
    const double t=FMath::Clamp(double(Age)/ReturnDuration,0.,1.);
    double approach=FMath::SmoothStep(.043,.54,t);
    double arc=UE_DOUBLE_PI*FMath::SmoothStep(.32,1.,t);
    FVector start=center+n*(CanvasHalfWidth/(PortalLens()*FMath::Tan(FMath::DegreesToRadians(38.))));
    double tilt=FMath::DegreesToRadians(double(Elevation));
    // The widest zoom may be against the picture frame. End at the same
    // unobstructed distance as the first playable frame of the gallery.
    FRotator look(-Elevation,Yaw,0);
    float reach=Distance;
    WorldArt.FollowCamera(Run,Vec(Run.beet.p),look,Distance,reach,0);
    const double radius=FMath::Lerp(double(Distance),double(reach),FMath::SmoothStep(.71,.97,t));
    FVector path=seat+((n*FMath::Cos(arc)+a*FMath::Sin(arc))*FMath::Cos(tilt)+Up(FMath::Sin(tilt)))*radius;
    Eye=FMath::Lerp(start,path,approach);
    View=(FMath::Lerp(center,seat,approach)-Eye).Rotation();
    Zoom=76;
    auto* mat=WorldArt.paints[Returning];
    mat->SetScalarParameterValue(TEXT("Blend"),1-FMath::SmoothStep(.06,.54,t));
    mat->SetScalarParameterValue(TEXT("Pulse"),.12+2.1*FMath::Sin(t*UE_DOUBLE_PI));
}

void ABeetPawn::Warp(int id)
{
    Capture(id,0,true);
    Open(EPage::Warp);
}

void ABeetPawn::WarpCamera(float dt)
{
    int id=Run.portal;
    const auto* frame=Run.level.find(garden::Thing::Painting,id);
    if(!frame) return;
    const FVector normal=Vec(frame->travel);
    const FVector destination=Vec(frame->p)+Up(294)+normal*34;
    float f=FMath::Clamp(Age/WarpDuration,0.f,1.f);
    float ease=FMath::SmoothStep(0.f,.927f,f);
    Capture(id,dt,true);
    auto* mat=WorldArt.paints[id];
    mat->SetScalarParameterValue(TEXT("Blend"),FMath::Lerp(PreviewBlend,1.f,FMath::SmoothStep(0.f,.73f,f)));
    mat->SetScalarParameterValue(TEXT("Pulse"),(1.f-ease)*(.79f+3.6f*FMath::Sin(f*UE_PI)));
    FVector end=destination+normal*(CanvasHalfWidth/(PortalLens()*FMath::Tan(FMath::DegreesToRadians(38.))));
    Eye=FMath::Lerp(TransitionEye,end,ease);
    View=FQuat::Slerp(TransitionView.Quaternion(),(-normal).Rotation().Quaternion(),ease).Rotator();
    Zoom=FMath::Lerp(TransitionFov,76.f,ease);
}
