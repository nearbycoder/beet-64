#include "BeetPawn.h"
#include "CastArt.h"
#include "Castle.h"
#include "Camera/CameraTypes.h"
#include "Components/AudioComponent.h"
#include "Components/SceneComponent.h"
#include "Engine/Engine.h"
#include "Framework/Application/SlateApplication.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Misc/CommandLine.h"
#include "Sound/SoundWave.h"
#include "UnrealClient.h"

using orchard::Vec;
using orchard::Up;
using orchard::Ray;
namespace
{
const TCHAR* HarvestSlotName=TEXT("Harvest");
const TCHAR* HarvestBackupName=TEXT("HarvestBackup");
const FName Tracks[]={TEXT("Farm"),TEXT("Honey"),TEXT("Moon"),TEXT("Castle"),TEXT("Tide"),
    TEXT("Frost"),TEXT("Ember"),TEXT("Cloud"),TEXT("Twilight"),TEXT("Duel")};
int Score(int index)
{
    if(index==garden::Hub) return 3;
    if(index<3) return index;
    if(index==3) return 0;
    return 3+index/4;
}
}

ABeetMode::ABeetMode()
{
    PlayerControllerClass=ABeetController::StaticClass();
    DefaultPawnClass=ABeetPawn::StaticClass();
    HUDClass=ABeetHUD::StaticClass();
}

ABeetPawn::ABeetPawn()
{
    PrimaryActorTick.bCanEverTick=true;
    RootComponent=CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
    bUseControllerRotationYaw=false;
    bUseControllerRotationPitch=false;
    Music=CreateDefaultSubobject<UAudioComponent>(TEXT("Score"));
    LastMusic=CreateDefaultSubobject<UAudioComponent>(TEXT("Fade"));
    for(auto* channel:{Music.Get(),LastMusic.Get()})
    {
        channel->SetupAttachment(RootComponent);
        channel->bAutoActivate=false;
        channel->bIsUISound=true;
        channel->bAllowSpatialization=false;
    }
}

void ABeetPawn::BeginPlay()
{
    Super::BeginPlay();
#if !UE_BUILD_SHIPPING
    IsTest=FParse::Value(FCommandLine::Get(),TEXT("BeetShot="),Shot) || FParse::Param(FCommandLine::Get(),TEXT("BeetTest"));
#endif
    if(!IsTest)
    {
        for(const TCHAR* slot:{HarvestSlotName,HarvestBackupName})
        {
            TArray<uint8> data;
            if(!UGameplayStatics::DoesSaveGameExist(slot,0) || !UGameplayStatics::LoadDataFromSlot(data,slot,0)) continue;
            if(data.Num()<16 || FMemory::Memcmp(data.GetData(),"GVAS",4)) continue;
            Book=Cast<UHarvestSave>(UGameplayStatics::LoadGameFromMemory(data));
            if(Book)
            {
                LastHarvest=MoveTemp(data);
                Dirty=slot==HarvestBackupName;
                if(Dirty) LastHarvest.Reset();
                break;
            }
        }
    }
    if (!Book) Book=NewObject<UHarvestSave>(this);
    Book->Validate();
    if(FPlatformMisc::SupportsTouchInput() || FParse::Param(FCommandLine::Get(),TEXT("BeetTouch")) ||
       FParse::Param(FCommandLine::Get(),TEXT("faketouches"))) Scheme=EControls::Touch;
    if(!IsTest && FSlateApplication::IsInitialized())
    {
        auto& slate=FSlateApplication::Get();
        HadGamepad=slate.IsGamepadAttached();
        if(Scheme!=EControls::Touch && HadGamepad) Scheme=EControls::Xbox;
        slate.OnApplicationActivationStateChanged().AddUObject(this,&ABeetPawn::Activated);
    }
    for(const TCHAR* clip : {TEXT("Hop"),TEXT("Swoosh"),TEXT("Land"),TEXT("Seed"),TEXT("Flower"),
        TEXT("Bounce"),TEXT("Ouch"),TEXT("Thud"),TEXT("Splash"),TEXT("Bell"),TEXT("Button"),
        TEXT("Farm"),TEXT("Honey"),TEXT("Moon"),TEXT("Castle"),TEXT("Tide"),TEXT("Frost"),
        TEXT("Ember"),TEXT("Cloud"),TEXT("Twilight"),TEXT("Duel")})
    {
        FString path=FString::Printf(TEXT("/Game/Audio/%s.%s"),clip,clip);
        if(auto* w=LoadObject<USoundWave>(nullptr,*path)) Clips.Add(FName(clip),w);
    }
    Title();
    Atmosphere();
#if !UE_BUILD_SHIPPING
    if(IsTest) TestStart();
#endif
}

void ABeetPawn::Remember()
{
    int i=Run.index;
    if(i==garden::Hub) { Book->Paint=Run.progress.seeds; Book->BrassKey=(Run.keys&1)!=0; Dirty=true; return; }
    Book->Seeds[i]|=int32(Run.progress.seeds);
    Book->Flowers[i]|=Run.progress.blooms;
    if(!ReplayRun) Book->Flags[i]=Run.progress.flag;
    if (Run.progress.cleared) Book->Completed|=1<<i;
    Book->Current=i;
    Dirty=true;
}

void ABeetPawn::Save()
{
    if(!Dirty || IsTest || !Book) return;
    SinceWrite=0;
    TArray<uint8> data;
    SaveError=!UGameplayStatics::SaveGameToMemory(Book,data);
    if(!SaveError && (ResetBackup || data!=LastHarvest))
    {
        // Keep the last known readable version while the new slot is written.
        // Erasing from the menu replaces both slots, including the backup.
        const TArray<uint8>& previous=(ResetBackup || LastHarvest.IsEmpty())?data:LastHarvest;
        SaveError=!UGameplayStatics::SaveDataToSlot(previous,HarvestBackupName,0)
               || !UGameplayStatics::SaveDataToSlot(data,HarvestSlotName,0);
        if(!SaveError) { LastHarvest=MoveTemp(data); ResetBackup=false; }
    }
    Dirty=SaveError;
}

void ABeetPawn::EndPlay(const EEndPlayReason::Type reason)
{
    if(FSlateApplication::IsInitialized())
        FSlateApplication::Get().OnApplicationActivationStateChanged().RemoveAll(this);
    Save();
    Super::EndPlay(reason);
}

void ABeetPawn::PlaySound(FName name,float volume,float pitch)
{
    if(Book->Effects==0) return;
#if !UE_BUILD_SHIPPING
    if(Reel) UE_LOG(LogTemp,Display,TEXT("Reel SFX %d %s %.5f %.5f"),ReelFrames,*name.ToString(),volume*Book->Effects*.091f,pitch);
#endif
    if(const auto* clip=Clips.Find(name))
        UGameplayStatics::PlaySound2D(this,clip->Get(),volume*Book->Effects*.091f,pitch);
}
void ABeetPawn::Track(int index)
{
    if(MusicIndex!=index)
    {
        MusicIndex=index;
        Swap(Music,LastMusic);
        if(LastMusic->IsPlaying()) LastMusic->FadeOut(.75f,0.f);
        Music->Stop();
        if(const auto* clip=Clips.Find(Tracks[index]))
        {
            Music->SetSound(clip->Get());
            Music->FadeIn(.64f);
        }
    }
    UpdateMusic();
}
void ABeetPawn::UpdateMusic()
{
    float gain=Page==EPage::Play || Page==EPage::Title || Page==EPage::Options || Page==EPage::Tuning ? .052f : .024f;
    Music->SetVolumeMultiplier(Book->Music*gain);
}

void ABeetPawn::Toast(const FString& message,float seconds) { Note=message; NoteTime=seconds; }

void ABeetPawn::OnCue(const garden::Event& e)
{
    using C=garden::Cue;
    WorldArt.Event(e);
    if(UsingPad() && Book->Vibration && !IsTest) Rumble(e.cue,e.arg);
#if !UE_BUILD_SHIPPING
    if(IsTest) TestedCues|=(1u<<uint8(e.cue));
#endif
    switch(e.cue)
    {
    case C::Jump: PlaySound(TEXT("Hop"),.68f,.85f+.14f*e.arg); break;
    case C::Dash: PlaySound(TEXT("Swoosh"),.85f,1.17f); break;
    case C::Spin: PlaySound(TEXT("Swoosh"),.64f,1.58f); break;
    case C::Kick: PlaySound(TEXT("Hop"),.85f,1.35f); break;
    case C::Ink:
        PlaySound(TEXT("Flower"),.84f,1.3f);
        Remember();
        if(e.arg==8)
        {
            Toast(TEXT("All 8 drops! Artist scarf unlocked"),3.f);
            WorldArt.Dress(CrownWorn,true);
            WorldArt.Event(e);
        }
        else Toast(FString::Printf(TEXT("Paint drop %d of 8"),e.arg),1.65f);
        break;
    case C::Portal:
        PlaySound(TEXT("Swoosh"),1.1f,.71f);
        Warp(e.arg);
        Save();
        break;
    case C::Pound: PlaySound(TEXT("Swoosh"),.61f,.78f); break;
    case C::Land: PlaySound(e.arg?TEXT("Thud"):TEXT("Land"),e.arg?.86f:.41f); if(e.arg) HitShake=.21f; break;
    case C::Press: PlaySound(TEXT("Button")); break;
    case C::Spring: PlaySound(TEXT("Bounce")); break;
    case C::Collect:
        PlaySound(TEXT("Seed"),.69f,.96f+.04f*(e.arg%5));
        Collect=.34f;
        Remember();
        if (Book->TotalSeeds()>=64 && !CrownWorn && Book->Crown)
        {
            Toast(TEXT("64 seeds! Golden beet unlocked"),4.f);
            CrownWorn=Book->Crown;
            WorldArt.Dress(CrownWorn,Book->Paint==255);
            WorldArt.Event(e);
        }
        break;
    case C::Bloom:
        Remember(); Save();
        LastRescue=e.arg;
        Shine=2.42f;
        PlaySound(TEXT("Flower"));
        if(Focus==e.arg) Focus=-1;
        NoteTime=0;
        break;
    case C::ClaimKey:
        Remember(); Save(); PlaySound(TEXT("Bell"));
        Toast(TEXT("Orchard key! Enter the first door on the left"),3.8f);
        break;
    case C::OpenDoor:
        PlaySound(TEXT("Thud"),.7f,.73f);
        PlaySound(TEXT("Bell"),.55f,1.28f);
        Toast(FString::Printf(TEXT("%hs Gallery"),garden::wingName(e.arg)),1.85f);
        break;
    case C::Sealed:
        PlaySound(TEXT("Button"),.8f,.55f);
        Toast(TEXT("Rescue six babies and defeat the miniboss"),2.4f); break;
    case C::Challenge:
    {
        PlaySound(TEXT("Seed"),.8f,1.29f);
        Focus=e.arg;
        const auto& job=Run.level.jobs[e.arg];
        if(job.kind==garden::Job::Parcel) Toast(TEXT("Carry the parcel to the waiting baby"));
        else if(job.kind==garden::Job::Race) Toast(TEXT("Race to the waiting baby!"),1.5f);
        else Toast(FString::Printf(TEXT("%hs   %d / %d"),job.name,Run.counts[e.arg],job.amount),1.37f);
        break;
    }
    case C::RaceLost: Toast(e.arg?TEXT("Parcel dropped! Pick it up again"):TEXT("Time's up! Return to the start gate")); break;
    case C::BossWake: PlaySound(TEXT("Ouch"),.61f,.58f); break;
    case C::BossHit:
        PlaySound(TEXT("Thud"),.97f,.67f); HitShake=.29f;
        if(!e.arg) PlaySound(TEXT("Bell"),1.1f,.86f);
        break;
    case C::Stun: PlaySound(TEXT("Button"),.85f,1.51f); break;
    case C::Fire:
        PlaySound(e.arg==1?TEXT("Thud"):TEXT("Swoosh"),e.arg==2?.38f:.69f,e.arg==1?.6f:.81f);
        if(e.arg==1) HitShake=.26f;
        break;
    case C::Flag:
        PlaySound(TEXT("Flower"),.68f,1.25f);
        Toast(ReplayRun?TEXT("Replay checkpoint"):TEXT("Checkpoint saved"),1.6f);
        Remember(); Save(); break;
    case C::Fall: PlaySound(TEXT("Splash")); break;
    case C::Reset: Camera(0,true); break;
    case C::Break: case C::Defeat: PlaySound(TEXT("Thud"),.67f,1.38f); break;
    case C::Heal: PlaySound(TEXT("Seed"),.93f,.87f); break;
    case C::Hit: HitShake=.36f; PlaySound(TEXT("Ouch")); break;
    case C::Locked: Toast(Run.boss.alive()?TEXT("Defeat the guardian to free the bell"):TEXT("Rescue two baby beets to ring the bell")); PlaySound(TEXT("Button"),1,.65f); break;
    case C::Clear:
        PlaySound(TEXT("Bell")); Remember();
        Save(); Open(EPage::Result); break;
    default: break;
    }
}

bool ABeetPawn::InTitle() const
{
    return Page==EPage::Title || ((Page==EPage::Options || Page==EPage::Tuning || Page==EPage::Fields || Page==EPage::Guide || Page==EPage::Confirm) && Parent==EPage::Title);
}

void ABeetPawn::Open(EPage to,int row)
{
    if ((to==EPage::Options && Page!=EPage::Tuning && Page!=EPage::Confirm) || to==EPage::Fields || to==EPage::Guide)
        Parent=Page==EPage::Title?EPage::Title:EPage::Pause;
    if(to==EPage::Warp || to==EPage::Result)
    {
        TransitionEye=Eye;
        TransitionView=View;
        TransitionFov=Zoom;
    }
    const bool walkThrough=to==EPage::Warp || (Page==EPage::Warp && to==EPage::Play);
    garden::TouchDeck contacts=Deck;
    Page=to; Choice=row; Age=0;
    Regions.Reset();
    ReleaseInput();
    if(walkThrough) { Deck=contacts; Deck.keepWalk(); }
    Buffer=0; Interpolate=false;
    UpdateMusic();
    if (APlayerController* pc=Cast<APlayerController>(Controller))
    {
        if(to==EPage::Play || to==EPage::Warp || to==EPage::Return)
        {
            pc->SetShowMouseCursor(false);
            pc->SetInputMode(FInputModeGameOnly());
        }
        else
        {
            pc->SetShowMouseCursor(Scheme==EControls::Keyboard);
            FInputModeGameAndUI mode;
            mode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
            mode.SetHideCursorDuringCapture(false);
            pc->SetInputMode(mode);
            pc->GetMousePosition(Cursor.X,Cursor.Y);
        }
    }
}

void ABeetPawn::Title()
{
    ReleaseScenes();
    Run.load(0);
    CrownWorn=Book->Crown && Book->TotalSeeds()>=64;
    // Build the static castle once, under the Unreal startup screen. Its
    // separate origin keeps it culled until Start or Continue is selected.
    WorldArt.Build(this,Run,CrownWorn,Book->Paint==255,FVector(-114000,0,0));
    garden::Game castle;
    castle.load(garden::Hub,{},Book->Keys(),Book->Wards());
    ReadyCastle.Build(this,castle,CrownWorn,Book->Paint==255);
    ReadyCastle.Show(false);
    MakePreview();
    Open(EPage::Title);
    Track(0); Camera(0,true);
    WorldArt.Animate(Run,0,Clock,true,false,Eye);
}

void ABeetPawn::Start(int id,bool replay)
{
    id=FMath::Clamp(id,0,garden::CourseCount-1);
    auto data=Book->Get(id);
    ReplayRun=replay;
    if(replay) data={};
    EnterStage(id,data,replay);
    Focus=LastRescue=Destination=-1;
    CrownWorn=Book->Crown && Book->TotalSeeds()>=64;
    Open(EPage::Play);
    Intro=3.6f;
    TimeInField=NoteTime=Shine=Collect=HitShake=0;
    Yaw=0; Elevation=21; Distance=Book->CameraDistance(id);
    Track(Score(id));
    Camera(0,true);
    WorldArt.Animate(Run,0,Clock,false,false,Eye);
    Remember(); Save();
}

void ABeetPawn::Garden(int exit)
{
    ReplayRun=false;
    garden::Progress data;
    data.seeds=Book->Paint;
    Run.load(garden::Hub,data,Book->Keys(),Book->Wards());
    Focus=LastRescue=Destination=-1;
    Yaw=0;
    if(const auto* frame=Run.level.find(garden::Thing::Painting,exit))
    {
        Run.doors[exit/4]=1;
        Run.beet.p=frame->p+frame->travel*816;
        Run.beet.facing=frame->travel;
        Yaw=Vec(frame->travel).Rotation().Yaw;
        Run.beet.p.z=Run.level.floor(Run.beet.p+garden::V(0,0,21),0,&Run.beet.floorId);
    }
    CrownWorn=Book->Crown && Book->TotalSeeds()>=64;
    EnterCastle();
    Open(EPage::Play);
    Intro=exit<0?3.3f:0;
    TimeInField=NoteTime=Shine=Collect=HitShake=0;
    Elevation=exit<0?10:16;
    Distance=Book->CameraDistance(garden::Hub);
    Track(3);
    Camera(0,true);
    WorldArt.Animate(Run,0,Clock,false,false,Eye);
}

void ABeetPawn::StepWorld(float dt)
{
    Buffer+=dt;
    // Some display intervals (e.g. 72 and 144 Hz) sum to a few nanoseconds
    // short of a whole tick in float. Snap that boundary to keep button
    // edges on the same simulation tick as 30, 60 and 120 Hz.
    constexpr float rounding=.0000001f;
    while(Buffer+rounding>=garden::Step && Page==EPage::Play)
    {
        Buffer=FMath::Max(0.f,Buffer-garden::Step);
#if !UE_BUILD_SHIPPING
        if(Voyage) Pending=Pilot();
        if(Reel) ReelSample();
        if(IsTest && Shot==TEXT("Crossings") && Waypoint==1 && Run.index==garden::Hub)
        {
            const auto* frame=Run.level.find(garden::Thing::Painting,ShotStep);
            Pending.dir=frame->travel*-1;
            Pending.jump=Run.beet.grounded() && (frame->p-Run.beet.p).flat().size()<263;
            Pending.jumpHeld=true;
        }
#endif
        LastFoot=Run.beet.p;
        Run.tick(Pending);
        Interpolate=(Run.beet.p-LastFoot).size()<30;
        Pending.jump=Pending.dash=Pending.pound=false;
        for (const auto& e : Run.events) OnCue(e);
    }
    TimeInField+=dt;
    Intro=FMath::Max(0.f,Intro-dt);
    NoteTime=FMath::Max(0.f,NoteTime-dt);
    Collect=FMath::Max(0.f,Collect-dt);
    Shine=FMath::Max(0.f,Shine-dt);
    HitShake=FMath::Max(0.f,HitShake-dt);
    Track(Run.boss.active()?9:Score(Run.index));
    if(Run.index==garden::Hub && Page==EPage::Play) WarmGallery(dt);
}

void ABeetPawn::Tick(float delta)
{
    Super::Tick(delta);
    if (!Book || !WorldArt.owner) return;
    float dt=FMath::Min(.07f,delta);
    if(!IsTest && FSlateApplication::IsInitialized()) CheckGamepad(FSlateApplication::Get().IsGamepadAttached());
    SinceWrite+=dt; Age+=dt;
    if (Dirty && SinceWrite>(SaveError?10.f:.65f)) Save();
#if !UE_BUILD_SHIPPING
    if(Reel) ReelCut();
    else
#endif
    Input(dt);
    if(Page==EPage::Play) StepWorld(dt);
    if(Page==EPage::Warp && Age>=WarpDuration) Start(Run.portal);
    if(Page==EPage::Return && Age>=ReturnDuration)
    {
        WorldArt.paints[Returning]->SetScalarParameterValue(TEXT("Blend"),0);
        WorldArt.paints[Returning]->SetScalarParameterValue(TEXT("Pulse"),.12f);
        Returning=-1;
        WorldArt.warpAlpha=0;
        Open(EPage::Play);
        Camera(0,true);
    }
    if(PauseOnArrival && Page==EPage::Play)
    {
        PauseOnArrival=false;
        Open(EPage::Pause);
    }
    Atmosphere();
    if(InTitle() || Page==EPage::Play || Page==EPage::Result || Page==EPage::Warp || Page==EPage::Return)
    {
        Clock+=dt;
        // Interpolate between fixed ticks on fast displays, leaving the
        // deterministic collision model untouched for the next simulation step.
        const garden::V physical=Run.beet.p;
        const float elapsed=Run.time;
        if(Interpolate && Page==EPage::Play)
        {
            float f=FMath::Clamp(Buffer/garden::Step,0.f,1.f);
            Run.beet.p=LastFoot+(physical-LastFoot)*f;
            Run.time=FMath::Max(0.f,elapsed-(1-f)*garden::Step);
        }
        if(Page==EPage::Result)
        {
            // Land on the bell dais even if the bell was struck in midair.
            if(const auto* bell=Run.level.find(garden::Thing::Bell))
                Run.beet.p=physical+(bell->p-physical)*(Book->Gentle?1.f:FMath::SmoothStep(0.f,.36f,Age));
        }
        Camera(dt);
        if(Page==EPage::Return)
        {
            const auto* frame=Run.level.find(garden::Thing::Painting,Returning);
            garden::Player actual=Run.beet;
            double f=FMath::SmoothStep(.07,.69,double(Age));
            Run.beet.p=frame->p+frame->travel*float(66+750*f)+garden::V(0,0,float(216*(1-f)+104*FMath::Sin(UE_DOUBLE_PI*f)));
            Run.beet.floorId=f<.99?-1:actual.floorId;
            Run.beet.spin=float((1-f)*.44);
            WorldArt.warpAlpha=1.f-FMath::SmoothStep(.04f,.29f,Age);
            WorldArt.Animate(Run,dt,Clock,false,false,Eye);
            Run.beet=actual;
        }
        else WorldArt.Animate(Run,dt,Clock,InTitle(),Page==EPage::Result,Eye);
        Run.beet.p=physical;
        Run.time=elapsed;
    }
#if !UE_BUILD_SHIPPING
    if(IsTest) TestFrame();
#endif
}

void ABeetPawn::Camera(float dt,bool snap)
{
    if (InTitle())
    {
        double yaw=FMath::DegreesToRadians(-1.+1.1*FMath::Sin(Clock*.51));
        FVector point=FVector(-140,0,82)-Ray(yaw+UE_DOUBLE_HALF_PI,92);
        Eye=point-Ray(yaw,377)+Up(23+3*FMath::Sin(Clock*.78));
        View=(point-Eye).Rotation();
        Zoom=54;
        return;
    }
    if (Page==EPage::Result)
    {
        // Keep the approach direction. Framing follows the HUD's fitted
        // height so the prize text stays below the dancers on 4:3 screens.
        int32 width=0,height=0;
        if(const auto* pc=Cast<APlayerController>(Controller)) pc->GetViewportSize(width,height);
        const double fit=width>0?FMath::Max(1.,16.*height/(9.*width)):1.;
        const FVector point=Vec(Run.beet.p)+Up(36);
        const FVector offset=-FRotator(-12,TransitionView.Yaw,0).Vector()*703;
        const double range=WorldArt.CameraRange(point,offset,Run);
        const double lift=FMath::Sqrt(FMath::Max(0.,703.*703.-range*range));
        const FVector end=point+offset.GetSafeNormal()*range+Up(lift);
        const float f=Book->Gentle?1.f:FMath::SmoothStep(.01f,.42f,Age);
        Eye=FMath::Lerp(TransitionEye,end,f);
        View=FQuat::Slerp(TransitionView.Quaternion(),(point-end).Rotation().Quaternion(),f).Rotator();
        const double angle=2.*FMath::RadiansToDegrees(FMath::Atan(.618*fit));
        Zoom=FMath::Lerp(TransitionFov,float(angle),f);
        return;
    }
    if(Page==EPage::Return) { ReturnCamera(); return; }
    if(Page==EPage::Warp)
    {
        WarpCamera(dt);
        return;
    }
    FVector foot=Vec(Run.beet.p);
    if(snap) TargetZ=foot.Z;
    else TargetZ=FMath::Lerp(TargetZ,float(foot.Z),1.f-FMath::Exp(-dt*(Run.beet.grounded()?11.8f:6.8f)));
    TargetZ=FMath::Clamp(TargetZ,float(foot.Z)-123,float(foot.Z)+100);
    View=FRotator(-Elevation,Yaw,0);
    Eye=WorldArt.FollowCamera(Run,FVector(foot.X,foot.Y,TargetZ),View,Distance,Boom,snap?0:dt);
    if(Run.index==garden::Hub && TimeInField<3.2f && Intro>0 && !Book->Gentle)
    {
        float reveal=FMath::SmoothStep(.34f,3.2f,Intro);
        if(Run.beet.velocity.flat().size()>2 || !Run.beet.grounded()) Intro=FMath::Max(0.f,Intro-dt*4.6f);
        Eye=FMath::Lerp(Eye,FVector(-2940,-691,1570),reveal);
        FRotator arrival=(FVector(3880,0,1516)-Eye).Rotation();
        View=FQuat::Slerp(View.Quaternion(),arrival.Quaternion(),reveal).Rotator();
    }
    if(HitShake>0 && !Book->Gentle)
        Eye+=FVector(0,FMath::Sin(Clock*147.),FMath::Cos(Clock*132.))*HitShake*22;
    Zoom=FMath::Lerp(Zoom,Run.beet.dash>0&&!Book->Gentle?82.f:76.f,1.f-FMath::Exp(-8.6f*dt));
    if(snap) Zoom=76;
}

void ABeetPawn::CalcCamera(float dt,FMinimalViewInfo& out)
{
    out.Location=Eye+WorldArt.origin;
    out.Rotation=View;
    out.FOV=Zoom;
    out.AspectRatio=4.f/3.f;
    out.AspectRatioAxisConstraint=AspectRatio_MaintainYFOV;
    out.bConstrainAspectRatio=false;
    out.PostProcessBlendWeight=1.f;
    auto& pp=out.PostProcessSettings;
    pp.bOverride_AutoExposureMethod=true;
    pp.AutoExposureMethod=AEM_Manual;
    pp.bOverride_AutoExposureApplyPhysicalCameraExposure=true;
    pp.AutoExposureApplyPhysicalCameraExposure=false;
    pp.bOverride_AutoExposureBias=true;
    pp.AutoExposureBias=0;
    pp.bOverride_VignetteIntensity=true;
    pp.VignetteIntensity=.18f;
    pp.bOverride_ColorSaturation=true;
    pp.ColorSaturation=FVector4(1,1,1,1.01);
    Optics(out);
}
