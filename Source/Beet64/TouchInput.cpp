#include "BeetPawn.h"

bool ABeetController::InputTouch(FTouchId id,ETouchType::Type event,const FVector2D& point,float force,uint64 timestamp)
{
    if(auto* player=Cast<ABeetPawn>(GetPawn()))
    {
        int32 width=0,height=0;
        GetViewportSize(width,height);
        if(width>0 && height>0)
        {
            player->FingerEvent(int32(id.GetIndex()),event,point,width,height);
            return true;
        }
    }
    return Super::InputTouch(id,event,point,force,timestamp);
}

void ABeetController::FlushPressedKeys()
{
    Super::FlushPressedKeys();
    if(auto* player=Cast<ABeetPawn>(GetPawn())) player->ReleaseInput();
}

void ABeetPawn::ReleaseInput()
{
    Pending={};
    Deck={};
    Looking=false;
    TouchChoice=MenuFinger=-1;
    TouchDirection=HeldMenuX=HeldMenuY=0;
    UsedStick=false;
    RepeatTime=0;
    PrevLeft=PrevRight={};
}

void ABeetPawn::FingerEvent(int32 id,ETouchType::Type event,FVector2D point,int32 width,int32 height)
{
    if(id<0 || id>=garden::TouchDeck::count || Page==EPage::Return) return;
    // Screen-space coordinates here and in the HUD are viewport pixels.
    // Consume the touch natively, suppressing synthetic mouse events on
    // Windows convertibles without changing the user's mouse settings.
    if(event==ETouchType::Began) Scheme=EControls::Touch;
    SuppressMouse=.32f;
    if(Page==EPage::Play || Page==EPage::Warp)
    {
        Deck.fit(float(width),float(height));
        const double scale=FMath::Min(width/1600.,height/900.);
        const garden::V local{float((point.X-width*.5)/scale+800.),float((point.Y-height*.5)/scale+450.)};
        if(event==ETouchType::Began) Deck.begin(id,local);
        else if(event==ETouchType::Ended) Deck.end(id);
        else Deck.move(id,local);
        if(Page==EPage::Warp) Deck.keepWalk();
        return;
    }
    if(Page==EPage::Result && Age<.61f) return;
    if(event==ETouchType::Began && MenuFinger<0)
    {
        for(const auto& region:Regions)
        {
            if(!region.Bounds.IsInside(point)) continue;
            MenuFinger=id;
            TouchRegion=region;
            DownPoint=point;
            if(TouchRegion.Index>=0) Choice=TouchRegion.Index;
            break;
        }
    }
    else if(MenuFinger==id)
    {
        // A menu row commits on release. Sliding off the row cancels it.
        if(!TouchRegion.Bounds.ExpandBy(7).IsInside(point) || (point-DownPoint).Size()>height*.088)
        {
            MenuFinger=-1;
            return;
        }
        if(event==ETouchType::Ended)
        {
            TouchChoice=TouchRegion.Index;
            TouchDirection=TouchRegion.Direction;
            MenuFinger=-1;
        }
    }
}
