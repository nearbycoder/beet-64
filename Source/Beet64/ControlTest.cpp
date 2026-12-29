#include "BeetPawn.h"
#if !UE_BUILD_SHIPPING
#include "Castle.h"
#include "Engine/GameViewportClient.h"
#include "Engine/World.h"
#include "HAL/PlatformMisc.h"
#include "InputKeyEventArgs.h"
#include "Kismet/GameplayStatics.h"
#include "Slate/SceneViewport.h"

// Send events to the same controller UE uses for a physical device. This
// exercises key edge processing, menu hit tests and the complete pawn tick.
// No simulation commands are injected and the player's save is untouched.
void ABeetPawn::ControlTest()
{
    using K=EKeys;
    using namespace garden;
    auto* pc=Cast<ABeetController>(Controller);
    if(!pc || !GetWorld()->GetGameViewport()) return;
    const int frame=CheckFrames++;
    const int device=frame/184,k=frame%184;
    if(device>4) return;
    const TCHAR* name=device==0?TEXT("KeyboardMouse"):device==1?TEXT("Xbox"):device==2?TEXT("Touch"):device==3?TEXT("Handoff"):TEXT("Tuning");
    auto requireCase=[&](bool valid,const TCHAR* task)
    {
        if(valid) return;
        UE_LOG(LogTemp,Error,TEXT("Controls FAIL %s frame %d | %s | page %d choice %d mode %d | %.1f %.1f %.1f | yaw %.1f | cues %x"),
            name,k,task,int(Page),Choice,int(Scheme),Run.beet.p.x,Run.beet.p.y,Run.beet.p.z,Yaw,TestedCues);
        FPlatformMisc::RequestExitWithStatus(true,7);
    };
    const auto source=FInputDeviceId::CreateFromInternalId(0);
    FViewport* viewport=GetWorld()->GetGameViewport()->Viewport;
    FSceneViewport* scene=GetWorld()->GetGameViewport()->GetGameViewport();
    const FGeometry geometry=FGeometry::MakeRoot(FVector2D(viewport->GetSizeXY()),FSlateLayoutTransform());
    auto key=[&](FKey button,bool held)
    {
        if(button.IsGamepadKey())
        {
            const FKeyEvent event(button,FModifierKeysState(),source,false,0,0);
            if(held) scene->OnKeyDown(geometry,event);
            else scene->OnKeyUp(geometry,event);
            return;
        }
        const FInputKeyEventArgs args(viewport,source,button,held?IE_Pressed:IE_Released,held?1.f:0.f,false,FPlatformTime::Cycles64());
        pc->InputKey(args);
    };
    auto axis=[&](FKey button,float value)
    {
        if(button.IsGamepadKey())
        {
            const FAnalogInputEvent event(button,FModifierKeysState(),source,false,0,0,value);
            scene->OnAnalogValueChanged(geometry,event);
            return;
        }
        const FInputKeyEventArgs args(viewport,source,button,value,1.f/60,1,FPlatformTime::Cycles64());
        pc->InputKey(args);
    };
    int32 w=0,h=0;
    pc->GetViewportSize(w,h);
    auto finger=[&](int n,ETouchType::Type event,V at)
    {
        const double scale=FMath::Min(w/1600.,h/900.);
        FVector2D p((at.x-800)*scale+w*.5,(at.y-450)*scale+h*.5);
        GetWorld()->GetGameViewport()->InputTouch(viewport,FTouchId(source,static_cast<ETouchIndex::Type>(n)),event,p,
            event==ETouchType::Ended?0.f:1.f,FPlatformTime::Cycles64());
    };
    auto button=[&](int start,int end,FKey keyboard,FKey pad,V p,int slot=2)
    {
        if(k!=start && k!=end) return;
        if(device==2) finger(slot,k==start?ETouchType::Began:ETouchType::Ended,p);
        else key(device==1?pad:keyboard,k==start);
    };
    auto command=[&](Finger action)
    {
        for(auto b:TouchDeck::buttons) if(b.key==action) return Deck.at(b);
        return V{};
    };
    auto saw=[&](Cue cue){return (TestedCues & (1u<<uint8(cue)))!=0;};
    if(!k)
    {
        pc->FlushPressedKeys();
        if(device!=0) Title();
        TestedCues=0;
    }
    if(device==4)
    {
        auto press=[&](int t,FKey btn) { if(k==t || k==t+1) key(btn,k==t); };
        auto tapAt=[&](int t,V pos) { if(k==t || k==t+1) finger(0,k==t?ETouchType::Began:ETouchType::Ended,pos); };
        press(4,K::Gamepad_DPad_Down);
        press(7,K::Gamepad_DPad_Down);
        press(10,K::Gamepad_FaceButton_Bottom);
        press(13,K::Gamepad_DPad_Down);
        press(16,K::Gamepad_DPad_Down);
        press(19,K::Gamepad_FaceButton_Bottom);
        if(k==22) requireCase(Page==EPage::Tuning && InTitle() && UsingPad(),TEXT("controller settings from title"));
        press(23,K::Right);
        press(26,K::Gamepad_DPad_Down);
        press(29,K::Gamepad_DPad_Left);
        tapAt(32,{1130,361});
        tapAt(35,{1130,361});
        tapAt(38,{1130,505});
        tapAt(41,{771,577});
        if(k==44)
        {
            requireCase(UsingTouch() && Book->Sense==6 && Book->PadSense==4 && Book->SwipeSense==7 &&
                Book->StickZone==2 && Book->Vibration==0,TEXT("independent device controls"));
            TArray<uint8> bytes;
            requireCase(UGameplayStatics::SaveGameToMemory(Book,bytes),TEXT("write settings"));
            auto* restored=Cast<UHarvestSave>(UGameplayStatics::LoadGameFromMemory(bytes));
            requireCase(restored && restored->PadSense==4 && restored->Sense==6 && restored->SwipeSense==7 &&
                restored->StickZone==2 && restored->Vibration==0,TEXT("read settings"));
        }
        tapAt(46,{802,762});
        if(k==49) requireCase(Page==EPage::Options && Choice==2 && Parent==EPage::Title,TEXT("settings done"));
        press(50,K::Gamepad_FaceButton_Right);
        press(53,K::Gamepad_FaceButton_Bottom);
        if(k>=56 && k<=67) axis(K::Gamepad_LeftY,k<60?.22f:k<66?.48f:0.f);
        if(k==60) requireCase(Run.beet.velocity.size()==0 && Page==EPage::Play,TEXT("wide dead zone"));
        if(k==65) requireCase(UsingPad() && Run.beet.velocity.x>100,TEXT("beyond wide dead zone"));
        if(k==70)
        {
            CheckGamepad(true);
            CheckGamepad(false);
            requireCase(!UsingPad() && Page==EPage::Pause && !Deck.active(),TEXT("pause on pad disconnect"));
        }
        press(72,K::Gamepad_FaceButton_Bottom);
        if(k==75) requireCase(UsingPad() && Page==EPage::Play,TEXT("resume after reconnect"));
        if(k==77) finger(0,ETouchType::Began,Deck.home()-V(0,110));
        if(k==81) Activated(false);
        if(k==83) requireCase(Page==EPage::Pause && !Deck.active(),TEXT("release and pause on app deactivation"));
        tapAt(85,{800,652});
        tapAt(88,{800,361});
        if(k==92) requireCase(Page==EPage::Tuning && !InTitle(),TEXT("settings while paused"));
        press(93,K::Escape);
        press(96,K::Escape);
        if(k==100) requireCase(Page==EPage::Pause,TEXT("settings return to pause"));
        press(101,K::Enter);
        if(k>=104 && k<=119) axis(K::Gamepad_LeftY,.235f+.009f*(k-104));
        if(k==120)
        {
            requireCase(UsingPad() && Run.beet.velocity.flat().size()>60,TEXT("gradual tilt switches prompts"));
            axis(K::Gamepad_LeftY,0);
        }
        press(122,K::Gamepad_DPad_Up);
        if(k==126)
        {
            requireCase(UsingPad() && Book->CameraPull==-.25f && Distance<682 && Distance>619,TEXT("smooth D-pad zoom"));
            finger(0,ETouchType::Began,Deck.home()-V(0,110));
            finger(1,ETouchType::Began,{800,335});
            finger(2,ETouchType::Began,{1035,335});
        }
        if(k==127)
        {
            finger(1,ETouchType::Moved,{755,335});
            finger(2,ETouchType::Moved,{1125,335});
        }
        if(k==130)
        {
            requireCase(UsingTouch() && FMath::IsNearlyEqual(Book->CameraPull,-.75f,.001f) &&
                FMath::Abs(Yaw)<.01f && Pending.dir.size()>.98f,TEXT("pinch while walking, no yaw"));
            finger(2,ETouchType::Ended,{1125,335});
            finger(1,ETouchType::Moved,{805,335});
        }
        if(k==132)
        {
            requireCase(Yaw>7 && Pending.dir.size()>.98f,TEXT("one finger resumes camera pan"));
            finger(1,ETouchType::Ended,{805,335});
            finger(0,ETouchType::Ended,Deck.home());
        }
        press(134,K::SpaceBar);
        press(139,K::RightControl);
        press(155,K::MouseScrollDown);
        if(k==158)
        {
            requireCase(saw(Cue::Pound),TEXT("right control slam"));
            requireCase(FMath::IsNearlyEqual(Book->CameraPull,-.5f,.001f),TEXT("wheel zoom after touch"));
            TArray<uint8> bytes;
            requireCase(UGameplayStatics::SaveGameToMemory(Book,bytes),TEXT("write zoom"));
            auto* restored=Cast<UHarvestSave>(UGameplayStatics::LoadGameFromMemory(bytes));
            requireCase(restored && FMath::IsNearlyEqual(restored->CameraDistance(Hub),555.f,.01f) &&
                FMath::IsNearlyEqual(restored->CameraDistance(0),525.f,.01f),TEXT("restore zoom"));
            UE_LOG(LogTemp,Display,TEXT("Controls Tuning PASS | separate speeds, dead zone, vibration settings, save/load, disconnect, focus loss, gradual tilt, D-pad, pinch and wheel zoom"));
            FPlatformMisc::RequestExit(false);
        }
        return;
    }
    if(device==3)
    {
        if(k==3) finger(0,ETouchType::Began,{401,631});
        if(k==4) finger(0,ETouchType::Moved,{821,591});
        if(k==5) finger(0,ETouchType::Ended,{821,591});
        if(k==7) requireCase(UsingTouch() && Page==EPage::Title,TEXT("cancel touch on drag-off"));
        if(k==8) finger(0,ETouchType::Began,{401,631});
        if(k==9) finger(0,ETouchType::Ended,{401,631});
        if(k==11) requireCase(UsingTouch() && Page==EPage::Guide,TEXT("touch guide"));
        if(k==12 || k==13) key(K::Gamepad_FaceButton_Right,k==12);
        if(k==16) requireCase(UsingPad() && Page==EPage::Title && !pc->bShowMouseCursor,TEXT("touch to pad menu"));
        if(k==18 || k==19) key(K::Enter,k==18);
        if(k==21) requireCase(Page==EPage::Play && Scheme==EControls::Keyboard,TEXT("pad to keyboard"));
        if(k>=22 && k<=41) axis(K::Gamepad_LeftY,k<27?.075f:k<39?.25f:0.f);
        if(k==26) requireCase(Run.beet.velocity.flat().size()==0,TEXT("ignore analog stick drift"));
        if(k==36) requireCase(UsingPad() && Run.beet.velocity.x>64 && Run.beet.velocity.x<98,TEXT("fine analog movement"));
        if(k==42 || k==46) key(K::Gamepad_LeftTrigger,k==42);
        if(k==45) requireCase(Looking,TEXT("left trigger focus"));
        if(k==48 || k==49) key(K::Gamepad_RightTrigger,k==48);
        if(k==52) requireCase(saw(Cue::Dash),TEXT("right trigger dash"));
        if(k==65)
        {
            finger(0,ETouchType::Began,Deck.home()-V(0,113));
            finger(1,ETouchType::Began,command(Finger::Jump));
        }
        if(k==68) finger(1,ETouchType::Moved,command(Finger::Jump)+V(111,-20));
        if(k==70)
        {
            requireCase(UsingTouch() && Yaw>10 && saw(Cue::Jump) && Deck.down(Finger::Walk),TEXT("steer while jumping with two thumbs"));
            pc->FlushPressedKeys();
        }
        if(k==71) requireCase(!Deck.active() && Pending.dir.size()==0 && !Pending.jumpHeld,TEXT("focus loss releases touch"));
        if(k==74 || k==75) key(K::Gamepad_Special_Right,k==74);
        if(k==78) requireCase(Page==EPage::Pause && UsingPad(),TEXT("pad pause after touching"));
        if(k==80 || k==81) key(K::S,k==80);
        if(k==84) requireCase(Scheme==EControls::Keyboard && pc->bShowMouseCursor && Choice==1,TEXT("restore keyboard cursor"));
        if(k==86 || k==87) key(K::Gamepad_DPad_Up,k==86);
        if(k==89) requireCase(UsingPad() && Choice==0 && !pc->bShowMouseCursor,TEXT("pad hides cursor again"));
        if(k==91) finger(0,ETouchType::Began,{800,332});
        if(k==92) finger(0,ETouchType::Ended,{800,332});
        if(k==96) requireCase(UsingTouch() && Page==EPage::Play,TEXT("touch resume"));
        if(k==97 || k==98) key(K::LeftMouseButton,k==97);
        if(k==100) requireCase(UsingTouch() && Run.beet.dash<=0,TEXT("ignore synthetic click after touch"));
        if(k==123) axis(K::MouseX,-159);
        if(k==126) requireCase(Scheme==EControls::Keyboard && Yaw<6,TEXT("mouse camera after touch"));
        if(k==129 || k==130) key(K::LeftMouseButton,k==129);
        if(k==132) requireCase(Run.beet.dash>0,TEXT("mouse dash after touch"));
        if(k==133 || k==134) key(K::Gamepad_RightThumbstick,k==133);
        if(k>=136 && k<=143) axis(K::Gamepad_RightY,k==143?0:1);
        if(k==145)
        {
            requireCase(UsingPad() && Elevation<10,TEXT("physical right stick up looks up"));
            Book->Invert=true;
        }
        if(k>=146 && k<=153) axis(K::Gamepad_RightY,k==153?0:1);
        if(k==155)
        {
            requireCase(FMath::IsNearlyEqual(Elevation,21.f,.2f),TEXT("inverted right stick up looks down"));
            Book->Invert=false;
        }
        if(k==156) axis(K::MouseY,65);
        if(k==158) requireCase(Elevation<15,TEXT("mouse up looks up"));
        if(k==160) finger(0,ETouchType::Began,{790,415});
        if(k==161) finger(0,ETouchType::Moved,{790,479});
        if(k==162) finger(0,ETouchType::Ended,{790,479});
        if(k==165)
        {
            requireCase(Elevation>20,TEXT("drag down looks down"));
            UE_LOG(LogTemp,Display,TEXT("Controls Handoff PASS | drag-off, pad, keyboard, drift, fine tilt, LT, RT, two-thumb look, flush, cursor, touch, mouse, viewport pitch and invert"));
        }
        return;
    }
    if(device!=2) button(7,8,K::Down,K::Gamepad_DPad_Down,{});
    button(11,12,K::Enter,K::Gamepad_FaceButton_Bottom,{401,631});
    if(k==15) requireCase(Page==EPage::Guide,TEXT("select guide"));
    button(16,17,K::Escape,K::Gamepad_FaceButton_Right,{1460,830});
    if(k==20) requireCase(Page==EPage::Title && Choice==0,TEXT("guide back"));
    button(22,23,K::Enter,K::Gamepad_FaceButton_Bottom,{401,540});
    if(k==27) requireCase(Page==EPage::Play && Run.index==Hub && int(Scheme)==device,TEXT("start from title"));

    const bool running=(k>=30 && k<77) || (k>=135 && k<167);
    if(device==0 && (k==30||k==77||k==135||k==167)) key(K::W,running);
    if(device==1 && k>=29) axis(K::Gamepad_LeftY,running?1.f:0.f);
    if(device==2)
    {
        if(k==30 || k==135) finger(0,ETouchType::Began,Deck.home()-V(0,109));
        if(k==77 || k==167) finger(0,ETouchType::Ended,Deck.home());
    }
    button(38,52,K::SpaceBar,K::Gamepad_FaceButton_Bottom,command(Finger::Jump));
    button(56,59,K::SpaceBar,K::Gamepad_RightShoulder,command(Finger::Jump));
    button(62,63,K::LeftShift,K::Gamepad_FaceButton_Left,command(Finger::Dash));
    button(68,70,K::C,K::Gamepad_FaceButton_Right,command(Finger::Slam));
    if(device==0 && k==54) axis(K::MouseX,103);
    if(device==1 && k>=52 && k<=61) axis(K::Gamepad_RightX,k==61?0.f:.8f);
    if(device==2)
    {
        if(k==53) finger(1,ETouchType::Began,{805,337});
        if(k>=54 && k<=59) finger(1,ETouchType::Moved,{805+(k-53)*16.f,337});
        if(k==60) finger(1,ETouchType::Ended,{901,337});
        if(k==57) requireCase(Deck.down(Finger::Walk)&&Deck.down(Finger::Look)&&Deck.down(Finger::Jump),TEXT("simultaneous fingers"));
    }
    if(k==79)
    {
        requireCase(Run.beet.p.x>1800,TEXT("run forward"));
        requireCase(Yaw>3,TEXT("look right"));
        requireCase(saw(Cue::Jump) && saw(Cue::Spin),TEXT("jump and double jump"));
        requireCase(saw(Cue::Dash) && saw(Cue::Pound),TEXT("dash and slam"));
    }
    button(82,85,K::F,K::Gamepad_FaceButton_Top,command(Finger::Focus));
    if(k==84) requireCase(Looking,TEXT("focus"));
    button(86,87,K::R,K::Gamepad_RightThumbstick,command(Finger::Center));
    if(k==89) requireCase(FMath::IsNearlyEqual(Elevation,21.f),TEXT("center"));
    button(91,92,K::M,K::Gamepad_LeftShoulder,command(Finger::Map));
    if(k==96) requireCase(Page==EPage::Fields,TEXT("map"));
    button(98,99,K::Escape,K::Gamepad_FaceButton_Right,{1462,830});
    if(k==103) requireCase(Page==EPage::Play,TEXT("close map"));
    button(106,107,K::P,K::Gamepad_Special_Right,command(Finger::Pause));
    if(k==111) requireCase(Page==EPage::Pause,TEXT("pause"));
    button(114,115,K::Enter,K::Gamepad_FaceButton_Bottom,{800,332});
    if(k==120) requireCase(Page==EPage::Play,TEXT("resume"));

    if(k==127)
    {
        // Start a separate wall-kick case inside the practice lane.
        Run.resetPlayer(false);
        Run.beet.p={164,-2215,14};
        Run.beet.p.z=Run.level.floor(Run.beet.p+V(0,0,7),0,&Run.beet.floorId);
        Yaw=90;
        Intro=0;
        Camera(0,true);
        TestedCues=0;
    }
    button(136,147,K::SpaceBar,K::Gamepad_FaceButton_Bottom,command(Finger::Jump));
    button(156,159,K::SpaceBar,K::Gamepad_FaceButton_Bottom,command(Finger::Jump));
    if(k==181)
    {
        requireCase(saw(Cue::Kick),TEXT("kick from practice wall"));
        requireCase(!Deck.active(),TEXT("no stuck controls"));
        UE_LOG(LogTemp,Display,TEXT("Controls %s PASS | guide, back, play, run, look, jump, double jump, dash, slam, focus, recenter, map, pause, resume, wall jump"),name);
    }
}

// Run the same two-second launch and half-second camera pan through the
// viewport at rates below, equal to, and above the 120 Hz physics clock.
void ABeetPawn::PacingTest()
{
    constexpr int rates[]={30,40,50,60,72,90,120,144,240};
    auto* pc=Cast<ABeetController>(Controller);
    if(!pc || !GetWorld()->GetGameViewport() || ShotStep>=int(UE_ARRAY_COUNT(rates))) return;
    auto* scene=GetWorld()->GetGameViewport()->GetGameViewport();
    const int hz=rates[ShotStep],k=ShotFrame++;
    const auto source=FInputDeviceId::CreateFromInternalId(0);
    const FGeometry geometry=FGeometry::MakeRoot(FVector2D(scene->GetSizeXY()),FSlateLayoutTransform());
    auto press=[&](bool held)
    {
        const FKeyEvent key(EKeys::Gamepad_FaceButton_Bottom,FModifierKeysState(),source,false,0,0);
        if(held) scene->OnKeyDown(geometry,key); else scene->OnKeyUp(geometry,key);
    };
    auto axis=[&](FKey key,float value)
    {
        scene->OnAnalogValueChanged(geometry,FAnalogInputEvent(key,FModifierKeysState(),source,false,0,0,value));
    };
    if(k==0)
    {
        pc->FlushPressedKeys();
        Run.load(garden::Hub);
        Open(EPage::Play);
        Yaw=Intro=TestHeight=TestDistance=0;
        MaxPanError=0;
        TestedCues=0;
        Elevation=21;
        Camera(0,true);
        if(!ShotStep)
        {
            // Back up to the end wall in one-centimetre increments. The
            // camera should settle against the wall, not jump toward Beet
            // in increments of the obstruction probe's stride.
            double worst=0,closest=1.e6;
            float reach=622;
            FVector previous;
            for(int i=0;i<=550;i++)
            {
                FVector feet(garden::HallEnd-710+i,0,garden::HallHeight);
                FRotator look(-21,180,0);
                const FVector current=WorldArt.FollowCamera(Run,feet,look,622,reach,i?1.f/120.f:0.f);
                if(i) worst=FMath::Max(worst,(current-previous).Size());
                closest=FMath::Min(closest,garden::HallEnd-62.-current.X);
                previous=current;
            }
            const bool smooth=worst<2.1 && closest>=39. && closest<69.;
            UE_LOG(LogTemp,Display,TEXT("Camera wall | max step %.3f cm | clearance %.3f cm | %s"),
                worst,closest,smooth?TEXT("PASS"):TEXT("FAIL"));
            if(!smooth) ++CheckFrames;
        }
        // FApp's fixed interval is captured before the parallel tick. Use
        // world time dilation to give the pawn each desired frame interval.
        UGameplayStatics::SetGlobalTimeDilation(this,30.f/hz);
        press(true);
    }
    if(k==hz/2-1 || k==hz/2+1) press(false);
    if(k==hz/2) press(true);
    if(k<=2*hz) axis(EKeys::Gamepad_LeftY,k<2*hz?1.f:0.f);
    if(k>=2*hz) axis(EKeys::Gamepad_RightX,k<5*hz/2?.64f:0.f);
    TestHeight=FMath::Max(TestHeight,Run.beet.p.z);
    // The simulated position advances at 120 Hz. The rendered camera must
    // travel uniformly per display frame even between two simulation ticks.
    if(k>hz/3 && k<2*hz)
        MaxPanError=FMath::Max(MaxPanError,FMath::Abs(Eye.X-LastEyeX-665./hz));
    LastEyeX=Eye.X;
    if(k==2*hz) TestDistance=Run.beet.p.x-Run.level.start.x;
    if(k!=5*hz/2) return;
    const float expected=92*garden::stick(.64f,0,.12f,true).x;
    const bool ok=(TestedCues&(1u<<uint8(garden::Cue::Spin))) && Run.beet.grounded() &&
        FMath::Abs(Run.time-2.5f)<.0005f && FMath::Abs(Yaw-expected)<.03f &&
        FMath::Abs(TestHeight-351.172f)<.2f && FMath::Abs(TestDistance-1261.206f)<.15f && MaxPanError<.004;
    UE_LOG(LogTemp,Display,TEXT("Pacing %d Hz | %.6f s | travel %.3f cm | peak %.3f cm | pan %.3f deg | frame error %.5f cm | %s"),
        hz,Run.time,TestDistance,TestHeight,Yaw,MaxPanError,ok?TEXT("PASS"):TEXT("FAIL"));
    if(!ok) ++CheckFrames;
    ShotFrame=0;
    if(++ShotStep==int(UE_ARRAY_COUNT(rates)))
    {
        if(CheckFrames)
        {
            UE_LOG(LogTemp,Error,TEXT("Pacing FAIL | %d rates"),CheckFrames);
            FPlatformMisc::RequestExitWithStatus(true,9);
        }
        else
        {
            UE_LOG(LogTemp,Display,TEXT("Pacing PASS | 9 render rates from 30 to 240 Hz"));
            FPlatformMisc::RequestExit(false);
        }
    }
}
#endif
