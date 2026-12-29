#include "BeetPawn.h"
#if !UE_BUILD_SHIPPING
#include "Castle.h"
#include "Engine/Engine.h"
#include "Engine/Texture.h"
#include "Components/SceneCaptureComponent2D.h"
#include "HAL/FileManager.h"
#include "HAL/PlatformMisc.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Misc/Paths.h"
#include "UnrealClient.h"

// Exercise every frame in one map lifetime. Stage the approach in front of the
// real painting, then jump, preload, capture, swap scenes and return as in play.
// Only the rescue milestones are fixtures. Pilgrimage tests each actual mission.
void ABeetPawn::PassageTest()
{
    using namespace garden;
    const int id=ShotStep;
    auto requirePassage=[&](bool ok,const TCHAR* message)
    {
        if(ok) return;
        UE_LOG(LogTemp,Error,TEXT("Crossings FAIL | %d %s | phase %d level %d page %d frame %d"),
            id,message,Waypoint,Run.index,int(Page),ShotFrame);
        FPlatformMisc::RequestExitWithStatus(true,8);
    };
    auto shot=[&](const TCHAR* tag)
    {
        FString path=FPaths::ConvertRelativePathToFull(FPaths::ProjectSavedDir()/TEXT("Photos"));
        IFileManager::Get().MakeDirectory(*path,true);
        FScreenshotRequest::RequestScreenshot(path/FString::Printf(TEXT("%s%d.png"),tag,id),false,false);
    };
    if(++ShotFrame>366 || Run.respawn>0)
    {
        requirePassage(false,TEXT("timeout or fall"));
        return;
    }
    if(Waypoint==0)
    {
        requirePassage(Run.index==Hub && Run.frameOpen(id) && WorldArt.paints[id],TEXT("frame closed or missing"));
        auto* oil=WorldArt.paints[id]->K2_GetTextureParameterValue(TEXT("Artwork"));
        requirePassage(oil && oil->GetName()==FString::Printf(TEXT("Canvas%d"),id),TEXT("incorrect painting"));
        const auto* frame=Run.level.find(Thing::Painting,id);
        Run.doors[id/4]=1;
        Run.resetPlayer(false);
        // Repeat at the default framing and both extremes in every wing.
        Book->CameraPull=id%4==1?-1.f:id%4==2?1.f:0.f;
        Distance=Book->CameraDistance(Hub);
        Run.beet.p=frame->p+frame->travel*1030;
        Run.beet.p.z=Run.level.floor(Run.beet.p+V(0,0,21),0,&Run.beet.floorId);
        Run.beet.facing=frame->travel*-1;
        Intro=NoteTime=0;
        Yaw=orchard::Vec(Run.beet.facing).Rotation().Yaw; Elevation=12;
        Camera(0,true);
        HideHUD=true;
        Waypoint=1;
    }
    else if(Waypoint==1 && Page==EPage::Warp)
    {
        requirePassage(PreviewId==id && Run.portal==id && Rooms[id%4].Scene.body,TEXT("missing live scene"));
        if(Age>=WarpDuration-.026f) { shot(TEXT("Cross")); Waypoint=2; }
    }
    else if(Waypoint==2 && Page==EPage::Play)
    {
        requirePassage(WorldArt.id==id && Run.index==id && Book->Current==id && KeepArt.owner,TEXT("incorrect destination"));
        requirePassage((PortalCamera->GetComponentLocation()-WorldArt.origin-Eye).Size()<.1 &&
            PortalCamera->GetComponentRotation().Equals(View,.01),TEXT("painting does not match arrival camera"));
        requirePassage(Run.boss.alive()==(id%2==1),TEXT("guardian state"));
        if(Age>.082f)
        {
            shot(TEXT("Arrive"));
            Waypoint=3;
        }
    }
    else if(Waypoint==3 && Age>.19f && !FScreenshotRequest::IsScreenshotRequested())
    {
        Run.progress.blooms=15;
        Run.progress.seeds=7;
        Run.progress.flag=1;
        if(Run.boss.alive()) Run.boss.health=0;
        Remember();
        if(id==2 || id==19)
        {
            Start(id,true);
            requirePassage(!Run.progress.blooms && !Run.progress.flag && Run.progress.seeds==0 && Book->Flags[id]==1,
                TEXT("replay did not isolate progress"));
            Run.progress.flag=2;
            Remember();
            requirePassage(Book->Get(id).flag==1 && Book->Get(id).blooms==15,TEXT("lost lifetime progress"));
        }
        Open(EPage::Pause,3);
        Menu(0,false);
        requirePassage(Page==EPage::Return && Returning==id,TEXT("return transition"));
        Waypoint=4;
    }
    else if(Waypoint==4 && Page==EPage::Play && Age>.12f)
    {
        requirePassage(Run.index==Hub && WorldArt.id==Hub && Returning==-1,TEXT("incorrect return scene"));
        auto* frame=Run.level.find(Thing::Painting,id);
        requirePassage(frame && (Run.beet.p-frame->p-frame->travel*816).size()<1,TEXT("return location"));
        requirePassage(FMath::IsNearlyEqual(Distance,Book->CameraDistance(Hub),.01f),TEXT("lost camera distance on return"));
        requirePassage(Book->TotalBabies()==(id+1)*4 && Book->TotalSeeds()==(id+1)*3,TEXT("album totals"));
        const auto& nextVisit=Rooms[id%4].Game;
        requirePassage(nextVisit.index==id && nextVisit.progress.flag==1 && !nextVisit.boss.alive(),TEXT("stale cached course"));
        UE_LOG(LogTemp,Display,TEXT("Crossing %02d PASS | %hs | %d frames"),id+1,courseName(id),ShotFrame);
        if(++ShotStep==CourseCount)
        {
            TArray<uint8> bytes;
            requirePassage(UGameplayStatics::SaveGameToMemory(Book,bytes),TEXT("serialize album"));
            auto* copy=Cast<UHarvestSave>(UGameplayStatics::LoadGameFromMemory(bytes));
            requirePassage(copy!=nullptr,TEXT("read album"));
            copy->Validate();
            requirePassage(copy->Keys()==63 && copy->Wards()==63 && copy->TotalBabies()==96 &&
                copy->Current==23 && copy->Flags[2]==1 && copy->Flags[19]==1,TEXT("save round trip"));
            UE_LOG(LogTemp,Display,TEXT("Crossings PASS | all 24 paintings, returns, room cache, replays, album serialization"));
            FPlatformMisc::RequestExit(false);
            return;
        }
        if(id%4==3) GEngine->ForceGarbageCollection(true);
        Waypoint=ShotFrame=0;
    }
}
#endif
