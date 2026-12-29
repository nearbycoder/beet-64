#include "BeetPawn.h"
#if !UE_BUILD_SHIPPING
#include "Engine/GameViewportClient.h"
#include "HAL/FileManager.h"
#include "HAL/PlatformMisc.h"
#include "Misc/App.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "UnrealClient.h"

// Optional, editor-only 60 Hz game capture. The same stick and button inputs
// as the route regression drive the game. Camera turns and edit points are
// independent of physics. Frame and sound cue numbers use the same timebase.
namespace
{
struct Cut { int course, start, end; float yaw, tilt, distance; EControls controls=EControls::Xbox; };
constexpr Cut ShotsToFilm[]={
    { 0,  0, 1020, 0,21,622},     // First rescue, continuous with portal entry
    { 2,230,  730, 0,19,650,EControls::Touch},    // Lily pads
    { 4, 72,  566,-5,20,675,EControls::Touch},    // Reef
    { 9, 44,  490, 0,19,640,EControls::Keyboard}, // Gears
    {16, 90,  666, 2,21,660,EControls::Keyboard}, // Spring
    {19,1632,2244, 0,16,689},     // Wall kicks
    {22,244,  766,12,19,664},     // Night sky
    {15,7632,8490,79,23,848}      // Guardian and bell
};
FString FilmDir() { return FPaths::ProjectSavedDir()/TEXT("Footage"); }
}

void ABeetPawn::CueTape(int course)
{
    TArray<uint8> bytes;
    const FString path=FilmDir()/FString::Printf(TEXT("Run%d.bin"),course);
    if(!FFileHelper::LoadFileToArray(bytes,*path) || bytes.IsEmpty() || bytes.Num()%12!=0)
    {
        UE_LOG(LogTemp,Error,TEXT("Cannot open %s, generate the route inputs first"),*path);
        FPlatformMisc::RequestExitWithStatus(true,12);
        return;
    }
    ReelTick=0;
    Tape.Reset(bytes.Num()/12);
    for(int k=0;k<bytes.Num();k+=12)
    {
        float sample[3];
        FMemory::Memcpy(sample,bytes.GetData()+k,12);
        const int mask=int(sample[2]);
        Tape.Add(garden::Input{{sample[0],sample[1]},bool(mask&1),bool(mask&2),bool(mask&4),bool(mask&8)});
    }
}

void ABeetPawn::BeginReel()
{
    Reel=true;
    FApp::SetFixedDeltaTime(1./60);
    FApp::SetUseFixedTimeStep(true);
    Scheme=EControls::Xbox;
    ShotFrame=-18;
    ReelStep=-1;
    CueTape(0);
    const FString path=FilmDir()/(Shot+TEXT(".bgra"));
    Frames.Reset(IFileManager::Get().CreateFileWriter(*path));
    if(!Frames)
    {
        UE_LOG(LogTemp,Error,TEXT("Cannot write %s"),*path);
        FPlatformMisc::RequestExitWithStatus(true,11);
        return;
    }
    UGameViewportClient::OnScreenshotCaptured().AddUObject(this,&ABeetPawn::CaptureReel);
}

void ABeetPawn::CaptureReel(int32 width,int32 height,const TArray<FColor>& pixels)
{
    if(!Frames || pixels.Num()!=width*height) return;
    Frames->Serialize(const_cast<FColor*>(pixels.GetData()),int64(pixels.Num())*sizeof(FColor));
    ++CapturedFrames;
    if(Frames->IsError())
    {
        UE_LOG(LogTemp,Error,TEXT("Cannot write frame %d"),CapturedFrames);
        FPlatformMisc::RequestExitWithStatus(true,13);
    }
}

void ABeetPawn::ReelCut()
{
    if(ReelStep<0)
    {
        if(ReelFrames<126) return;
        ReelStep=0;
        Menu(0,false);
        UE_LOG(LogTemp,Display,TEXT("Reel cut %d Castle"),ReelFrames);
        return;
    }
    if(ReelStep>=int(UE_ARRAY_COUNT(ShotsToFilm))) return;
    if(ReelTick>=ShotsToFilm[ReelStep].end || (Page==EPage::Result && Age>1.58f))
    {
        if(++ReelStep==int(UE_ARRAY_COUNT(ShotsToFilm)))
        {
            Frames.Reset();
            UGameViewportClient::OnScreenshotCaptured().RemoveAll(this);
            UE_LOG(LogTemp,Display,TEXT("Reel finish | %d game frames | %d written"),ReelFrames,CapturedFrames);
            FPlatformMisc::RequestExit(false);
            return;
        }
        const auto& cut=ShotsToFilm[ReelStep];
        CueTape(cut.course);
        Scheme=cut.controls;
        Start(cut.course,false);
        while(ReelTick<cut.start && Tape.IsValidIndex(ReelTick)) Run.tick(Tape[ReelTick++]);
        Yaw=cut.yaw; Elevation=cut.tilt; Distance=cut.distance;
        TimeInField=Age=Run.time;
        Intro=3.6f-Run.time;
        Remember();
        Camera(0,true);
        WorldArt.Animate(Run,0,Clock,false,false,Eye);
        UE_LOG(LogTemp,Display,TEXT("Reel cut %d %hs"),ReelFrames,Run.level.name);
    }
}

void ABeetPawn::ReelSample()
{
    if(Run.index==garden::Hub)
    {
        Pending=TimeInField<1.5f?garden::Input{}:Pilot();
        return;
    }
    if(!Tape.IsValidIndex(ReelTick))
    {
        UE_LOG(LogTemp,Error,TEXT("Reel replay diverged at course %d tick %d"),Run.index,ReelTick);
        FPlatformMisc::RequestExitWithStatus(true,14);
        return;
    }
    Pending=Tape[ReelTick++];
    if(UsingTouch())
    {
        // Replay the recorded stick as contacts on the working touch deck.
        // Invert the camera transform and dead zone, then let the same
        // sampled contacts drive both Beet and the visible control states.
        using namespace garden;
        const float a=FMath::DegreesToRadians(Yaw);
        const V forward(FMath::Cos(a),FMath::Sin(a)),side(-forward.y,forward.x);
        const V stickPoint(Pending.dir.dot(side),-Pending.dir.dot(forward));
        if(!Deck.down(Finger::Walk)) Deck.begin(0,Deck.home());
        Deck.move(0,Deck.home()+stickPoint.unit()*(103.f*(.08f+.92f*stickPoint.size())));
        auto press=[&](int finger,Finger action,bool down)
        {
            if(!down) { Deck.end(finger); return; }
            if(!Deck.down(action))
                for(auto button:TouchDeck::buttons) if(button.key==action) Deck.begin(finger,Deck.at(button));
        };
        press(1,Finger::Jump,Pending.jumpHeld);
        press(2,Finger::Dash,Pending.dash);
        press(3,Finger::Slam,Pending.pound);
        const auto sample=Deck.sample();
        const garden::Input translated{forward*sample.walk.y+side*sample.walk.x,sample.jump,sample.held,sample.dash,sample.slam};
        if((translated.dir-Pending.dir).size()>.0001f || translated.jump!=Pending.jump ||
           translated.jumpHeld!=Pending.jumpHeld || translated.dash!=Pending.dash || translated.pound!=Pending.pound)
        {
            UE_LOG(LogTemp,Error,TEXT("Touch input mismatch in reel %d at tick %d"),Run.index,ReelTick);
            FPlatformMisc::RequestExitWithStatus(true,16);
            return;
        }
        Pending=translated;
    }
    const float t=Run.time;
    auto ease=[&](float lo,float hi){return FMath::SmoothStep(lo,hi,t);};
    if(Run.index==0)
    {
        if(ReelTick==1) UE_LOG(LogTemp,Display,TEXT("Reel cut %d Farm"),ReelFrames);
        Yaw=-72*ease(1.6f,3.12f)+23*ease(4.1f,5.16f)+46*ease(5.21f,7.3f);
        Elevation=21-7*ease(1.68f,3.1f)+10*ease(5.4f,6.9f);
    }
    if(Run.index==16) Elevation=18-6*ease(1.49f,2.8f)+11*ease(3.3f,4.9f);
    if(Run.index==19) Elevation=13-7*ease(14.9f,16.6f)+17*ease(17.1f,18.32f);
    if(Run.index==15) Yaw=79-68*ease(67.98f,69.2f);
}

void ABeetPawn::ReelFrame()
{
    if(!Frames || ++ShotFrame<0) return;
    if(Run.respawn>0 || ReelFrames>4500)
    {
        UE_LOG(LogTemp,Error,TEXT("Reel stopped in course %d tick %d"),Run.index,ReelTick);
        FPlatformMisc::RequestExitWithStatus(true,15);
        return;
    }
    if(Shot==TEXT("Reel") || ReelFrames%10==0)
        FScreenshotRequest::RequestScreenshot(TEXT("BeetReel"),false,false);
    ++ReelFrames;
}
#endif
