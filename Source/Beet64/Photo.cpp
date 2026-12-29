#include "BeetPawn.h"
#if !UE_BUILD_SHIPPING
#include "Misc/Paths.h"
#include "Misc/App.h"
#include "UnrealClient.h"
#include "HAL/FileManager.h"
#include "HAL/PlatformMisc.h"
#include "ProceduralMeshComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Castle.h"

// Non-shipping render checks and the in-world landscape paintings run in the
// real viewport, away from the user's Harvest save. '+' batches several views.
void ABeetPawn::TestStart()
{
    if(Shot==TEXT("Reel") || Shot==TEXT("Proof")) { BeginReel(); return; }
    if(Shot==TEXT("Pacing"))
    {
        Garden();
        FApp::SetFixedDeltaTime(1./30.);
        FApp::SetUseFixedTimeStep(true);
        return;
    }
    if(Shot==TEXT("Inputs") || Shot==TEXT("Crossings"))
    {
        if(Shot==TEXT("Crossings")) { Book->BrassKey=true; Garden(); }
        FApp::SetFixedDeltaTime(1./60.);
        FApp::SetUseFixedTimeStep(true);
        return;
    }
    if(Shot==TEXT("Voyage") || Shot==TEXT("Benchmark"))
    {
        Voyage=true;
        RecordVoyage=Shot==TEXT("Voyage");
        Menu(0,false);
        return;
    }
    if(Shot==TEXT("Portraits") || Shot==TEXT("Guardians"))
    {
        for(int i=0;i<garden::CourseCount/2;i++)
            Shots.Add(FString::Printf(TEXT("%s%d"),Shot==TEXT("Portraits")?TEXT("Portrait"):TEXT("Boss"),i));
    }
    else if(Shot==TEXT("Finishes"))
    {
        for(int i=0;i<garden::CourseCount;i++) Shots.Add(FString::Printf(TEXT("Finish%d"),i));
    }
    else if(Shot==TEXT("Artwork") || Shot==TEXT("Studies") || Shot==TEXT("Stages"))
    {
        for(int i=0;i<garden::CourseCount;i++)
            Shots.Add(FString::Printf(TEXT("%s%d"),Shot==TEXT("Artwork")?TEXT("Canvas"):Shot==TEXT("Studies")?TEXT("Study"):TEXT("Level"),i));
    }
    else if(Shot==TEXT("Galleries") || Shot==TEXT("Pictures"))
    {
        bool gallery=Shot==TEXT("Galleries");
        for(int i=0;i<(gallery?garden::WingCount:garden::CourseCount);i++)
            Shots.Add(FString::Printf(TEXT("%s%d"),gallery?TEXT("Gallery"):TEXT("Picture"),i));
    }
    else if(Shot==TEXT("Tour"))
        FString(TEXT("Castle+Garden+Hall+Door+Room+Seal+Frame+Warp20+Warp75+Farm+Boss0+Boss11")).ParseIntoArray(Shots,TEXT("+"));
    else Shot.ParseIntoArray(Shots,TEXT("+"));
    if(Shots.Num()) PlaceShot();
}

void ABeetPawn::PlaceShot()
{
    using namespace garden;
    // Each view is independent, including after a completed album or a replay.
    Book=NewObject<UHarvestSave>(this);
    Book->Validate();
    Plate=Shots[ShotStep];
    Scheme=EControls::Keyboard;
    if(Plate.StartsWith(TEXT("Pad"))) { Scheme=EControls::Xbox; Plate.RightChopInline(3); }
    if(Plate.StartsWith(TEXT("Touch"))) { Scheme=EControls::Touch; Plate.RightChopInline(5); }
    ShotFrame=0;
    HideHUD=Plate.StartsWith(TEXT("Canvas")) || Plate.StartsWith(TEXT("Study")) || Plate.StartsWith(TEXT("Clean"));
    if(Plate.StartsWith(TEXT("Clean"))) Plate.RightChopInline(5);
    auto place=[&](V p,float yaw,float elevation)
    {
        Run.beet.p=p;
        Run.beet.p.z=Run.level.floor(p+V(0,0,6),Run.time,&Run.beet.floorId);
        Run.beet.facing=V(FMath::Cos(FMath::DegreesToRadians(yaw)),FMath::Sin(FMath::DegreesToRadians(yaw)));
        Yaw=yaw; Elevation=elevation;
        Intro=NoteTime=0;
        Camera(0,true);
    };
    if(Plate==TEXT("Title") || Plate==TEXT("Guide") || Plate==TEXT("Tuning") || Plate==TEXT("Options") || Plate==TEXT("Confirm"))
    {
        if(Page!=EPage::Title) Title();
        if(Plate==TEXT("Guide")) Open(EPage::Guide);
        if(Plate==TEXT("Options") || Plate==TEXT("Confirm") || Plate==TEXT("Tuning")) Open(EPage::Options,2);
        if(Plate==TEXT("Tuning")) Open(EPage::Tuning,4);
        if(Plate==TEXT("Confirm")) Open(EPage::Confirm);
    }
    else if(Plate.StartsWith(TEXT("Canvas")) || Plate.StartsWith(TEXT("Study")))
    {
        Start(FCString::Atoi(*Plate.Mid(Plate.StartsWith(TEXT("Study"))?5:6)));
        WorldArt.warpAlpha=1;
        // Only the inhabitants and the landscape sit for the portrait.
        for(auto& item:Run.level.items)
        {
            switch(item.type)
            {
            case Thing::Seed: case Thing::Sign: case Thing::Flag: case Thing::Heart:
            case Thing::Target: case Thing::StartGate: case Thing::Bloom: case Thing::Parcel:
                item.gone=true;
                break;
            default: break;
            }
        }
    }
    else if(Plate.StartsWith(TEXT("Level"))) Start(FCString::Atoi(*Plate.Mid(5)));
    else if(Plate.StartsWith(TEXT("Portrait")))
    {
        HideHUD=true;
        int boss=FMath::Clamp(FCString::Atoi(*Plate.Mid(8)),0,11);
        Start(2*boss+1);
        WorldArt.warpAlpha=1;
        for(auto& item:Run.level.items) item.gone=true;
    }
    else if(Plate.StartsWith(TEXT("Boss")))
    {
        int n=FCString::Atoi(*Plate.Mid(4));
        Start(2*n+1);
        place(Run.boss.home-V(583,0,0),0,13);
        Run.boss.enter(Phase::Aim,3.3f);
    }
    else if(Plate.StartsWith(TEXT("Gallery")) || Plate.StartsWith(TEXT("Picture")))
    {
        bool gallery=Plate.StartsWith(TEXT("Gallery"));
        int id=FMath::Clamp(FCString::Atoi(*Plate.Mid(7)),0,gallery?WingCount-1:CourseCount-1);
        int wing=gallery?id:id/4;
        Book->BrassKey=true;
        for(int i=0;i<wing*4+(gallery?0:4);++i) { Book->Flowers[i]=15; Book->Completed|=1<<i; }
        Garden();
        Run.doors[wing]=1;
        if(gallery) place({WingX(wing),Side(wing)*2260,HallHeight},Side(wing)*90,9);
        else if(const auto* frame=Run.level.find(Thing::Painting,id))
        {
            HideHUD=true;
            WorldArt.warpAlpha=1;
            place(frame->p+frame->travel*504,orchard::Vec(frame->travel*-1).Rotation().Yaw,2);
        }
    }
    else if(Plate==TEXT("Castle") || Plate==TEXT("Garden") || Plate==TEXT("Hall") ||
            Plate==TEXT("Door") || Plate==TEXT("Room") || Plate==TEXT("Frame") ||
            Plate==TEXT("Seal") || Plate==TEXT("Family") || Plate==TEXT("Journal") || Plate.StartsWith(TEXT("Warp")))
    {
        Book->BrassKey=Plate!=TEXT("Garden") && Plate!=TEXT("Castle");
        if(Plate==TEXT("Family")) for(auto& n:Book->Flowers) n=15;
        Garden();
        Intro=Plate==TEXT("Castle")?3.3f:0;
        if(Plate==TEXT("Hall")) place({5215,0,107},0,8);
        if(Plate==TEXT("Door")) place({6280,-582,107},-90,5);
        if(Plate==TEXT("Journal")) Open(EPage::Fields);
        if(Plate==TEXT("Family")) {Run.doors[0]=1;place({6280,-3151,107},-90,11);}
        if(Plate==TEXT("Room") || Plate==TEXT("Seal") || Plate==TEXT("Frame") || Plate.StartsWith(TEXT("Warp")))
        {
            Run.doors[0]=1;
            if(Plate==TEXT("Room")) place({6280,-2140,107},-90,10);
            else if(Plate==TEXT("Seal")) place({6971,-3010,107},0,10);
            else if(Plate==TEXT("Frame")) place({5392,-3000,107},180,9);
            else
            {
                place({4894,-3000,107},180,14);
                Run.beet.p.z+=126;
                Run.beet.floorId=-1;
                Run.portal=0;
                Warp(0);
            }
        }
    }
    else
    {
        if(Plate==TEXT("Baby")) Book->Flowers[0]=0;
        bool finish=Plate.StartsWith(TEXT("Finish"));
        Start(finish?FCString::Atoi(*Plate.Mid(6)):Plate==TEXT("Honey")?1:Plate==TEXT("Marsh")?2:Plate==TEXT("Win")?23:0);
        if(Plate==TEXT("Pause")) Open(EPage::Pause);
        if(Plate==TEXT("Jobs")) Open(EPage::Fields);
        if(finish || Plate==TEXT("Result") || Plate==TEXT("Win"))
        {
            Run.progress.blooms=Plate==TEXT("Result")?5:15; Run.progress.cleared=true;
            Run.boss.health=0;
            for(auto& item:Run.level.items) if(item.type==Thing::Bloom) item.gone=true;
            place(Run.level.find(Thing::Bell)->p,finish?(Run.index*137)%360:0,18);
            Remember(); Open(EPage::Result); Age=.6f;
        }
        if(Plate==TEXT("Baby")) place(Run.level.jobs[0].p,0,14);
        if(Plate==TEXT("Bough")) { Garden(); place({735,-641,5},177,10); }
        if(Plate==TEXT("Kick")) { Garden(); place({164,-2215,14},90,12); }
        if(Plate==TEXT("Mural")) { Garden(); place({1090,-2215,14},180,7); }
        if(Plate==TEXT("Crown")) { Garden(); place({224,-2612,690},20,25); }
        if(Plate==TEXT("JumpYard")) { Garden(); place({65,-1065,0},-90,7); }
    }
}

void ABeetPawn::TestFrame()
{
    if(Reel) { ReelFrame(); return; }
    if(Shot==TEXT("Inputs")) { ControlTest(); return; }
    if(Shot==TEXT("Pacing")) { PacingTest(); return; }
    if(Shot==TEXT("Crossings")) { PassageTest(); return; }
    if(Voyage) { TravelTest(); return; }
    if(!Shots.Num()) return;
    ++ShotFrame;
    if(Plate.StartsWith(TEXT("Canvas")) || Plate.StartsWith(TEXT("Study")))
    {
        // Bespoke viewpoints in world centimetres, in the order of the castle.
        struct Portrait { double x,y,z,pitch,yaw; float fov; };
        static constexpr Portrait views[]={
            {217,-83,222, 1, 2,62},     {101,-153,168, 5, 13,69},
            {216,-186,156, 5, 11,68},   {240,-36,253, 3,-12,62},
            {134,-189,182, 2, -5,69},   {15,748,493,-5,-18,63},
            {40,-655,595,-6,18,65},    {115,-155,222, 4,  9,66},
            {173,-69,200, 8, 22,71},    {-84,900,694,-9,-23,64},
            {194,-125,202, 6, 16,73},   {178,-66,216, 5,-11,61},
            {119,-31,207, 3, 13,67},    {-114,988,758,-10,-25,65},
            {231, 61,237, 5,-10,69},    {137,-140,242,4, 15,68},
            {-80,-871,683,-8,22,64},    {174,-97,240, 6,-11,70},
            {226,-141,227, 4, -9,63},   {141, 26,218, 5,  2,72},
            {-92,-942,705,-9,23,64},   {155, 26,222, 2, 10,64},
            {-96,-934,700,-8,24,64},   {196, 41,198, 6,  0,70}
        };
        static_assert(UE_ARRAY_COUNT(views)==garden::CourseCount);
        Portrait lens=views[Run.index];
        if(Plate.StartsWith(TEXT("Study")))
        {
            // An alternate elevated angle for composition and route inspection.
            int side=Run.index%2?1:-1;
            lens={-184.,side*1050.,777.,-11.,-side*26.,65};
        }
        Eye=FVector(lens.x,lens.y,lens.z);
        View=FRotator(lens.pitch,lens.yaw,0);
        Zoom=lens.fov;
        WorldArt.sky->SetRelativeLocation(Eye);
    }
    if(Plate.StartsWith(TEXT("Picture")))
    {
        const int frameId=FCString::Atoi(*Plate.Mid(7));
        if(auto* frame=Run.level.find(garden::Thing::Painting,frameId))
        {
            Eye=orchard::Vec(frame->p+frame->travel*713)+orchard::Up(294);
            View=orchard::Vec(frame->travel*-1).Rotation();
            Zoom=52;
            WorldArt.paints[frameId]->SetScalarParameterValue(TEXT("Blend"),0);
        }
    }
    if(Plate.StartsWith(TEXT("Portrait")))
    {
        int boss=Run.boss.id;
        FVector target=orchard::Vec(Run.boss.home)+orchard::Up(boss%2?129:107);
        Eye=target+FVector(boss%2?-535:-453,(boss%3-1)*121,-33);
        View=(target-Eye).Rotation();
        View.Yaw+=boss%2?-9:9;
        Zoom=51;
        WorldArt.sky->SetRelativeLocation(Eye);
    }
    if(Plate.StartsWith(TEXT("Warp")))
    {
        float f=FCString::Atof(*Plate.Mid(4))*.01f;
        Age=WarpDuration*f;
        WorldArt.travelTime=Age;
    }
    if(Plate==TEXT("Castle")) Intro=3.3f;
    if(Plate==TEXT("Garden")) Intro=0;
    int delay=ShotStep?24:61;
    if(ShotFrame==delay)
    {
        FString path=FPaths::ConvertRelativePathToFull(FPaths::ProjectSavedDir()/TEXT("Photos"));
        IFileManager::Get().MakeDirectory(*path,true);
        FString label=FPaths::MakeValidFileName(Shots[ShotStep]);
        FScreenshotRequest::RequestScreenshot(path/(label+TEXT(".png")),false,false);
    }
    if(ShotFrame>delay+3 && !FScreenshotRequest::IsScreenshotRequested())
    {
        if(++ShotStep<Shots.Num()) PlaceShot();
        else FPlatformMisc::RequestExit(false);
    }
}
#endif
