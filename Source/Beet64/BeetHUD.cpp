#include "BeetCanvas.h"
#include "Engine/Canvas.h"
#include "Engine/Texture2D.h"
#include "Misc/FileHelper.h"
#include "GameFramework/PlayerController.h"

FBeetCanvas::FBeetCanvas(ABeetHUD& widget,ABeetPawn& pawn)
    : Hud(widget),Player(pawn),Run(pawn.Run),Book(*pawn.Book)
{
    auto fetch=[&](const TCHAR* name) -> UTexture2D*
    {
        auto& ptr=Hud.Images.FindOrAdd(FName(name));
        if(!ptr) ptr=orchard::Texture(name);
        return ptr;
    };
    Commands=fetch(TEXT("Controls.png"));
    Font=fetch(TEXT("Letters.png")); Icons=fetch(TEXT("Icons.png")); Logo=fetch(TEXT("Title.png"));
    if(Hud.Advances.Num()!=192)
    {
        TArray<uint8> b;
        FFileHelper::LoadFileToArray(b,*(FPaths::ProjectContentDir()/TEXT("Garden/Widths.bin")));
        Hud.Advances.Init(54.f,192);
        if(b.Num()==192*sizeof(float)) FMemory::Memcpy(Hud.Advances.GetData(),b.GetData(),b.Num());
    }
    S=FMath::Min(Hud.Canvas->SizeX/1600.f,Hud.Canvas->SizeY/900.f);
    X=(Hud.Canvas->SizeX-1600*S)*.5f;
    Y=(Hud.Canvas->SizeY-900*S)*.5f;
    Player.Deck.fit(Hud.Canvas->SizeX,Hud.Canvas->SizeY);
    Step=Player.Age;
    Wave=FMath::Sin(Step*4.2f);
}
FLinearColor FBeetCanvas::Tone(Color c,float a) const
{
    FLinearColor tint=FLinearColor::FromSRGBColor(orchard::Paint(c));
    tint.A=a*Alpha;
    return tint;
}
void FBeetCanvas::Box(float x,float y,float w,float h,Color c,float a)
{
    Hud.DrawRect(Tone(c,a),X+x*S,Y+y*S,w*S,h*S);
}
void FBeetCanvas::Round(float x,float y,float w,float h,float r,Color c,float a)
{
    r=FMath::Min3(r,w*.5f,h*.5f);
    if(r<.5f) { Box(x,y,w,h,c,a);return; }
    if(w>2*r) Box(x+r,y,w-2*r,h,c,a);
    for(int k=0;k<2;k++)
    {
        float left=x+k*(w-r);
        if(h>2*r) Box(left,y+r,r,h-2*r,c,a);
        for(int j=0;j<2;j++)
            Hud.DrawTexture(Icons,X+left*S,Y+(y+j*(h-r))*S,r*S,r*S,
                (2+k*126)/1024.f,(2+j*126)/1024.f,126/1024.f,126/1024.f,Tone(c,a));
    }
}
void FBeetCanvas::Card(float x,float y,float w,float h,Color face,float r)
{
    Round(x,y+7,w,h,r,Ink,.62f);
    Round(x,y,w,h,r,Ink);
    Round(x+5,y+5,w-10,h-10,r-5,Mauve);
    Round(x+7,y+9,w-14,h-16,r-7,face);
}
void FBeetCanvas::Image(int id,float x,float y,float size,Color tint,float angle)
{
    Hud.DrawTexture(Icons,X+(x-size*.5f)*S,Y+(y-size*.5f)*S,size*S,size*S,
        (id%4)*.25f,(id/4)*.25f,.25f,.25f,Tone(tint),BLEND_Translucent,1,false,angle,FVector2D(.5,.5));
}

float FBeetCanvas::Width(const FString& text,float size,int face) const
{
    float length=0;
    for(TCHAR ch:text) length+=Hud.Advances[face*96+FMath::Clamp(int(ch)-32,0,95)];
    return length*size/94.f;
}

void FBeetCanvas::Text(const FString& text,float x,float y,float size,Color tint,float align,int face,bool outline,float bound)
{
    if(text.IsEmpty()) return;
    float width=Width(text,size,face);
    if(bound>0 && width>bound) { size*=bound/width; width=bound; }
    const float scale=size/94.f, square=128*scale;
    float upper=y+(face==0?.34f:.32f)*size-96*scale;
    for(int pass=outline?2:0;pass>=0;--pass)
    {
        float left=x-width*align;
        float top=upper+(pass==2?size*.074f:0);
        FLinearColor color=Tone(pass?Ink:tint);
        for(TCHAR ch:text)
        {
            int k=FMath::Clamp(int(ch)-32,0,95);
            float advance=Hud.Advances[face*96+k]*scale;
            if(k)
            {
                Hud.DrawTexture(Font,X+(left+advance*.5f-square*.5f)*S,Y+top*S,square*S,square*S,
                    (k%16)/16.f,(k/16+face*12+(pass?6:0))/24.f,1/16.f,1/24.f,color);
            }
            left+=advance;
        }
    }
}

void FBeetCanvas::Region(int i,float x,float y,float w,float h,int delta)
{
    Player.Regions.Add({i,FBox2D(FVector2D(X+x*S,Y+y*S),FVector2D(X+(x+w)*S,Y+(y+h)*S)),delta});
}
void FBeetCanvas::Button(int i,const FString& label,float cx,float cy,float w,float size)
{
    bool focus=i==Player.Choice;
    float height=size*1.62f;
    Region(i,cx-w*.5f,cy-height*.52f,w,height*1.04f);
    if(focus)
    {
        float left=cx-w*.5f,top=cy-height*.5f;
        Round(left-5,top-5,w+10,height+14,height,Ink);
        Round(left,top,w,height+3,height,0xe8781c);
        Round(left+1,top,w-2,height-5,height,Gold);
        Round(left+18,top+4,w-36,5,3,Lemon);
        if(Player.UsingPad()) Glyph(0,left+36,cy-2,size*1.19f);
        else Image(7,left+32+Wave*3,cy-1,size*.72f,Cocoa);
        Image(8,left+w-30,cy-1,size*.75f,Cream);
    }
    Text(label,cx,cy-2,focus?size:size*.9f,focus?Ink:Cream,.5,0,!focus,w-85);
}

void ABeetHUD::DrawHUD()
{
    Super::DrawHUD();
    auto* pawn=Cast<ABeetPawn>(GetOwningPawn());
    if(!Canvas || !pawn || !pawn->Book || pawn->HideHUD || pawn->Page==EPage::Warp || pawn->Page==EPage::Return) return;
    pawn->Regions.Reset();
    FBeetCanvas ui(*this,*pawn);
    if(pawn->Page!=EPage::Title && pawn->Page!=EPage::Play)
        DrawRect(ui.Tone(0x161033,pawn->Page==EPage::Result?.14f:.56f),0,0,Canvas->SizeX,Canvas->SizeY);
    switch(pawn->Page)
    {
        case EPage::Title: ui.Title(); break;
        case EPage::Play: ui.Play(); break;
        case EPage::Pause: ui.Pause(); break;
        case EPage::Options: case EPage::Tuning: case EPage::Confirm: ui.Settings(); break;
        case EPage::Guide: ui.Guide(); break;
        case EPage::Fields: ui.Journal(); break;
        case EPage::Result: ui.Result(); break;
        default: break;
    }
    if(pawn->Page==EPage::Play && pawn->ShowTouch()) ui.TouchHUD();
    if(pawn->SaveError) ui.Text(TEXT("Couldn't save progress"),800,848,30,0xffba96,.5,1,true);
}
