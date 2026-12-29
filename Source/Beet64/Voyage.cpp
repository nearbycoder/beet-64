#include "BeetPawn.h"
#if !UE_BUILD_SHIPPING
#include "UnrealClient.h"
#include "Castle.h"
#include "HAL/FileManager.h"
#include "HAL/PlatformMisc.h"
#include "Misc/Paths.h"

garden::Input ABeetPawn::Pilot()
{
    using namespace garden;
    garden::Input in;
    if(Run.index==Hub && Waypoint<4)
    {
        static const V path[]={{6280,0},{6280,-3000},{5190,-3000},{4813,-3000}};
        V d=(path[Waypoint]-Run.beet.p).flat();
        if(d.size()<36 && Waypoint<3)
        {
            ++Waypoint;
            d=(path[Waypoint]-Run.beet.p).flat();
        }
        float wanted=Waypoint==0?0:Waypoint==1?-90:-180;
        Yaw+=float(FMath::FindDeltaAngleDegrees(Yaw,wanted))*FMath::Min(1.f,Step*6.6f);
        Yaw=FRotator::NormalizeAxis(Yaw);
        in.dir=d.unit()*FMath::Min(1.f,d.size()/97);
        in.jump=Waypoint==3 && Run.beet.grounded() && d.size()<270;
        in.jumpHeld=in.jump || !Run.beet.grounded();
    }
    else if(Run.index==0 && Run.progress.seedCount()<3) in.dir={1,0};
    return in;
}

void ABeetPawn::TravelTest()
{
    using namespace garden;
    ++CheckFrames;
    double now=FPlatformTime::Seconds();
    int group=Page==EPage::Warp?2:Page==EPage::Return?4:Run.index==0?3:Waypoint==0?0:1;
    if(PreviousFrame>0 && CheckFrames>22) Elapsed[group].Add(float((now-PreviousFrame)*1000.));
    PreviousFrame=now;
    if(Clock>44.f || Run.respawn>0 || (Run.index!=0 && Run.index!=Hub))
    {
        UE_LOG(LogTemp,Error,TEXT("Voyage aborted: page %d, level %d, leg %d, at %.1f %.1f %.1f"),int(Page),Run.index,Waypoint,Run.beet.p.x,Run.beet.p.y,Run.beet.p.z);
        FPlatformMisc::RequestExitWithStatus(true,2);
        return;
    }
    if(RecordVoyage && !FScreenshotRequest::IsScreenshotRequested())
    {
        bool record=Page==EPage::Return || Page==EPage::Warp ||
            (Run.index==Hub && Run.beet.p.y<-1900 && CheckFrames%14==0) ||
            (Run.index==0 && CheckFrames%14==0);
        if(record && CheckFrames%2==0)
        {
            FString path=FPaths::ConvertRelativePathToFull(FPaths::ProjectSavedDir()/TEXT("Photos"));
            IFileManager::Get().MakeDirectory(*path,true);
            FScreenshotRequest::RequestScreenshot(path/FString::Printf(TEXT("Travel%04d.png"),CheckFrames),false,false);
        }
    }
    if(Run.index==0 && Page==EPage::Play && Run.progress.seedCount()>=3 && Age>1.5)
    {
        if(!Book->BrassKey || Book->Get(0).seedCount()<3 || !KeepArt.owner)
        {
            UE_LOG(LogTemp,Error,TEXT("Voyage failed to keep castle state or progress"));
            FPlatformMisc::RequestExitWithStatus(true,3);return;
        }
        Waypoint=4;
        Open(EPage::Pause,3);
        Menu(0,false);
    }
    if(Waypoint==4 && Run.index==Hub && Page==EPage::Play && Age>.6f)
    {
        const auto* frame=Run.level.find(Thing::Painting,0);
        bool match=(Run.beet.p-frame->p-frame->travel*816).size()<2;
        for(int k=0;k<5;k++)
        {
            auto& values=Elapsed[k];
            values.Sort();
            int n=values.Num();
            if(!n) { match=false; continue; }
            UE_LOG(LogTemp,Display,TEXT("Voyage %d | frames %d | median %.2f ms | p95 %.2f ms | max %.2f ms"),
                k,n,values[n/2],values[n*95/100],values.Last());
        }
        if(match)
        {
            UE_LOG(LogTemp,Display,TEXT("Voyage PASS | fresh castle > key > door > painting > three seeds > return at painting"));
            FPlatformMisc::RequestExit(false);
        }
        else
        {
            UE_LOG(LogTemp,Error,TEXT("Voyage FAIL | bad return position or missing part of transition"));
            FPlatformMisc::RequestExitWithStatus(true,4);
        }
    }
}
#endif
