#include "BeetPawn.h"
#include "Castle.h"
#include "GameFramework/PlayerController.h"
#include "InputCoreTypes.h"
#include "Kismet/KismetSystemLibrary.h"

void ABeetPawn::Activated(bool active)
{
    if(active || !Book) return;
    ReleaseInput();
    if(Page==EPage::Warp || Page==EPage::Return) PauseOnArrival=true;
    if(Page==EPage::Play) { Save(); Open(EPage::Pause); }
}

void ABeetPawn::CheckGamepad(bool connected)
{
    if(HadGamepad && !connected && UsingPad())
    {
        if(auto* pc=Cast<APlayerController>(Controller)) pc->FlushPressedKeys();
        Scheme=FPlatformMisc::SupportsTouchInput()?EControls::Touch:EControls::Keyboard;
        Activated(false);
    }
    HadGamepad=connected;
}

void ABeetPawn::Rumble(garden::Cue cue,int value)
{
    auto* pc=Cast<APlayerController>(Controller);
    if(!pc) return;
    using C=garden::Cue;
    const float gain=Book->Vibration==2?1.f:.52f;
    auto pulse=[&](float strength,float duration,bool heavy)
    {
        pc->PlayDynamicForceFeedback(strength*gain,duration,heavy,!heavy,heavy,!heavy);
    };
    switch(cue)
    {
    case C::Dash: case C::Spin: pulse(.26f,.068f,false); break;
    case C::Kick: case C::Spring: pulse(.45f,.087f,false); break;
    case C::Bloom: case C::ClaimKey: pulse(.46f,.15f,false); break;
    case C::Land: if(value) pulse(.66f,.14f,true); break;
    case C::BossHit: case C::Hit: pulse(.81f,.17f,true); pulse(.54f,.09f,false); break;
    case C::Break: case C::Defeat: pulse(.38f,.082f,true); break;
    case C::Portal: pulse(.32f,.18f,true); break;
    default: break;
    }
}

int ABeetPawn::RowCount() const
{
    switch(Page)
    {
    case EPage::Title: return 4;
    case EPage::Pause: return 6;
    case EPage::Fields: return Run.index==garden::Hub ? 6 : 5;
    case EPage::Options: return Book->TotalSeeds()>=64?9:8;
    case EPage::Tuning: return 7;
    case EPage::Result: return 3;
    case EPage::Confirm: return 2;
    default: return 1;
    }
}

void ABeetPawn::Menu(int direction,bool back)
{
    if(back)
    {
        PlaySound(TEXT("Button"),.7f,.75f);
        switch(Page)
        {
        case EPage::Title: Choice=3; return;
        case EPage::Pause: Open(EPage::Play); return;
        case EPage::Result: ReturnToGallery(); return;
        case EPage::Confirm: Open(EPage::Options, Book->TotalSeeds()>=64?7:6); return;
        case EPage::Tuning: Save(); Open(EPage::Options,2); return;
        default: Save(); Open(Parent); return;
        }
    }
    if(Page!=EPage::Options && Page!=EPage::Tuning && direction!=0) return;
    PlaySound(TEXT("Button"),.79f,1.22f);
    switch (Page)
    {
    case EPage::Title:
        if (Choice==0) Garden(Book->Current);
        else if (Choice==1) Open(EPage::Guide);
        else if (Choice==2) Open(EPage::Options);
        else UKismetSystemLibrary::QuitGame(this,Cast<APlayerController>(Controller),EQuitPreference::Quit,false);
        break;
    case EPage::Pause:
        if(Choice==0) Open(EPage::Play);
        else if(Choice==1) Open(EPage::Guide);
        else if(Choice==2)
        {
            Run.resetPlayer(true); Yaw=0; Elevation=21;
            Camera(0,true); Open(EPage::Play);
        }
        else if(Choice==3)
        {
            if(Run.index==garden::Hub) Open(EPage::Fields);
            else {Save(); ReturnToGallery();}
        }
        else if(Choice==4) Open(EPage::Options);
        else { Save(); Title(); }
        break;
    case EPage::Guide: Open(Parent); break;
    case EPage::Fields:
        if(Run.index==garden::Hub) Visit(Choice);
        else
        {
            if(Choice!=4 && Run.goalMet(Choice)) {PlaySound(TEXT("Button"),.7f,.68f); break;}
            Focus=Choice==4?-1:Choice;
            Open(EPage::Play);
            Toast(Choice==4?TEXT("Following the nearest objective"):FString::Printf(TEXT("Tracking   %hs"),Run.level.jobs[Focus].name));
        }
        break;
    case EPage::Tuning:
    case EPage::Options:
    {
        auto adjust=[&](int& x,int low)
        {
            x=direction==0?(x==10?low:x+1):FMath::Clamp(x+direction,low,10);
        };
        auto cycle=[&](int& x) { x=(x+(direction<0?2:1))%3; };
        if(Page==EPage::Tuning)
        {
            if(Choice==0) adjust(Book->Sense,1);
            if(Choice==1) adjust(Book->PadSense,1);
            if(Choice==2) adjust(Book->SwipeSense,1);
            if(Choice==3) Book->Invert=!Book->Invert;
            if(Choice==4) cycle(Book->StickZone);
            if(Choice==5)
            {
                cycle(Book->Vibration);
                if(UsingPad() && Book->Vibration && !IsTest) Rumble(garden::Cue::Kick,0);
            }
            if(Choice==6) { if(!direction) { Save(); Open(EPage::Options,2); } return; }
            Dirty=true;
            break;
        }
        if (Choice>=RowCount()-2)
        {
            if(direction) return;
            if(Choice==RowCount()-2) Open(EPage::Confirm);
            else { Save(); Open(Parent); }
            return;
        }
        if(Choice==0) { adjust(Book->Music,0); UpdateMusic(); }
        if(Choice==1) { adjust(Book->Effects,0); PlaySound(TEXT("Seed"),.74f); }
        if(Choice==2) { if(!direction) Open(EPage::Tuning); return; }
        if(Choice==3) Book->Gentle=!Book->Gentle;
        if(Choice==4) cycle(Book->Quality);
        if(Choice==5) Book->TouchOverlay=!Book->TouchOverlay;
        if(Choice==6)
        {
            Book->Crown=!Book->Crown;
            CrownWorn=Book->Crown;
            WorldArt.Dress(CrownWorn,Book->Paint==255);
            WorldArt.Animate(Run,0,Clock,InTitle(),false,Eye);
        }
        Dirty=true;
        break;
    }
    case EPage::Confirm:
        if (Choice==0) Menu(0,true);
        else
        {
            Book->Seeds.Init(0,garden::CourseCount); Book->Flags.Init(0,garden::CourseCount);
            Book->Flowers.Init(0,garden::CourseCount); Book->BrassKey=false;
            Book->Current=-1; Book->Completed=0; Book->Paint=0;
            ResetBackup=true; Dirty=true; Save(); Title();
        }
        break;
    case EPage::Result:
        if (Choice==0) ReturnToGallery();
        else if (Choice==1) Start(Run.index,true);
        else Title();
        break;
    default: break;
    }
}

void ABeetPawn::Input(float dt)
{
    auto* pc=Cast<APlayerController>(Controller);
    if (!pc || Page==EPage::Warp || Page==EPage::Return) return;
    auto tap=[&](FKey key){return pc->WasInputKeyJustPressed(key);};
    auto held=[&](FKey key){return pc->IsInputKeyDown(key);};
    auto axis=[&](FKey key){return pc->GetInputAnalogKeyState(key);};
    using K=EKeys;
    const auto zone=garden::ranges[Book->StickZone];
    const auto left=garden::stick(axis(K::Gamepad_LeftX),axis(K::Gamepad_LeftY),zone.walk);
    const auto right=garden::stick(axis(K::Gamepad_RightX),axis(K::Gamepad_RightY),zone.look,true);
    // Compare against the last meaningful tilt, so a slow ramp over many
    // frames can still take ownership of the prompts on high-refresh displays.
    const bool walkMoved=(left-PrevLeft).size()>.016f;
    const bool lookMoved=(right-PrevRight).size()>.014f;
    if(walkMoved || left.size()==0) PrevLeft=left;
    if(lookMoved || right.size()==0) PrevRight=right;
    float dx=0,dy=0;
    pc->GetInputMouseDelta(dx,dy);
    const auto touch=Deck.sample();
    SuppressMouse=FMath::Max(0.f,SuppressMouse-dt);
    const bool mouseOK=SuppressMouse<=0 && !Deck.active();
    const bool click=mouseOK && tap(K::LeftMouseButton);
    const bool accept=tap(K::Gamepad_FaceButton_Bottom);
    const bool cancel=tap(K::Gamepad_FaceButton_Right);
    const bool pause=tap(K::Gamepad_Special_Right) || tap(K::Escape) || tap(K::P) || touch.pause;
    const bool guide=tap(K::Tab) || tap(K::Gamepad_Special_Left);
    const bool album=tap(K::M) || tap(K::Gamepad_LeftShoulder) || touch.map;
    const bool padInput=(walkMoved && left.size()>.036f) || (lookMoved && right.size()>.021f) || accept || cancel ||
        tap(K::Gamepad_FaceButton_Left) || tap(K::Gamepad_FaceButton_Top) || tap(K::Gamepad_RightThumbstick) ||
        tap(K::Gamepad_Special_Right) || tap(K::Gamepad_Special_Left) || tap(K::Gamepad_LeftShoulder) ||
        tap(K::Gamepad_LeftTrigger) || tap(K::Gamepad_RightTrigger) ||
        tap(K::Gamepad_RightShoulder) || tap(K::Gamepad_DPad_Up) || tap(K::Gamepad_DPad_Down) ||
        tap(K::Gamepad_DPad_Left) || tap(K::Gamepad_DPad_Right);
    const bool keyboard=tap(K::SpaceBar) || tap(K::Enter) || tap(K::Escape) || tap(K::BackSpace) ||
        tap(K::W) || tap(K::A) || tap(K::S) || tap(K::D) || tap(K::Down) || tap(K::Up) || tap(K::Left) || tap(K::Right) ||
        tap(K::LeftShift) || tap(K::RightShift) || tap(K::LeftControl) || tap(K::RightControl) || tap(K::C) || tap(K::Tab) || tap(K::P) ||
        tap(K::M) || tap(K::F) || tap(K::R);
    const bool mouse=click || (mouseOK && (tap(K::RightMouseButton)||tap(K::MouseScrollUp)||tap(K::MouseScrollDown) ||
        (Age>.21f && FMath::Abs(dx)+FMath::Abs(dy)>1.6f)));
    if(touch.tapped || Deck.active() || MenuFinger>=0 || TouchChoice!=-1) Scheme=EControls::Touch;
    else if(padInput) Scheme=EControls::Xbox;
    else if(keyboard || mouse) Scheme=EControls::Keyboard;

    if(Page!=EPage::Play)
    {
        if(Page==EPage::Result && Age<.61f) return;
        FVector2D mousePosition;
        int clicked=TouchChoice, delta=TouchDirection;
        TouchChoice=-1; TouchDirection=0;
        if(clicked>=0) Choice=clicked;
        if(pc->GetMousePosition(mousePosition.X,mousePosition.Y))
        {
            if(mouseOK && clicked==-1 && (click || !Cursor.Equals(mousePosition,2.)))
            {
                if(click || (Age>.14f && Cursor.X>=0 && !padInput && !keyboard && MenuFinger<0))
                {
                    Scheme=EControls::Keyboard;
                    for(const FMenuRegion& r:Regions) if(r.Bounds.IsInside(mousePosition))
                    {
                        if(r.Index>=0)
                        {
                            if(Choice!=r.Index) PlaySound(TEXT("Button"),.41f);
                            Choice=r.Index;
                        }
                        if(click) { clicked=r.Index; delta=r.Direction; }
                        break;
                    }
                }
            }
            Cursor=mousePosition;
        }
        bool showCursor=Scheme==EControls::Keyboard;
        if(showCursor!=pc->bShowMouseCursor) pc->SetShowMouseCursor(showCursor);
        int mx=int(tap(K::D)||tap(K::Right)||tap(K::Gamepad_DPad_Right))-int(tap(K::Left)||tap(K::A)||tap(K::Gamepad_DPad_Left));
        int my=int(tap(K::Down)||tap(K::S)||tap(K::Gamepad_DPad_Down))-int(tap(K::Up)||tap(K::W)||tap(K::Gamepad_DPad_Up));
        int hx=int(held(K::Gamepad_DPad_Right))-int(held(K::Gamepad_DPad_Left));
        int hy=int(held(K::Gamepad_DPad_Down))-int(held(K::Gamepad_DPad_Up));
        if(FMath::Max(FMath::Abs(left.x),FMath::Abs(left.y))<.34f) UsedStick=false;
        if(!hx && !hy && FMath::Max(FMath::Abs(left.x),FMath::Abs(left.y))>(UsedStick?.34f:.58f))
        {
            UsedStick=true;
            if(FMath::Abs(left.x)>FMath::Abs(left.y)) hx=left.x>0?1:-1;
            else hy=left.y>0?-1:1;
        }
        if(!hx && !hy) { HeldMenuX=HeldMenuY=0; RepeatTime=0; }
        else
        {
            RepeatTime-=dt;
            bool changed=hx!=HeldMenuX || hy!=HeldMenuY;
            if(changed || RepeatTime<=0)
            {
                if(!mx && !my && UsingPad()) { mx=hx; my=hy; }
                HeldMenuX=hx; HeldMenuY=hy;
                RepeatTime=changed?.39f:.148f;
            }
        }
        if(Page==EPage::Fields && mx) my=mx;
        if(my)
        {
            Choice=(Choice+my+RowCount())%RowCount();
            PlaySound(TEXT("Button"),.6f);
        }
        if(clicked==-2 || pause || cancel || tap(K::BackSpace) || (Page==EPage::Guide && guide) || (Page==EPage::Fields && album)) Menu(0,true);
        else if(tap(K::Enter)||tap(K::SpaceBar)||accept||clicked>=0) Menu(delta,false);
        else if(mx && (Page==EPage::Options || Page==EPage::Tuning)) Menu(mx,false);
        return;
    }

    if(pause) { Save(); Open(EPage::Pause); return; }
    if(guide) { Open(EPage::Guide); Parent=EPage::Play; return; }
    if(album)
    {
        Open(EPage::Fields,Run.index==garden::Hub?Book->Album().currentWing():(Focus>=0?Focus:4));
        Parent=EPage::Play; return;
    }
    if(Age<.12f || !mouseOK) dx=dy=0;
    const float mouseGain=.42f+Book->Sense*.116f;
    const float padGain=.42f+Book->PadSense*.116f;
    const float fingerGain=.42f+Book->SwipeSense*.116f;
    const float invert=Book->Invert?-1.f:1.f;
    // Mouse and finger motion are per-event deltas. The right stick and
    // keyboard are rates, so only these terms use frame time.
    Yaw+=dx*.132f*mouseGain+touch.drag.x*.184f*fingerGain
        +dt*(right.x*184*padGain+(int(held(K::Right))-int(held(K::Left)))*145);
    // FSceneViewport inverts the physical right stick's Y value. Up is
    // therefore negative here, just like a swipe up in screen coordinates.
    const float vertical=touch.drag.y*.146f*fingerGain-dy*.13f*mouseGain+right.y*dt*114*padGain;
    Elevation=FMath::Clamp(Elevation+invert*(vertical
        +dt*(int(held(K::Down))-int(held(K::Up)))*85),4.f,66.f);
    const int wheel=mouseOK?int(tap(K::MouseScrollDown))-int(tap(K::MouseScrollUp)):0;
    const int padZoom=int(tap(K::Gamepad_DPad_Down))-int(tap(K::Gamepad_DPad_Up));
    const float pull=FMath::Clamp(Book->CameraPull+(wheel+padZoom)*.25f-touch.pinch/270.f,-1.f,1.f);
    if(!FMath::IsNearlyEqual(pull,Book->CameraPull))
    {
        Book->CameraPull=pull;
        Dirty=true;
    }
    // The boom already eases out of collisions. Ease user-controlled
    // zoom-in here too, leaving physical obstructions free to stop it at once.
    const float desired=Book->CameraDistance(Run.index);
    Distance=desired<Distance?FMath::Lerp(Distance,desired,1.f-FMath::Exp(-12.f*dt)):desired;
    if(tap(K::R) || tap(K::Gamepad_RightThumbstick) || touch.center)
    {
        Yaw=orchard::Vec(Run.beet.facing).Rotation().Yaw;
        Elevation=21;
    }
    Looking=held(K::F)||held(K::Gamepad_FaceButton_Top)||held(K::Gamepad_LeftTrigger)||touch.focus;
    if(Looking)
    {
        const auto dir=orchard::Vec(Target()-Run.beet.p).Rotation();
        const float follow=1.f-FMath::Exp(-9.f*dt);
        Yaw+=float(FMath::FindDeltaAngleDegrees(double(Yaw),dir.Yaw))*follow;
        Elevation=FMath::Lerp(Elevation,float(FMath::Clamp(22.-dir.Pitch*.65,8.,46.)),follow);
    }
    Yaw=FRotator::NormalizeAxis(Yaw);
    const float forward=left.y+touch.walk.y+(int(held(K::W))-int(held(K::S)));
    const float side=left.x+touch.walk.x+(int(held(K::D))-int(held(K::A)));
    const float angle=FMath::DegreesToRadians(Yaw);
    Pending.dir={forward*FMath::Cos(angle)-side*FMath::Sin(angle),forward*FMath::Sin(angle)+side*FMath::Cos(angle)};
    Pending.jump|=tap(K::SpaceBar)||accept||tap(K::Gamepad_RightShoulder)||touch.jump;
    Pending.jumpHeld=held(K::SpaceBar)||held(K::Gamepad_FaceButton_Bottom)||held(K::Gamepad_RightShoulder)||touch.held;
    Pending.dash|=tap(K::LeftShift)||tap(K::RightShift)||click||tap(K::Gamepad_FaceButton_Left)||tap(K::Gamepad_RightTrigger)||touch.dash;
    Pending.pound|=tap(K::LeftControl)||tap(K::RightControl)||tap(K::C)||(mouseOK&&tap(K::RightMouseButton))||cancel||touch.slam;
}
