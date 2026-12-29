#pragma once
#include "BeetPawn.h"
#include "Castle.h"
#include "CastArt.h"
#include "CastleArt.h"

namespace orchard { FString Instruction(const garden::Game& game,int slot); }

struct FBeetCanvas
{
    using Color=orchard::Color;
    static constexpr Color Ink=0x241742, Dark=0x342356, Mauve=0x614278, Cream=0xfffbe3,
        Paper=0xffedb4, Gold=0xffc634, Lemon=0xffee78, Berry=0xe9335a, Jade=0x3ccb92,
        Aqua=0x80ecf6, Lilac=0xd2bce9, White=0xffffff, Cocoa=0x782849;
    ABeetHUD& Hud;
    ABeetPawn& Player;
    garden::Game& Run;
    UHarvestSave& Book;
    UTexture2D *Font,*Icons,*Logo,*Commands;
    float S,X,Y,Alpha=1;
    float Step,Wave;
    FBeetCanvas(ABeetHUD& widget, ABeetPawn& pawn);
    FLinearColor Tone(Color c,float alpha=1) const;
    void Box(float x,float y,float w,float h,Color c,float a=1);
    void Round(float x,float y,float w,float h,float r,Color c,float a=1);
    void Card(float x,float y,float w,float h,Color face=Dark,float r=36);
    void Image(int id,float x,float y,float size,Color tint=White,float angle=0);
    void Glyph(int id,float x,float y,float size,float opacity=1);
    void TouchHUD();
    float Width(const FString& text,float size,int face=1) const;
    void Text(const FString& text,float x,float y,float size,Color tint=Cream,float align=.5f,int face=1,
              bool outline=false,float bound=0);
    void Region(int i,float x,float y,float w,float h,int delta=0);
    void Button(int i,const FString& label,float cx,float cy,float w,float size=39);
    void BackHint();
    void Title();
    void Pause();
    void Guide();
    void Settings();
    void Journal();
    void Result();
    void Status();
    void Directions();
    void Battle();
    int FacingFrame() const;
    void Hall();
    void Play();
};
