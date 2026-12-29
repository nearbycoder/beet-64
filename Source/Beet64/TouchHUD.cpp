#include "BeetCanvas.h"
#include "Engine/Texture2D.h"

void FBeetCanvas::Glyph(int id,float x,float y,float size,float opacity)
{
    Hud.DrawTexture(Commands,X+(x-size*.5f)*S,Y+(y-size*.5f)*S,size*S,size*S,
        (id%8)*.125f,(id/8)*.25f,.125f,.25f,Tone(White,opacity));
}

void FBeetCanvas::TouchHUD()
{
    using namespace garden;
    const TouchDeck& deck=Player.Deck;
    const bool moving=deck.down(Finger::Walk);
    const V base=deck.origin;
    const V knob=base+deck.travel.unit()*FMath::Min(79.f,deck.travel.size()*.77f);
    Glyph(19,base.x,base.y,279,moving?.97f:.72f);
    Glyph(20,knob.x,knob.y,moving?112:104,moving?.98f:.76f);
    int icon=12;
    for(const auto& b:TouchDeck::buttons)
    {
        const auto pos=deck.at(b);
        const bool held=deck.down(b.key);
        float alpha=held?1.f:b.key==Finger::Jump?.92f:.84f;
        if(!held && ((b.key==Finger::Dash && (!Run.beet.canDash || Run.beet.dashWait>0)) ||
            (b.key==Finger::Slam && Run.beet.grounded()))) alpha=.58f;
        Glyph(icon++,pos.x,pos.y,b.radius*(held?1.93f:2.15f),alpha);
    }
    if(Run.index==Hub && !Book.BrassKey && Player.Age<7 && !deck.down(Finger::Look))
    {
        const float x=800,y=258;
        Round(x-201,y-24,402,51,24,Ink,.73f);
        Text(TEXT("Swipe to turn the camera"),x,y,28,Cream,.5,1,false,378);
    }
}
