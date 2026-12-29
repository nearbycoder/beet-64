#include "BeetCanvas.h"

namespace orchard
{
FString Instruction(const garden::Game& game,int slot)
{
    using J=garden::Job;
    if(slot<0 || slot>=game.level.blooms) return TEXT("Find the harvest bell");
    if(game.goalMet(slot)) return TEXT("Rescued");
    auto& m=game.level.jobs[slot];
    FString verb;
    switch(m.kind)
    {
    case J::Find: return TEXT("Reach the waiting baby");
    case J::Slam: return TEXT("Ground slam the red switch");
    case J::Seeds: verb=TEXT("Gather seeds"); break;
    case J::Crates: verb=TEXT("Break crates"); break;
    case J::Hunt: verb=TEXT("Defeat bugs"); break;
    case J::Rings: verb=TEXT("Jump through hoops"); break;
    case J::Lights: verb=TEXT("Touch lanterns"); break;
    case J::Plates: verb=TEXT("Ground slam blue plates"); break;
    case J::Dash: verb=TEXT("Dash through targets"); break;
    case J::Race: return game.race>0 ? TEXT("Reach the baby in time") :
        FString::Printf(TEXT("Start the %d second race"),m.amount);
    case J::Parcel: return game.carrying?TEXT("Deliver without getting hit"):TEXT("Pick up the parcel");
    case J::Boss: return FString::Printf(TEXT("Defeat %s"),BossName(game.index/2));
    }
    return FString::Printf(TEXT("%s    %d / %d"),*verb,game.counts[slot],m.amount);
}
}

void FBeetCanvas::Journal()
{
    using namespace garden;
    bool castle=Run.index==Hub;
    Card(208,58,1184,781);
    Text(castle?TEXT("Castle map"):TEXT("Rescue journal"),800,138,65,Gold,.5,0,true);
    const auto album=Book.Album();
    if(castle)
    {
        Text(TEXT("Select an unlocked gallery to travel to its door."),800,218,32,Paper);
        int wing=Player.Choice;
        for(int j=0;j<WingCount;j++)
        {
            float y=304+j*74;
            bool active=j==wing,locked=!(Run.keys&(1<<j));
            Round(266,y-29,419,61,23,active?Gold:Ink);
            Image(0,309,y+1,41,orchard::Heraldry(j));
            if(locked) Image(6,309,y,27);
            else if(album.guardian(j*4+3)) Image(10,309,y+1,28);
            else Text(FString::FromInt(j+1),309,y,23,White,.5,0);
            Text(UTF8_TO_TCHAR(wingName(j)),355,y,34,active?Ink:Cream,0);
            if(active) Image(7,650,y+2,28,Ink);
            Region(j,266,y-29,419,61);
        }
        Round(717,274,605,429,25,Ink);
        for(int j=0;j<4;j++)
        {
            float y=324+j*74;
            int id=4*wing+j;
            auto data=Book.Get(id);
            Image(!Run.frameOpen(id)?6:data.cleared?14:12,762,y,37);
            Text(UTF8_TO_TCHAR(courseName(id)),798,y,29,Cream,0,1,false,377);
            Text(FString::Printf(TEXT("%d / 4"),data.bloomCount()),1289,y,29,Gold,1);
        }
        bool locked=!(Run.keys&(1<<wing));
        FString note;
        if(locked) note=wing?FString::Printf(TEXT("Defeat %s for the key"),orchard::BossName(wing*2-1)):TEXT("Find the key on the garden path");
        else if(album.guardian(wing*4+3)) note=TEXT("Gallery guardian defeated");
        else if(Run.wards&(1<<wing)) note=TEXT("Boss painting open");
        else note=FString::Printf(TEXT("Babies   %d/6       Levels   %d/3       %s"),album.rescues(wing),album.explored(wing),album.guardian(wing*4+1)?TEXT("Mini won"):TEXT("Beat miniboss"));
        Text(note,1020,646,27,Aqua,.5,1,false,554);
        Text(FString::Printf(TEXT("%d / 96 babies       %d / 534 seeds       %d / 8 paint drops"),Book.TotalBabies(),Book.TotalSeeds(),Book.PaintCount()),800,767,32,Cream);
    }
    else
    {
        Text(UTF8_TO_TCHAR(Run.level.name),800,214,39,Cream);
        for(int j=0;j<4;j++)
        {
            float y=315+j*96;
            bool focus=Player.Choice==j;
            Round(276,y-38,1048,82,25,focus?Gold:Ink);
            Image(12,342,y,53,Run.goalMet(j)?White:0xbb9cbf);
            if(Run.goalMet(j)) Image(10,371,y+14,32,Jade);
            Text(UTF8_TO_TCHAR(Run.level.jobs[j].name),396,y,32,focus?Ink:Cream,0,1,false,470);
            Text(orchard::Instruction(Run,j),1277,y,27,focus?Cocoa:Aqua,1,1,false,405);
            Region(j,276,y-38,1048,82);
        }
        Button(4,TEXT("Auto focus"),800,698,421,34);
        if(Player.UsingPad())
        {
            Glyph(3,497,775,46);
            Text(TEXT("Hold after selecting a rescue to face it."),540,774,28,Paper,0);
        }
        else Text(Player.UsingTouch()?TEXT("Choose a rescue, then hold Focus to face it."):
            TEXT("Select a rescue, then hold F to look toward it."),800,774,28,Paper);
    }
    BackHint();
}
