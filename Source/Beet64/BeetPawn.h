#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/HUD.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"
#include "TouchDeck.h"
#include "GameFramework/SaveGame.h"
#include "BeetScene.h"
#include "Album.h"
#include "Async/Future.h"
#include "BeetPawn.generated.h"

class UAudioComponent;
class USoundWave;
class UTexture2D;
class UTextureRenderTarget2D;
class USceneCaptureComponent2D;
class UExponentialHeightFogComponent;
class UPlanarReflectionComponent;

UCLASS()
class ABeetController final : public APlayerController
{
    GENERATED_BODY()
public:
    virtual bool InputTouch(FTouchId Id,ETouchType::Type Event,const FVector2D& Location,float Force,uint64 Timestamp) override;
    virtual void FlushPressedKeys() override;
};

UCLASS()
class ABeetMode final : public AGameModeBase
{
    GENERATED_BODY()
public:
    ABeetMode();
};

UCLASS()
class UHarvestSave final : public USaveGame
{
    GENERATED_BODY()
public:
    UPROPERTY() TArray<int32> Seeds;
    UPROPERTY() TArray<int32> Flowers;
    UPROPERTY() TArray<int32> Flags;
    UPROPERTY() bool BrassKey = false;
    UPROPERTY() int32 Completed = 0;
    UPROPERTY() int32 Paint = 0;
    UPROPERTY() int32 Current = -1;
    UPROPERTY() int32 Music = 6;
    UPROPERTY() int32 Effects = 8;
    UPROPERTY() int32 Sense = 5;
    UPROPERTY() int32 PadSense = 0;
    UPROPERTY() int32 SwipeSense = 0;
    UPROPERTY() float CameraPull = 0;
    UPROPERTY() int32 StickZone = 1;
    UPROPERTY() int32 Vibration = 1;
    UPROPERTY() int32 Quality = 2;
    UPROPERTY() bool Invert = false;
    UPROPERTY() bool Gentle = false;
    UPROPERTY() bool Crown = true;
    UPROPERTY() bool TouchOverlay = false;

    void Validate();
    float CameraDistance(int course) const;
    garden::Album Album() const;
    int TotalSeeds() const;
    int TotalBabies() const;
    int Keys() const;
    int Wards() const;
    garden::Progress Get(int id) const;
    int PaintCount() const;
};

enum class EControls : uint8 { Keyboard, Xbox, Touch };
enum class EPage : uint8 { Title, Play, Pause, Options, Tuning, Guide, Fields, Result, Confirm, Warp, Return };
struct FMenuRegion { int Index; FBox2D Bounds; int Direction=0; };

UCLASS()
class ABeetPawn final : public APawn
{
    GENERATED_BODY()
public:
    ABeetPawn();
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaTime) override;
    virtual void CalcCamera(float DeltaTime,FMinimalViewInfo& OutResult) override;
    virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
    garden::Game Run;
    orchard::Scene WorldArt;
    UPROPERTY() TObjectPtr<UHarvestSave> Book;
    EPage Page=EPage::Title, Parent=EPage::Title;
    TArray<FMenuRegion> Regions;
    int Choice=0, Focus=-1, LastRescue=-1, Destination=-1;
    EControls Scheme=EControls::Keyboard;
    bool UsingPad() const { return Scheme==EControls::Xbox; }
    bool UsingTouch() const { return Scheme==EControls::Touch; }
    bool ShowTouch() const { return UsingTouch() || (Book && Book->TouchOverlay && !UsingPad()); }
    garden::TouchDeck Deck;
    void FingerEvent(int32 Id,ETouchType::Type Event,FVector2D Location,int32 Width,int32 Height);
    void ReleaseInput();
    bool Looking=false, SaveError=false;
    FString Note;
    float Clock=0, Age=0, NoteTime=0, Intro=0, Collect=0, Shine=0;
    int RowCount() const;
    bool InTitle() const;
    garden::V Target() const;
    int BestJob() const;
    int NearestWing() const;
    bool HideHUD=false;
    FVector Eye;
    FRotator View;
    float Zoom=74;
private:
    UPROPERTY() TMap<FName,TObjectPtr<USoundWave>> Clips;
    UPROPERTY() TObjectPtr<UAudioComponent> Music;
    UPROPERTY() TObjectPtr<UAudioComponent> LastMusic;
    int MusicIndex=-1;
    UPROPERTY() TObjectPtr<UExponentialHeightFogComponent> Haze;
    UPROPERTY() TObjectPtr<UPlanarReflectionComponent> Mirror;
    int ReflectionQuality=-1, ClimateId=-1;
    void Atmosphere();
    void Optics(FMinimalViewInfo& output) const;
    // The castle and its four nearest destinations stay registered in the map.
    struct FRoom
    {
        garden::Game Game;
        orchard::Scene Scene;
        TFuture<orchard::Draft> Worker;
        orchard::Draft Draft;
        int Requested=-1;
        void Cancel();
    };
    FRoom Rooms[4];
    orchard::Scene KeepArt,ReadyCastle;
    UPROPERTY() TObjectPtr<USceneCaptureComponent2D> PortalCamera;
    UPROPERTY() TObjectPtr<UTextureRenderTarget2D> Preview;
    int PreviewId=-1;
    bool PreviewOpen=false;
    float CaptureTime=0, WarmTime=0, PreviewBlend=0;
    FVector TransitionEye=FVector::ZeroVector;
    FRotator TransitionView=FRotator::ZeroRotator;
    float TransitionFov=76;
    static constexpr float WarpDuration=.84f;
    void ReleaseScenes();
    void EnterCastle();
    void EnterStage(int id,garden::Progress data,bool replay);
    void WarmGallery(float dt);
    bool Prepare(int id,bool immediate=false);
    void Capture(int id,float dt,bool moving);
    void WarpCamera(float dt);
    void ReturnToGallery();
    void ReturnCamera();
    void MakePreview();
    double PortalLens() const;
    int Returning=-1;
    static constexpr float ReturnDuration=1.19f;
    bool Dirty=false, UsedStick=false, IsTest=false, CrownWorn=false, ReplayRun=false;
    bool ResetBackup=false;
    TArray<uint8> LastHarvest;
    float SinceWrite=0, Buffer=0, TimeInField=0, HitShake=0;
    float Yaw=0, Elevation=22, Distance=622, Boom=622;
    float TargetZ=0, SuppressMouse=0, RepeatTime=0;
    int MenuFinger=-1, TouchChoice=-1, TouchDirection=0, HeldMenuX=0, HeldMenuY=0;
    FMenuRegion TouchRegion={-1,FBox2D(ForceInit)};
    FVector2D DownPoint=FVector2D::ZeroVector;
    garden::V PrevLeft, PrevRight;
    FVector2D Cursor=FVector2D(-1,-1);
    garden::Input Pending;
    garden::V LastFoot;
    bool Interpolate=false;
    bool HadGamepad=false, PauseOnArrival=false;
    void Activated(bool Active);
    void CheckGamepad(bool Connected);
    void Rumble(garden::Cue Cue,int Value);
    void Open(EPage To,int Row=0);
    void Start(int Id, bool Replay=false);
    void Garden(int Exit=-1);
    void Title();
    void Visit(int wing);
    void Warp(int id);
    void Save();
    void Remember();
    void PlaySound(FName Name, float Volume=1, float Pitch=1);
    void Track(int Index);
    void UpdateMusic();
    void OnCue(const garden::Event& Event);
    void Toast(const FString& Message, float Seconds=2.1f);
    void Input(float Dt);
    void Menu(int Direction,bool Back);
    void Camera(float Dt,bool Snap=false);
    void StepWorld(float Dt);
#if !UE_BUILD_SHIPPING
    FString Shot;
    int ShotStep=0, ShotFrame=0;
    TArray<FString> Shots;
    FString Plate;
    void PlaceShot();
    bool Voyage=false, RecordVoyage=false;
    int Waypoint=0, CheckFrames=0;
    double PreviousFrame=0;
    TArray<float> Elapsed[5];
    garden::Input Pilot();
    void TravelTest();
    void ControlTest();
    void PacingTest();
    float TestHeight=0, TestDistance=0;
    double LastEyeX=0, MaxPanError=0;
    void PassageTest();
    bool Reel=false;
    int ReelFrames=0,ReelStep=0,ReelTick=0,CapturedFrames=0;
    TArray<garden::Input> Tape;
    TUniquePtr<FArchive> Frames;
    void BeginReel();
    void ReelCut();
    void ReelSample();
    void ReelFrame();
    void CueTape(int Course);
    void CaptureReel(int32 Width,int32 Height,const TArray<FColor>& Colors);
    uint32 TestedCues=0;
    void TestStart();
    void TestFrame();
#endif
};

UCLASS()
class ABeetHUD final : public AHUD
{
    GENERATED_BODY()
public:
    virtual void DrawHUD() override;
private:
    UPROPERTY() TMap<FName,TObjectPtr<UTexture2D>> Images;
    TArray<float> Advances;
    friend struct FBeetCanvas;
};
