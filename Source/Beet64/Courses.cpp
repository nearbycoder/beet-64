#include "Garden.h"
#include "Castle.h"

namespace garden
{
using G = Ground;
using T = Thing;

void Course::plot(Ground kind, V center, float halfX, float halfY, float corner, V travel, float rate, float phase)
{
    const float r = std::min(halfX, halfY);
    float depth = center.z - WaterZ + 95;
    switch (kind)
    {
        case G::Bridge: depth = 41; break;
        case G::Lily: depth = 34; break;
        case G::Lift: depth = 72; break;
        case G::Cloud: depth = 58; break;
        case G::Ice: case G::Sand: case G::Ember: case G::Gear: case G::Raft: case G::Glass: depth=95; break;
        case G::Floor: depth=362; break;
        case G::Spring: depth = 55; break;
        case G::Hive: depth = 120; break;
        default: break;
    }
    plots.push_back({center, {halfX, halfY, depth}, corner < 0 ? r : std::min(r, corner), kind, travel, rate, phase});
}

void Course::item(T type, V p, V travel, float rate, int value, float phase)
{
    if (type == T::Bloom || type == T::Switch) value = blooms++;
    if (type == T::Seed || type == T::Ink) value = seeds++;
    if (type == T::Flag) value = ++flags;
    items.push_back({type, p, value, travel, rate, phase});
}

void Course::rescue(Job kind,V p,const char* title,int amount)
{
    if(blooms>=4) return;
    jobs[blooms]={kind,p,title,amount};
    item(kind==Job::Slam?Thing::Switch:Thing::Bloom,p);
}

void Course::seed(V p, V travel, float rate, float phase) { item(T::Seed, p + V(0,0,58), travel, rate, 0, phase); }
void Course::trail(V from, V to, int count, float arc)
{
    for (int i = 0; i < count; i++)
    {
        float f = count > 1 ? float(i)/(count-1) : 0;
        seed(from + (to-from)*f + V(0,0,arc*4*f*(1-f)));
    }
}

const Item* Course::find(Thing type, int value) const
{
    for (const auto& i : items) if (i.type == type && i.value == value) return &i;
    return nullptr;
}

static void farm(Course& c)
{
    c.name = "Sunwheel Farm";
    c.start = {-150,0,0};

    // A safe run-up, a trail across the stream, then a fork in the orchard.
    c.plot(G::Meadow, {0,0,0}, 745, 720, 490);
    c.plot(G::Bridge, {914,0,7}, 225, 155, 12);
    c.plot(G::Meadow, {1690,0,12}, 585, 658, 405);
    c.trail({124,0,0}, {990,0,7}, 5);
    c.item(T::Sign, {310,182,0}, {},0,1);
    c.item(T::Crate, {346,-309,0});
    c.item(T::Crate, {411,-358,0});
    c.item(T::Bug, {1600,0,12}, {0,310,0}, 1.5f);
    c.item(T::Flag, {1940,-110,12});
    c.item(T::Sign, {1840,225,12}, {},0,2);

    // Windmill knoll. Two easy stump jumps teach the height of a full jump.
    c.plot(G::Timber, {1510,-892,111}, 211, 211);
    c.plot(G::Timber, {1780,-1320,225}, 180, 180);
    c.plot(G::Meadow, {2380,-1560,320}, 380, 453, 298);
    c.seed({1510,-895,111}); c.seed({1780,-1320,225});
    c.seed({2170,-1500,320}); c.seed({2530,-1820,320});
    c.rescue(Job::Find,{2370,-1510,320},"Up the Stump Steps");
    c.item(T::Heart, {2290,-1830,320});

    // The pink mushroom can throw the player all the way up to the picnic ledge.
    c.plot(G::Timber, {1630,892,40}, 215, 215);
    c.plot(G::Spring, {1630,892,87}, 139, 139);
    c.plot(G::Meadow, {1950,1630,506}, 405, 400, 350);
    c.seed({1630,892,180}); c.seed({1720,1140,468}); c.seed({1870,1380,506});
    c.rescue(Job::Find,{1950,1660,506},"Picnic on the Peak");
    c.item(T::Crate, {2180,1580,506});
    c.plot(G::Cloud, {2630,1120,345}, 235, 222);
    c.seed({2630,1120,345});

    // The two routes reconnect at a stone patio.
    c.plot(G::Stone, {2610,0,112}, 168, 208, 120);
    c.plot(G::Meadow, {3400,0,182}, 540, 770, 360);
    c.plot(G::Timber, {3020,-958,215}, 195, 195);
    c.seed({2610,0,112}); c.seed({3010,-950,215});
    c.item(T::Flag, {3190,0,182});
    c.item(T::Sign, {3440,-242,182}, {},0,3);
    c.rescue(Job::Slam,{3480,176,182},"The Buried Button");
    c.rescue(Job::Seeds,{310,0,0},"Sow a Dozen",12);
    c.item(T::Bug, {3730,0,182}, {0,425,0}, 1.32f);
    c.item(T::Heart, {3260,526,182});
    c.plot(G::Lift, {4240,0,222}, 210, 183, 48, {0,235,0}, 1.17f);
    c.seed({4240,0,222}, {0,235,0}, 1.17f);
    c.plot(G::Meadow, {5180,0,302}, 590, 630, 446);
    c.trail({4710,0,302}, {5120,0,302}, 3);
    c.seed({5520,-270,302});
    c.item(T::Bell, {5330,0,302});
}

static void honey(Course& c)
{
    c.name = "Honeycomb Heights";
    c.start = {-180,0,0};
    c.plot(G::Meadow, {0,0,0}, 625, 595, 380);
    c.trail({85,0,0}, {470,0,0}, 3);
    c.item(T::Sign, {300,190,0}, {},0,4);
    c.plot(G::Hive, {927,-120,82}, 225,225);
    c.plot(G::Hive, {1505,40,158}, 212,212, -1, {0,165,0}, 1.19f);
    c.seed({927,-120,82}); c.seed({1505,40,158},{0,165,0},1.19f);
    c.item(T::Bee, {1260,-35,160},{0,454,0},1.3f);

    c.plot(G::Meadow, {2260,0,218}, 440,686,350);
    c.item(T::Flag, {2080,0,218});
    c.item(T::Heart, {2390,425,218});
    c.rescue(Job::Slam,{2320,-272,218},"Press the Honeycomb");
    c.item(T::Sign, {2110,-410,218},{},0,3);
    c.seed({2320,242,218});
    c.plot(G::Hive, {2220,-1030,319}, 196,196);
    c.plot(G::Hive, {2560,-1500,415}, 172,172);
    c.plot(G::Meadow, {3230,-1660,500}, 356,414,320);
    c.rescue(Job::Find,{3240,-1670,500},"Past the Guard Bee");
    c.seed({2220,-1030,319}); c.seed({2560,-1500,415}); c.seed({3090,-1550,500});
    c.item(T::Bee,{3130,-1720,542},{200,115,0},1.6f);
    c.plot(G::Cloud,{3590,-945,432},212,183);

    // Shuttle and bouncy shortcut to the bell ridge.
    c.plot(G::Lift, {3080,0,251}, 229,185,66, {235,0,0},1.28f);
    c.seed({3080,0,251},{235,0,0},1.28f);
    c.plot(G::Meadow,{3920,0,310},437,603,270);
    c.item(T::Flag,{3730,-25,310});
    c.item(T::Spikes,{4070,-86,310});
    c.item(T::Spikes,{4070,-218,310});
    c.item(T::Bug,{4035,247,310},{231,0,0},1.62f);
    c.seed({4150,115,310});
    c.plot(G::Hive,{3790,906,352},184,184);
    c.plot(G::Spring,{3790,906,405},142,142);
    c.plot(G::Cloud,{3950,1570,880},291,280);
    c.plot(G::Hive,{4510,1750,925},170,170,-1,{65,118,0},1.32f);
    c.plot(G::Meadow,{5150,1590,1000},379,432,315);
    c.seed({3790,906,460}); c.seed({3950,1570,880});
    c.seed({4510,1750,925},{65,118,0},1.32f); c.seed({5010,1690,1000});
    c.rescue(Job::Find,{5260,1540,1000},"Cloud Nine");
    c.item(T::Heart,{5160,1810,1000});
    c.plot(G::Cloud,{5490,844,771},212,185);

    c.plot(G::Hive,{4660,-102,410},178,178);
    c.plot(G::Hive,{5160,70,506},175,175,-1,{0,174,0},1.35f,Pi);
    c.plot(G::Meadow,{6480,10,565},970,961,460);
    c.item(T::Bee,{4905,20,510},{0,360,0},1.65f);
    c.seed({4660,-102,410}); c.seed({5160,70,506},{0,174,0},1.35f,Pi);
    c.trail({5630,10,565},{6010,10,565},3);
    c.item(T::Flag,{5690,10,565});
    c.rescue(Job::Boss,{6480,10,565},"Dethrone Baron Buzzle");
    c.item(T::Bell,{7090,10,565});
}

static void marsh(Course& c)
{
    c.name = "Moonglow Marsh";
    c.start = {-145,0,0};
    c.plot(G::Meadow, {0,0,0},568,629,418);
    c.item(T::Sign,{225,-190,0},{},0,5);
    c.trail({90,0,0},{428,0,0},3);
    c.plot(G::Lily,{908,-90,45},204,204,-1,{0,216,0},1.3f);
    c.plot(G::Lily,{1510,65,80},201,201,-1,{0,210,0},1.3f,Pi);
    c.seed({908,-90,45},{0,216,0},1.3f); c.seed({1510,65,80},{0,210,0},1.3f,Pi);
    c.plot(G::Meadow,{2240,0,95},415,717,298);
    c.item(T::Flag,{2110,0,95});
    c.item(T::Bug,{2370,0,95},{0,410,0},1.42f);
    c.item(T::Heart,{2145,424,95});
    c.seed({2130,-395,95});

    // Lantern bay to the west. The bell cap is above the pools.
    c.plot(G::Timber,{2150,-1030,155},202,202);
    c.plot(G::Spring,{2150,-1030,210},130,130);
    c.plot(G::Cloud,{2470,-1700,635},226,228);
    c.plot(G::Lily,{3100,-1850,700},217,217,-1,{112,0,0},1.55f);
    c.plot(G::Meadow,{3780,-1810,814},380,402,301);
    c.rescue(Job::Slam,{3780,-1810,814},"The Moon Dial");
    c.item(T::Sign,{3860,-1580,814},{},0,3);
    c.seed({2150,-1030,260}); c.seed({2470,-1700,635});
    c.seed({3100,-1850,700},{112,0,0},1.55f); c.seed({3660,-1910,814});
    c.plot(G::Cloud,{3940,-1080,540},218,201);
    c.seed({3940,-1080,540});

    // A zig-zag of rafts around the east side. Luminous pads carry the seeds.
    c.plot(G::Lily,{2210,1130,182},191,191);
    c.plot(G::Lift,{2655,1560,250},190,188,62,{98,-130,0},1.38f);
    c.plot(G::Timber,{3205,1870,344},154,154);
    c.plot(G::Meadow,{3840,1710,408},386,390,338);
    c.rescue(Job::Find,{3840,1710,408},"Across Lantern Bay");
    c.item(T::Bee,{3700,1630,485},{222,0,0},1.94f);
    c.item(T::Heart,{3990,1930,408});
    c.seed({2210,1130,182}); c.seed({2655,1560,250},{98,-130,0},1.38f);
    c.seed({3205,1870,344}); c.seed({3660,1710,408});
    c.plot(G::Lily,{4060,1010,319},225,225);
    c.seed({4060,1010,319});

    c.plot(G::Lift,{3080,0,139},219,167,40,{250,0,0},1.18f);
    c.seed({3080,0,139},{250,0,0},1.18f);
    c.plot(G::Meadow,{3950,0,210},457,562,322);
    c.item(T::Flag,{3810,-42,210});
    c.item(T::Spikes,{4230,30,210}); c.item(T::Spikes,{4230,168,210});
    c.item(T::Heart,{3810,-328,210});
    c.seed({4200,-215,210});

    c.plot(G::Lily,{4690,-215,296},171,171,-1,{0,143,0},1.42f);
    c.plot(G::Timber,{5210,20,368},186,186);
    c.plot(G::Spring,{5210,20,421},137,137);
    c.plot(G::Cloud,{5820,160,897},261,253);
    c.plot(G::Meadow,{6680,0,970},563,640,470);
    c.item(T::Bee,{5730,160,965},{0,341,0},1.87f);
    c.rescue(Job::Find,{6330,0,970},"Beyond the Last Lily");
    c.rescue(Job::Lights,{240,214,0},"Three Lost Fireflies",3);
    c.item(T::Lamp,{247,240,0}); c.item(T::Lamp,{2230,419,95}); c.item(T::Lamp,{3720,-274,210});
    c.seed({4690,-215,296},{0,143,0},1.42f);
    c.seed({5210,20,500}); c.seed({5820,160,897});
    c.trail({6500,0,970},{6830,0,970},3);
    c.item(T::Bell,{6980,0,970});
}

static void gallery(Course& c)
{
    c.plot(G::Meadow,{540,0,0},1680,1720,743);
    c.item(T::Sign,{-766,378,0},{},0,8);
    // The paint trail loops around the canvases and across both outer banks.
    c.plot(G::Meadow,{546,-2225,14},1530,694,553);
    c.plot(G::Meadow,{515,2225,12},1505,694,552);
    c.plot(G::Meadow,{2930,0,11},1069,2074,553);
    c.plot(G::Meadow,{2740,-2370,135},780,795,550);
    c.plot(G::Meadow,{2810,2380,174},917,807,581);
    c.plot(G::Meadow,{-1740,0,13},725,1410,571);
    c.plot(G::Bridge,{-1420,-1586,20},182,495,21);
    c.plot(G::Bridge,{-1390,1586,19},184,495,21);
    c.plot(G::Meadow,{-1260,-2260,17},620,535,442);
    c.plot(G::Meadow,{-1240,2260,15},610,535,432);
    c.item(T::Ink,{-1470,-2280,93});
    c.item(T::Ink,{-1560,2400,90});
    // West of the orchard, ascending stumps curl up to a cloud lookout.
    c.plot(G::Timber,{-2130,330,135},172,172);
    c.plot(G::Timber,{-2110,-127,275},169,169);
    c.plot(G::Timber,{-2000,-638,382},165,165);
    c.plot(G::Cloud,{-1650,-960,541},256,228);
    c.item(T::Ink,{-1650,-960,616});
    // A cut through the two mural walls, open at both ends. The facing
    // surfaces are 350 cm apart so a kick can reach the other before its apex.
    c.plot(G::Wall,{177,-2610,689},507,220,24);
    c.plot(G::Wall,{177,-1820,689},507,220,24);
    c.item(T::Sign,{802,-2460,14},{},0,6);
    c.item(T::Ink,{188,-2592,767});
    c.item(T::Ink,{188,-1806,767});
    c.plot(G::Hive,{2530,-2280,273},237,237);
    c.plot(G::Hive,{3060,-2480,440},219,219);
    c.plot(G::Hive,{3310,-1970,584},177,177);
    c.item(T::Ink,{3310,-1970,660});
    c.plot(G::Spring,{2580,2280,224},142,142);
    c.plot(G::Cloud,{3150,2610,673},287,244);
    c.item(T::Ink,{3150,2610,749});
    c.plot(G::Timber,{-302,2414,147},186,186);
    c.plot(G::Spring,{-302,2414,197},127,127);
    c.plot(G::Lily,{355,2530,609},225,225,-1,{0,124,0},1.21f);
    c.item(T::Ink,{355,2530,685},{0,124,0},1.21f);
    for(int s:{-1,1}) c.plot(G::Stone,{3020,985.f*s,76},234,234);
    buildCastle(c);
}

Course makeCourse(int course)
{
    Course c;
    if (course == Hub) gallery(c);
    else if (course == 1) honey(c);
    else if (course == 2) marsh(c);
    else if(course>=12) summitCourse(c,course);
    else if(course>=3) tideCourse(c,course);
    else farm(c);
    return c;
}
}
