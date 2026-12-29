#include "BeetCanvas.h"

void FBeetCanvas::Status()
{
    const bool castle=Run.index==garden::Hub;
    for(int j=0;j<3;j++)
    {
        float beat=Run.beet.hp==1 && j==0?Wave*4:0;
        Image(Run.beet.hp>j?1:2,70+j*64,68,73+beat);
    }
    auto tally=[&](float x,int icon,const FString& value,float span)
    {
        Round(x,39,span,55,28,Ink,.82f);
        Image(icon,x+6,64,68+Player.Collect*29);
        Text(value,x+span*.58f,65,33,Cream,.5,0,true,span-55);
    };
    tally(1395,12,castle?FString::Printf(TEXT("%d/96"),Book.TotalBabies()):
        FString::Printf(TEXT("%d/4"),Run.progress.bloomCount()),163);
    if(!castle)
        tally(1199,3,FString::Printf(TEXT("%d/%d"),Run.progress.seedCount(),Run.level.seeds),157);
    else if(Run.beet.p.x<garden::GateX)
    {
        Round(1216,39,126,55,28,Ink,.83f);
        Image(3,1221,63,62,0x45dfff);
        Text(FString::Printf(TEXT("%d/8"),Book.PaintCount()),1291,65,31,Aqua,.5,0,true);
    }
    else
    {
        for(int j=0;j<6;j++)
        {
            float x=1070+j*45.f;
            Image(0,x,66,49,Ink);
            Image(0,x,66,40,Run.keys&(1<<j)?orchard::Heraldry(j):Dark);
            Image(Run.keys&(1<<j)?10:6,x,66,27,Run.keys&(1<<j)?Lemon:Lilac);
        }
    }
}

int FBeetCanvas::FacingFrame() const
{
    int id=Run.nearbyFrame();
    if(id<0) return -1;
    const auto* frame=Run.level.find(garden::Thing::Painting,id);
    const FVector to=orchard::Vec(frame->p)+orchard::Up(233)-Player.Eye;
    if((Player.View.Vector() | to.GetSafeNormal())<.58) return -1;
    return id;
}

void FBeetCanvas::Directions()
{
    using namespace garden;
    if(Run.won || Run.respawn>0) return;
    bool castle=Run.index==Hub;
    V aim=Player.Target();
    V offset=aim-Run.beet.p;
    int job=Player.BestJob();
    FString task;
    if(castle)
    {
        if(!(Run.keys&1)) task=TEXT("Collect the golden key");
        else if(Run.beet.p.x<GateX-63) task=TEXT("Enter Rootspire Castle");
        else if(FMath::Abs(Run.beet.p.y)<HallHalf+40)
            task=FString::Printf(TEXT("Find the %hs door"),wingName(Player.Destination>=0?Player.Destination/4:Book.Album().currentWing()));
        else task=TEXT("Jump into a painting");
    }
    else task=orchard::Instruction(Run,job);
    if(Player.Looking || (!Run.boss.active() && (!castle || FacingFrame()<0) && offset.size()>220))
    {
        float bearing=FMath::FindDeltaAngleDegrees(float(Player.View.Yaw),float(orchard::Vec(offset).Rotation().Yaw));
        bool finger=Player.ShowTouch();
        const float compass=finger?537.f:73.f;
        if(finger) Round(487,771,512,104,43,Ink,.65f);
        Image(0,compass,822,78,Ink);
        Image(0,compass,822,66,Dark);
        Image(11,compass,822,45,Gold,bearing);
        Text(task,compass+50,805,29,Cream,0,1,true,finger?391:490);
        if(Player.UsingPad())
        {
            Glyph(3,142,848,37);
            Text(TEXT("Hold to focus"),169,848,24,Lilac,0,1,true);
        }
        else Text(finger?TEXT("Hold Focus to aim"):TEXT("Hold F to focus"),compass+50,843,23,Lilac,0,1,true);
        if(Player.Looking)
        {
            FVector v=Hud.Project(Player.WorldArt.origin+orchard::Vec(aim)+orchard::Up(145+Wave*13));
            float x=(v.X-X)/S,y=(v.Y-Y)/S;
            if(v.Z>0 && x>23 && x<1578)
            {
                y=FMath::Clamp(y,107.f,781.f);
                Image(15,x,y+1,54,Ink);
                Image(15,x,y-3,43,Gold);
                Text(FString::Printf(TEXT("%d m"),FMath::Max(1,FMath::RoundToInt(offset.size()/100))),x,y-44,29,Cream,.5,1,true);
            }
        }
    }
}

void FBeetCanvas::Hall()
{
    using namespace garden;
    const auto album=Book.Album();
    int frame=FacingFrame(),door=Run.nearbyDoor();
    if(Run.beet.p.x<GateX-32) return;
    const bool inside=FMath::Abs(Run.beet.p.y)>HallHalf+44;
    int wing=Player.NearestWing();
    for(const auto& item:Run.level.items)
    {
        if(item.type!=Thing::Door && item.type!=Thing::Painting) continue;
        bool portal=item.type==Thing::Painting;
        if(portal!=inside) continue;
        int id=item.value;
        if(portal && id/4!=wing) continue;
        V d=Run.beet.p-item.p;
        if(d.dot(item.travel)<20 || d.size()>(portal?2880:3715)) continue;
        if((portal && id==frame) || (!portal && id==door)) continue;
        auto loc=Player.WorldArt.origin+orchard::Vec(item.p)+orchard::Up(portal?649:574);
        FVector pt=Hud.Project(loc);
        float x=(pt.X-X)/S,y=(pt.Y-Y)/S;
        if(pt.Z<=0 || x<152 || x>1448 || y<120 || y>694) continue;
        float scale=FMath::Clamp(1830.f/FMath::Max(1600.f,d.size()),.68f,1.08f);
        bool locked=portal?!Run.frameOpen(id):!(Run.keys&(1<<id));
        FString title=portal?FString::Printf(TEXT("%02d  %hs"),id+1,courseName(id)):FString::Printf(TEXT("%hs Gallery"),wingName(id));
        float w=FMath::Min(368.f,Width(title,25.f)+67)*scale;
        Round(x-w*.5,y-20*scale,w,45*scale,19*scale,Ink,.89f);
        if(locked) Image(6,x-w*.5f+23*scale,y+2,24*scale,Gold);
        Text(title,x+(locked?12:0),y,25*scale,locked?Paper:Cream,.5,1,false,w-48*scale);
    }
    if(frame>=0)
    {
        bool sealed=!Run.frameOpen(frame);
        FString label=FString::Printf(TEXT("%02d   %hs"),frame+1,courseName(frame));
        Text(label,800,146,46,Gold,.5,0,true);
        if(!sealed)
        {
            if(Player.UsingPad()) Glyph(0,495,202,48);
            Text(FString::Printf(TEXT("Jump into the painting     /     %d of 4 rescued"),Book.Get(frame).bloomCount()),800,202,28,Cream,.5,1,true,540);
        }
        else
        {
            Text(FString::Printf(TEXT("Rescue %d/6     Explore %d/3     %s"),album.rescues(wing),album.explored(wing),
                album.guardian(wing*4+1)?TEXT("Miniboss defeated"):TEXT("Defeat the miniboss")),800,204,30,Cream,.5,1,true);
        }
    }
    else if(door>=0 && !inside)
    {
        bool locked=!(Run.keys&(1<<door));
        Text(FString::Printf(TEXT("%hs Gallery"),wingName(door)),800,151,49,Gold,.5,0,true);
        if(locked)
            Text(door?FString::Printf(TEXT("Defeat %s for this key"),orchard::BossName(door*2-1)):TEXT("Pick up the key in the courtyard"),
                800,212,31,Cream,.5,1,true);
    }
}

void FBeetCanvas::Battle()
{
    using namespace garden;
    const Boss& boss=Run.boss;
    if(!boss.active()) return;
    Text(orchard::BossName(boss.id),800,63,42,Gold,.5,0,true);
    Round(586,106,428,31,15,Ink);
    for(int i=0;i<boss.full;i++)
    {
        float span=414.f/boss.full;
        Round(594+i*span,113,span-3,17,8,i<boss.health?Berry:Mauve);
    }
    bool stunned=boss.phase==Phase::Dazed;
    const TCHAR* hint=stunned?TEXT("Dash or stomp now!"):boss.phase==Phase::Aim?TEXT("Get ready to dodge!"):
        boss.phase==Phase::Shoot?TEXT("Dodge the volley"):boss.phase==Phase::Recoil?TEXT("Nice hit!"):TEXT("Jump clear!");
    if(stunned && Player.UsingPad()) Glyph(2,618,171,45);
    Text(hint,800,171,30,stunned?0x90ffad:Cream,.5,1,true);
}

void FBeetCanvas::Play()
{
    using namespace garden;
    bool castle=Run.index==Hub;
    if(Player.Intro>1.26f && castle && !Book.Gentle)
    {
        Text(TEXT("Rootspire Castle"),800,727,69,Gold,.5,0,true);
        Text(TEXT("The royal gardens"),800,802,36,Cream,.5,1,true);
        return;
    }
    Status();
    if(castle) Hall();
    else if(Run.boss.active()) Battle();
    else if(Player.Intro>.1f)
    {
        Alpha=FMath::Min(1.f,Player.Intro*1.66f);
        Text(FString::Printf(TEXT("COURSE   %02d"),Run.index+1),800,64,25,Gold,.5,1,true);
        Text(UTF8_TO_TCHAR(Run.level.name),800,122,49,Cream,.5,0,true,775);
        Alpha=1;
    }
    Directions();
    if(!Player.ShowTouch() && !Run.boss.active() && Run.race<=0)
    {
        if(Player.UsingPad())
        {
            const FString label=castle?TEXT("Castle map"):TEXT("Rescue journal");
            Glyph(4,1511-Width(label,27),833,57);
            Text(label,1550,833,27,Cream,1,1,true);
        }
        else Text(castle?TEXT("M   Castle map"):TEXT("M   Rescue journal"),1550,833,26,Cream,1,1,true);
    }
    if(Run.carrying || Run.race>0)
    {
        FString label=Run.carrying?TEXT("Parcel in hand"):FString::Printf(TEXT("%.1f s"),Run.race);
        Text(label,1555,158,36,Run.race>0 && Run.race<5?0xff8057:Gold,1,0,true);
    }
    if(Player.Shine>0 && !castle && Player.LastRescue>=0)
    {
        Alpha=FMath::Min(1.f,Player.Shine*2.6f);
        int rescue=Player.LastRescue;
        bool key=Run.index%4==3 && rescue==3 && Run.index<23;
        FString message=key?FString::Printf(TEXT("%hs key won!"),wingName(Run.index/4+1)):TEXT("Baby beet rescued!");
        Text(message,800,674,48,Gold,.5,0,true);
        Text(UTF8_TO_TCHAR(Run.level.jobs[rescue].name),800,733,34,Cream,.5,1,true);
        Alpha=1;
    }
    else
    {
        FString message;
        int prompt=-1;
        const bool pad=Player.UsingPad(),touch=Player.ShowTouch();
        if(Player.NoteTime>0) message=Player.Note;
        else
        {
            switch(Run.closestSign())
            {
            case 1:
                prompt=pad?0:-1;
                message=pad?TEXT("Hold to jump high. Tap again to double jump."):touch?TEXT("Hold Jump for height. Tap again in midair."):
                    TEXT("Hold Space to jump high. Tap it again to double jump.");
                break;
            case 2:
                prompt=pad?2:-1;
                message=pad||touch?TEXT("Dash through the bugs"):TEXT("Shift   Dash through the bugs"); break;
            case 3:
                prompt=pad?1:-1;
                message=pad||touch?TEXT("Slam down on the button in midair"):TEXT("Jump, then press C over the button"); break;
            case 4: message=TEXT("Jump again in the air to cross the moving hives"); break;
            case 5: message=TEXT("Ride a lily toward the far shore"); break;
            case 6:
                prompt=pad?0:-1;
                message=pad||touch?TEXT("Jump when you touch the wall"):TEXT("Press Space when you touch the wall"); break;
            case 7: message=TEXT("The golden key opens the Orchard Gallery"); break;
            case 8: message=TEXT("Find eight blue paint drops for a new scarf"); break;
            default: break;
            }
        }
        if(!message.IsEmpty())
        {
            const float badge=prompt>=0?55:0;
            float width=FMath::Min(touch?636.f:910.f,Width(message,31)+71+badge);
            const float y=touch?688:717;
            Round(800-width*.5,y-31,width,66,33,Ink,.89f);
            if(prompt>=0) Glyph(prompt,844-width*.5,y,48);
            Text(message,800+badge*.5f,y,31,Cream,.5,1,false,width-44-badge);
        }
    }
}
