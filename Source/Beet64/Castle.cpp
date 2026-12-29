#include "Castle.h"

namespace garden
{
const char* wingName(int wing)
{
    static constexpr const char* names[]={"Orchard","Seashell","Frost","Ember","Cloud","Twilight"};
    return names[std::clamp(wing,0,WingCount-1)];
}
const char* courseName(int course)
{
    static constexpr const char* names[]={
        "Sunwheel Farm","Honeycomb Heights","Moonglow Marsh","Crimson Ciderworks",
        "Coral Cove","Driftwood Docks","Pearlglass Grotto","Anchorfall Fort",
        "Snowcap Slopes","Clockwork Chalet","Aurora Ascent","Glacier Crown",
        "Cactus Caravan","Copper Canyon","Kilnside Crossing","Caldera Crucible",
        "Breezeflower Bluffs","Zephyr Armada","Thunderhead Circuit","Stormspire",
        "Moonbell Woods","Lantern Labyrinth","Starlight Steps","The Graft Throne",
        "Rootspire Castle"};
    return names[std::clamp(course,0,Hub)];
}

float Block::distance(V point,V* normal) const
{
    V d=point-p;
    float x=std::abs(d.x)-half.x,y=std::abs(d.y)-half.y;
    V v{std::max(0.f,x),std::max(0.f,y)};
    if (normal)
    {
        V n=v.size()>.001f?v.unit():x>y ? V{1,0}:V{0,1};
        *normal={std::copysign(n.x,d.x),std::copysign(n.y,d.y)};
    }
    return std::min(0.f,std::max(x,y))+v.size();
}

void buildCastle(Course& c)
{
    c.start={1560,0,0};
    c.name=courseName(Hub);
    // The approach rises in eight shallow steps above the orchard.
    for(int j=0;j<8;j++)
        c.plot(Ground::Floor,{GateX-8*84+42.f+j*84,0,23.f+j*12},43,665,4);
    c.plot(Ground::Floor,{(GateX+HallEnd)*.5f,0,HallHeight},(HallEnd-GateX)*.5f,GalleryEdge+48,4);
    c.item(Thing::Key,{3440,0,102});
    c.item(Thing::Sign,{2430,194,11},{},0,7);

    auto wall=[&](float x,float y,float ex,float ey,int door=-1)
    {
        c.blocks.push_back({{x,y,HallHeight+1180},{ex,ey,1410},door});
    };
    wall(HallEnd,0,62,GalleryEdge);
    for(float s:{-1.f,1.f})
    {
        wall(GateX,2490*s,63,1980);
        wall((GateX+HallEnd)*.5f,GalleryEdge*s,(HallEnd-GateX)*.5f,58);
        for(int j=1;j<3;j++) wall(WingX(0)-RoomPitch*.5f+j*RoomPitch,s*(GalleryEdge+HallHalf)*.5f,52,(GalleryEdge-HallHalf)*.5f);
        // Turrets and front steps.
        wall(GateX-192,s*903,277,267);
        wall(GateX-213,s*4030,331,352);
        wall(GateX-366,s*687,366,29);
    }
    for(int wing=0;wing<WingCount;wing++)
    {
        float s=Side(wing),x=WingX(wing), y=HallHalf*s;
        float left=wing<2?GateX:x-RoomPitch/2, right=wing>=4?HallEnd:x+RoomPitch/2;
        wall((left+x-DoorHalf)/2,y,(x-DoorHalf-left)/2,62);
        wall((right+x+DoorHalf)/2,y,(right-x-DoorHalf)/2,62);
        wall(x,y,DoorHalf,52,wing);
        c.item(Thing::Door,Door(wing),{0,-s,0},0,wing);
        for(int side:{-1,1})
        {
            wall(x+side*484,y-s*112,86,86);
            // Interior planter columns are kept away from the center aisle.
            wall(x+side*1325,s*(HallHalf-216),99,99);
        }

        const int first=wing*4;
        auto frame=[&](float px,float py,V normal,int i)
        {
            c.item(Thing::Painting,{px,py,HallHeight},normal,0,first+i);
        };
        // Left, center-left, center-right and right in the gallery's local view.
        frame(x+s*1467,3000*s,{-s,0},0);
        frame(x+s*613,4235*s,{0,-s},1);
        frame(x-s*613,4235*s,{0,-s},2);
        frame(x-s*1467,3000*s,{s,0},3);
    }
    c.item(Thing::Heart,{HallEnd-722,0,HallHeight});
}

int Game::nearbyDoor() const
{
    if(index!=Hub) return -1;
    for(int w=0;w<WingCount;w++)
    {
        V d=beet.p-Door(w);
        if(d.flat().size()<782) return w;
    }
    return -1;
}

bool Game::frameOpen(int id) const
{
    if(id<0 || id>=CourseCount) return false;
    return (keys & (1<<(id/4))) && (id%4!=3 || (wards&(1<<(id/4))));
}

void Game::stepCastle()
{
    // Open on approach, then leave the leaves retracted for this visit.
    for(int w=0;w<WingCount;w++)
    {
        V d=beet.p-Door(w);
        if((keys&(1<<w)) && (d.flat().size()<840 || doors[w]>0))
        {
            if(!doors[w]) emit(Cue::OpenDoor,Door(w),w);
            doors[w]=std::min(1.f,doors[w]+Step*1.52f);
        }
    }
    for(const Block& b:level.blocks)
    {
        if(b.door>=0 && doors[b.door]>.54f) continue;
        if(std::abs(b.p.z-beet.p.z)>b.half.z+64) continue;
        V n;
        float gap=b.distance(beet.p,&n);
        if(gap>=PlayerRadius) continue;
        beet.p+=n*(PlayerRadius-gap);
        beet.velocity=beet.velocity-n*std::min(0.f,beet.velocity.dot(n));
    }
}
}
