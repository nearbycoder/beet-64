#include "BeetCanvas.h"
#include "Engine/Texture2D.h"

void FBeetCanvas::Title()
{
    float hop=FMath::Sin(Player.Clock*2.3f)*6;
    const float w=762,h=w*830/1440;
    Hud.DrawTexture(Logo,X+54*S,Y+(46+hop)*S,w*S,h*S,0,0,1,1);
    for(int j=0;j<4;j++)
    {
        float sparkle=FMath::Max(0.f,FMath::Sin(3*Player.Clock+j*1.84f));
        float u[]={170,529,612,755},v[]={191,102,326,278};
        Image(8,u[j],v[j]+hop,41*sparkle,Cream);
    }
    Button(0,Book.BrassKey||Book.Paint?TEXT("Continue"):TEXT("Start game"),401,540,439,47);
    Button(1,TEXT("How to play"),401,631,420,43);
    Button(2,TEXT("Options"),401,713,420,43);
    Button(3,TEXT("Quit"),401,795,420,43);
    if(Player.UsingPad())
    {
        Round(1155,801,397,68,33,Ink,.76f);
        Glyph(9,1203,834,48);
        Text(TEXT("Move"),1240,834,28,Cream,0);
        Glyph(0,1379,834,49);
        Text(TEXT("Select"),1417,834,28,Cream,0);
    }
    else Text(Player.UsingTouch()?TEXT("Tap an option to select"):TEXT("W / S   Move       Enter   Select"),
        1546,849,26,Cream,1,1,true);
}

void FBeetCanvas::BackHint()
{
    if(Player.UsingPad())
    {
        Glyph(1,1400,838,52);
        Text(TEXT("Back"),1440,838,31,White,0,1,true);
    }
    else
    {
        Round(1357,790,211,83,36,Ink,.85f);
        if(Player.UsingTouch()) Image(7,1401,831,36,Gold,180);
        Text(Player.UsingTouch()?TEXT("Back"):TEXT("Esc   Back"),Player.UsingTouch()?1482:1463,830,32,Cream);
    }
    Region(-2,1344,778,243,109);
}

void FBeetCanvas::Pause()
{
    bool castle=Run.index==garden::Hub;
    Card(455,80,690,740);
    Text(TEXT("Paused"),800,166,78,Gold,.5,0,true);
    Text(UTF8_TO_TCHAR(Run.level.name),800,242,36,Cream);
    const TCHAR* labels[]={TEXT("Resume"),TEXT("How to play"),castle?TEXT("Castle entrance"):TEXT("Last checkpoint"),
        castle?TEXT("Castle map"):TEXT("Return to castle"),TEXT("Options"),TEXT("Title screen")};
    for(int j=0;j<6;j++) Button(j,labels[j],800,332+j*80,521,38);
    BackHint();
}

void FBeetCanvas::Guide()
{
    Card(146,54,1308,777);
    Text(TEXT("How to play"),800,133,68,Gold,.5,0,true);
    Text(TEXT("Jump into paintings to rescue baby beets."),488,210,31,Cream,.5,1,false,573);
    if(Player.UsingPad())
    {
        Glyph(9,919,210,42);
        Text(TEXT("Up or down to zoom"),957,210,31,Aqua,0);
    }
    else Text(Player.UsingTouch()?TEXT("Pinch on open space to zoom"):TEXT("Use the mouse wheel to zoom"),1107,210,31,Aqua);
    struct Lesson { const TCHAR* key; int pad,touch; const TCHAR* note; const TCHAR* label; };
    const Lesson lessons[]={
        {TEXT("W A S D"),6,20,TEXT("Left stick"),TEXT("Run")},
        {TEXT("Mouse / arrows"),7,-1,TEXT("Swipe"),TEXT("Look around")},
        {TEXT("Space"),0,12,TEXT("Hold"),TEXT("Jump   /   hold for height")},
        {TEXT("Space in air"),0,12,TEXT("In air"),TEXT("Double jump")},
        {TEXT("Space at a wall"),0,12,TEXT("At a wall"),TEXT("Kick off the wall")},
        {TEXT("Shift / left click"),2,13,TEXT("Dash"),TEXT("Dash into foes or crates")},
        {TEXT("C / right click"),1,14,TEXT("Slam"),TEXT("Slam down in midair")},
        {TEXT("Hold F"),3,15,TEXT("Hold"),TEXT("Face your objective")},
        {TEXT("M"),4,17,TEXT("Map"),TEXT("Map or rescue journal")},
        {TEXT("R"),8,16,TEXT("Center"),TEXT("Recenter camera")},
        {TEXT("Tab"),10,18,TEXT("How to play"),TEXT("Open this guide")},
        {TEXT("Esc / P"),11,18,TEXT("Pause"),TEXT("Pause and save")}
    };
    for(int j=0;j<12;j++)
    {
        const Lesson& lesson=lessons[j];
        float x=207+(j/6)*616,y=292+(j%6)*59;
        Round(x,y-21,219,46,15,Ink);
        if(Player.UsingPad())
        {
            if(j==2 || j==5 || j==7)
            {
                Glyph(lesson.pad,x+63,y,45);
                Text(TEXT("or"),x+106,y,22,Cream);
                Glyph(j==2?5:j==5?24:23,x+154,y,52);
            }
            else
            {
                bool note=j==3||j==4;
                Glyph(lesson.pad,x+(note?52:109),y,46);
                if(note) Text(lesson.note,x+137,y,25,Aqua,.5,1,false,117);
            }
        }
        else if(Player.UsingTouch())
        {
            if(lesson.touch>=0) Glyph(lesson.touch,x+41,y,46);
            Text(lesson.note,x+(lesson.touch<0?109:137),y,25,Aqua,.5,1,false,143);
        }
        else Text(lesson.key,x+109,y,26,Aqua,.5,1,false,196);
        const TCHAR* label=lesson.label;
        if(Player.UsingPad() && j==7) label=TEXT("Hold to face your objective");
        if(Player.UsingPad() && j==9) label=TEXT("Click to recenter camera");
        if(Player.UsingTouch() && j==1) label=TEXT("Look, even while holding Jump");
        Text(label,x+237,y,28,Cream,0,1,false,350);
    }
    Text(TEXT("Rescue two babies to ring a bell. In guardian levels, defeat the guardian too."),800,657,28,Paper,.5,1,false,1130);
    Text(TEXT("Dodge while they attack. Dash or stomp when the stars appear."),800,699,28,Paper);
    Button(0,TEXT("Got it"),800,762,279,34);
    BackHint();
}

void FBeetCanvas::Settings()
{
    if(Player.Page==EPage::Confirm)
    {
        Card(379,202,842,493);
        Text(TEXT("Erase all progress?"),800,296,53,Gold,.5,0,true,753);
        Text(TEXT("Babies, keys, seeds and checkpoints will be lost."),800,393,31,Cream);
        Button(0,TEXT("Keep playing"),800,500,450,39);
        Button(1,TEXT("Erase save"),800,595,450,39);
        BackHint(); return;
    }
    const bool tuning=Player.Page==EPage::Tuning;
    const int count=Player.RowCount()-(tuning?1:2);
    Card(343,57,914,791);
    Text(tuning?TEXT("Camera & controls"):TEXT("Options"),800,134,66,Gold,.5,0,true,815);
    const TCHAR* labels[]={TEXT("Music"),TEXT("Sound effects"),TEXT("Camera & controls"),
        TEXT("Reduced motion"),TEXT("Graphics"),TEXT("Touch controls"),TEXT("Golden beet")};
    const TCHAR* controls[]={TEXT("Mouse speed"),TEXT("Stick speed"),TEXT("Swipe speed"),
        TEXT("Invert look"),TEXT("Stick dead zone"),TEXT("Vibration")};
    const TCHAR* grades[]={TEXT("Light"),TEXT("Balanced"),TEXT("High")};
    const TCHAR* zones[]={TEXT("Small"),TEXT("Standard"),TEXT("Wide")};
    const TCHAR* rumble[]={TEXT("Off"),TEXT("Light"),TEXT("Full")};
    const int speeds[]={Book.Sense,Book.PadSense,Book.SwipeSense};
    for(int j=0;j<count;j++)
    {
        const float y=217+j*(count==7?63.f:72.f);
        const bool focus=Player.Choice==j;
        Round(417,y-26,766,55,17,focus?Gold:Ink);
        const Color text=focus?Ink:Cream;
        Text(tuning?controls[j]:labels[j],450,y,32,text,0);
        if(!tuning && j==2)
        {
            if(Player.UsingPad()) Glyph(0,1092,y,45);
            Image(7,1133,y,27,focus?Cocoa:Lilac);
            Region(j,417,y-27,766,55);
            continue;
        }
        if(j<(tuning?3:2))
        {
            const int value=tuning?speeds[j]:j==0?Book.Music:Book.Effects;
            for(int k=0;k<10;k++)
                Round(824+k*26,y-9,21,22,5,k>=value?(focus?0xdc9826:0x503869):focus?Ink:Jade);
        }
        else
        {
            auto toggle=[](bool on) { return on?TEXT("On"):TEXT("Off"); };
            const TCHAR* option=tuning?
                (j==3?toggle(Book.Invert):j==4?zones[Book.StickZone]:rumble[Book.Vibration]):
                (j==3?toggle(Book.Gentle):j==4?grades[Book.Quality]:
                j==5?(Book.TouchOverlay?TEXT("Show"):TEXT("Auto")):toggle(Book.Crown));
            Text(option,955,y,32,text);
        }
        for(int k=0;k<2;k++) Image(7,781+352*k,y,25,focus?Cocoa:Lilac,k==0?180:0);
        Region(j,417,y-27,537,55,-1); Region(j,954,y-27,229,55,1);
    }
    if(tuning)
    {
        const TCHAR* help[]={TEXT("Adjust how fast the mouse turns the camera."),
            TEXT("Adjust the speed of the right stick."),
            TEXT("Adjust camera swipes, including drags on Jump."),
            TEXT("Reverse vertical camera movement on all devices."),
            TEXT("Try Wide if Beet walks or looks around on his own."),
            TEXT("Feel wall kicks, dashes and hits on a compatible pad."),
            TEXT("Your settings are saved automatically.")};
        Text(help[Player.Choice],800,675,28,Aqua,.5,1,false,776);
        Button(count,TEXT("Done"),800,762,369,37);
    }
    else
    {
        Button(count,TEXT("Erase progress"),800,683,481,32);
        Button(count+1,TEXT("Done"),800,762,369,37);
    }
    BackHint();
}

void FBeetCanvas::Result()
{
    bool final=Run.index==23;
    bool key=Run.index%4==3 && !final;
    Text(final?TEXT("Rootspire saved!"):TEXT("Harvest complete!"),800,113,84,Gold,.5,0,true,1300);
    Text(UTF8_TO_TCHAR(Run.level.name),800,193,44,Cream,.5,0,true);
    Card(415,553,770,301);
    Image(12,556,608,58); Image(3,856,608,54);
    Text(FString::Printf(TEXT("%d / 4"),Run.progress.bloomCount()),664,606,43,Cream,.5,0);
    Text(FString::Printf(TEXT("%d / %d"),Run.progress.seedCount(),Run.level.seeds),986,606,43,Cream,.5,0);
    if(key || final)
    {
        FString prize=final?FString::Printf(TEXT("%d of 96 babies are home"),Book.TotalBabies()):
            FString::Printf(TEXT("%hs Gallery unlocked"),garden::wingName(Run.index/4+1));
        Text(prize,800,521,33,Gold,.5,0,true);
    }
    const TCHAR* labels[]={TEXT("Back to castle"),TEXT("Play again"),TEXT("Title screen")};
    for(int i=0;i<3;i++) Button(i,labels[i],800,674+65*i,471,34);
}
