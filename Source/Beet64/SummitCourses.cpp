#include "Garden.h"

namespace garden
{
namespace summit_layouts
{
using G = Ground;
using T = Thing;

// A seed on a moving foothold is also a marker for its exact landing point.
static void seedPad(Course& c, G kind, V p, float radius, V travel = {}, float rate = 0, float phase = 0)
{
    c.plot(kind, p, radius, radius, -1, travel, rate, phase);
    c.seed(p, travel, rate, phase);
}

static void ringPad(Course& c, G kind, V ground, float radius)
{
    c.plot(kind, ground, radius, radius);
    c.item(T::Ring, ground + V(0,0,115));
}

static void arena(Course& c, V center, float halfX, float halfY)
{
    c.plot(G::Meadow, center, halfX, halfY, 575);
    c.item(T::Flag, center + V(200-halfX,0));
    c.item(T::Heart, center + V(-280,halfY-210));
    c.item(T::Bell, center + V(600,0));
}

static void cactusCaravan(Course& c)
{
    c.name = "Cactus Caravan";
    c.plot(G::Meadow, {0,0,0}, 660,600,425);
    c.item(T::Parcel, {100,0,0});
    c.item(T::Crate, {210,342,0});
    c.trail({275,0,0}, {565,0,0}, 3);
    seedPad(c, G::Sand, {995,0,60}, 225);
    seedPad(c, G::Sand, {1540,-115,125}, 203, {0,130},1.18f);
    c.plot(G::Meadow, {2410,-100,175}, 545,690,365);
    c.item(T::Flag, {2170,-100,175});
    c.item(T::Crate, {2540,290,175});
    c.item(T::Heart, {2260,-487,175});
    c.seed({2720,-220,175});

    // The straight wagon road is safe for a courier carrying a fragile parcel.
    seedPad(c, G::Sand, {3210,-345,235}, 226);
    seedPad(c, G::Timber, {3720,-475,285}, 209);
    seedPad(c, G::Raft, {4235,-350,302}, 210, {0,110},1.45f);
    c.plot(G::Meadow, {5030,-230,328}, 484,600,313);
    c.item(T::Flag, {5110,60,328});
    c.seed({5280,-170,328});
    c.item(T::Spikes, {5290,-545,328});
    c.rescue(Job::Parcel, {4810,-235,328}, "Express to Dusty Wells");

    // Curl back around the first well, then ride the ridge down to the road.
    seedPad(c, G::Stone, {1810,-1000,295}, 207);
    seedPad(c, G::Stone, {1610,-1520,440}, 192);
    seedPad(c, G::Stone, {1950,-1975,595}, 180);
    c.plot(G::Meadow, {2640,-2230,735}, 363,382,285);
    c.item(T::Crate, {2780,-2030,735});
    c.seed({2840,-2330,735});
    c.rescue(Job::Slam, {2530,-2290,735}, "Prickly Pear Press");
    seedPad(c, G::Sand, {3335,-2060,600}, 212);
    c.plot(G::Stone, {3770,-1625,433}, 212,212);
    seedPad(c, G::Stone, {3870,-1130,332}, 180);

    // A second caravan takes the low, rolling route around the other bank.
    seedPad(c, G::Raft, {3000,783,220}, 222, {95,0},1.31f);
    seedPad(c, G::Raft, {3390,1250,265}, 191);
    c.plot(G::Meadow, {4010,1555,300}, 398,385,268);
    c.item(T::Crate, {4070,1730,300});
    c.item(T::Bug, {4010,1440,300}, {253,0},1.6f);
    c.item(T::Heart, {3810,1680,300});
    seedPad(c, G::Sand, {4730,1460,358}, 215);
    seedPad(c, G::Sand, {5090,935,382}, 210);

    seedPad(c, G::Gear, {5810,-145,418}, 221);
    seedPad(c, G::Sand, {6300,140,534}, 207, {0,110},1.43f,Pi);
    seedPad(c, G::Stone, {6810,330,642}, 208);
    c.plot(G::Meadow, {7640,350,740}, 534,535,350);
    c.item(T::Crate, {7530,620,740});
    c.item(T::Bee, {7650,110,740}, {235,0},1.47f);
    c.trail({7280,350,740}, {7510,350,740}, 2);
    c.item(T::Bell, {7830,350,740});
    c.rescue(Job::Crates, {2540,290,175}, "Rattle the Wagons", 5);
    c.rescue(Job::Seeds, {3210,-345,235}, "Gold in the Saddle", 14);
}

static void copperCanyon(Course& c)
{
    c.name = "Copper Canyon";
    c.plot(G::Meadow, {0,0,0}, 690,574,405);
    c.trail({140,0,0}, {600,0,0}, 3);
    c.item(T::Bug, {395,-245,0}, {160,0},1.35f);
    c.plot(G::Bridge, {995,0,9}, 326,160,15);
    c.seed({995,0,9});

    // Open-ended slot canyon. The through road stays level under both rims.
    c.plot(G::Meadow, {2280,0,20}, 1010,936,390);
    c.item(T::Flag, {1530,0,20});
    c.plot(G::Wall, {2250,-386,688}, 545,221,24);
    c.plot(G::Wall, {2250,386,688}, 545,221,24);
    c.trail({1910,0,20}, {2630,0,20}, 3);
    c.seed({2420,-396,688});
    c.seed({2370,396,688});
    c.item(T::Plate, {2040,-380,688});
    c.item(T::Bug, {3020,-20,20}, {0,315},1.36f);
    c.item(T::Heart, {1530,470,20});

    // The bunkhouse is above the mine road. The winding ore track is a
    // second way up for players who reach the far end before climbing.
    seedPad(c, G::Gear, {2060,998,763}, 182);
    c.plot(G::Meadow, {1710,1530,823}, 367,364,285);
    c.seed({1870,1620,823});
    c.rescue(Job::Find, {1600,1540,823}, "Above the Switchbacks");
    seedPad(c, G::Gear, {2540,1680,733}, 221);
    c.plot(G::Timber, {3090,1530,600}, 213,213);
    seedPad(c, G::Gear, {3490,1100,468}, 211);
    c.plot(G::Stone, {3650,530,330}, 211,211);
    seedPad(c, G::Stone, {3600,0,160}, 224);
    seedPad(c, G::Gear, {4050,-290,290}, 213);

    // The opposite rim cuts straight to the turntable.
    seedPad(c, G::Gear, {2650,-1130,730}, 198);
    c.plot(G::Timber, {3140,-1470,606}, 205,205);
    seedPad(c, G::Gear, {3700,-1510,525}, 214);
    c.plot(G::Meadow, {4590,-1130,426}, 500,645,320);
    c.item(T::Flag, {4390,-790,426});
    c.item(T::Plate, {4330,-1360,426});
    c.item(T::Bug, {4770,-1100,426}, {0,330},1.5f);
    c.item(T::Heart, {4560,-685,426});

    // A rocking ore bucket carries the player out to the last rivet.
    seedPad(c, G::Stone, {4270,-2130,534}, 206);
    seedPad(c, G::Gear, {4360,-2670,643}, 209, {115,0},1.32f);
    c.plot(G::Meadow, {5070,-2910,758}, 355,380,275);
    c.item(T::Plate, {5010,-3050,758});
    c.item(T::Bee, {5100,-2780,758}, {175,0},1.38f);
    seedPad(c, G::Timber, {5490,-2280,780}, 188);
    seedPad(c, G::Gear, {5365,-1190,557}, 224);
    seedPad(c, G::Gear, {5810,-1620,675}, 224);
    c.rescue(Job::Plates, {2040,-380,688}, "Strike Three Rivets", 3);
    c.rescue(Job::Hunt, {3020,-20,20}, "Outlaw Roundup", 4);

    const V pit{7170,-1570,796};
    arena(c, pit, 1050,990);
    c.rescue(Job::Boss, pit, "Claw and Order");
}

static void kilnsideCrossing(Course& c)
{
    c.name = "Kilnside Crossing";
    c.plot(G::Meadow, {0,0,0}, 690,617,400);
    c.item(T::StartGate, {120,0,0});
    c.item(T::Target, {340,265,0});
    c.trail({290,0,0}, {565,0,0}, 3);
    ringPad(c, G::Stone, {1020,15,130}, 232);
    ringPad(c, G::Ember, {1530,-280,235}, 209);
    seedPad(c, G::Gear, {1550,310,115}, 215);
    c.plot(G::Meadow, {2350,0,225}, 518,686,340);
    c.item(T::Flag, {2120,0,225});
    c.item(T::Target, {2470,375,225});
    c.item(T::Heart, {2370,-415,225});

    // A short, hot line through the hoops and a wider freight line below it.
    ringPad(c, G::Ember, {3210,-450,312}, 224);
    ringPad(c, G::Ember, {3750,-690,400}, 203);
    ringPad(c, G::Ember, {4290,-670,485}, 194);
    ringPad(c, G::Ember, {4850,-470,610}, 217);
    c.rescue(Job::Rings, {3210,-450,312}, "Through the Kiln", 6);
    seedPad(c, G::Raft, {3210,500,242}, 233);
    c.plot(G::Lift, {3720,805,285}, 233,190,48, {0,135},1.52f);
    c.seed({3720,805,285}, {0,135},1.52f);
    seedPad(c, G::Gear, {4250,955,394}, 209);
    seedPad(c, G::Ember, {4780,720,462}, 210);
    c.plot(G::Meadow, {5540,205,565}, 505,835,350);
    c.item(T::Flag, {5340,170,565});
    c.item(T::Target, {5650,460,565});
    c.item(T::Spikes, {5860,-135,565});
    c.item(T::Bug, {5560,-350,565}, {242,0},1.4f);
    c.seed({5620,820,565});

    // A vent beside the second kiln sends the player back over the fork.
    c.plot(G::Stone, {3630,-1260,500}, 205,205);
    c.plot(G::Spring, {3630,-1260,555}, 145,145);
    c.seed({3630,-1260,605});
    seedPad(c, G::Cloud, {3370,-1890,1015}, 260);
    seedPad(c, G::Stone, {2860,-2250,1155}, 225);
    c.plot(G::Meadow, {2190,-2190,1295}, 390,417,301);
    c.item(T::Bee, {2250,-2340,1295}, {198,0},1.56f);
    c.rescue(Job::Find, {2070,-2060,1295}, "Chimney Sweep");
    seedPad(c, G::Gear, {1880,-1470,945}, 213);
    seedPad(c, G::Stone, {2240,-997,583}, 190);

    // The race swings around the outside of the stack. Two turning wheels
    // beyond the finish lead up to the bell.
    seedPad(c, G::Gear, {5790,1360,684}, 213);
    seedPad(c, G::Gear, {6310,1640,767}, 205);
    c.plot(G::Meadow, {7050,1620,822}, 430,420,300);
    c.item(T::Flag, {7010,1870,822});
    c.item(T::Target, {7180,1450,822});
    c.item(T::Heart, {7260,1720,822});
    c.rescue(Job::Race, {6830,1620,822}, "The Potter's Hurry", 35);
    c.rescue(Job::Dash, {340,265,0}, "Bust the Glaze", 4);
    seedPad(c, G::Gear, {7620,1060,932}, 213);
    seedPad(c, G::Gear, {7840,510,1060}, 199);
    c.plot(G::Meadow, {8100,-215,1195}, 492,471,381);
    c.trail({8050,70,1195}, {8110,-140,1195}, 2);
    c.item(T::Bell, {8200,-365,1195});
}

static void calderaCrucible(Course& c)
{
    c.name = "Caldera Crucible";
    c.plot(G::Meadow, {0,0,0}, 620,590,377);
    c.trail({115,0,0}, {510,0,0}, 3);
    c.item(T::Crate, {320,-270,0});
    seedPad(c, G::Ember, {950,0,100}, 217);
    seedPad(c, G::Gear, {1470,-35,210}, 208);
    c.plot(G::Meadow, {2200,0,318}, 420,655,315);
    c.item(T::Flag, {2050,0,318});
    c.item(T::Heart, {2250,-390,318});

    // The plugged vent stands in the middle of the crater. Three approaches
    // meet on its cap, with a fast downhill line to the far lip.
    c.plot(G::Stone, {2900,0,428}, 210,210);
    c.plot(G::Spring, {2900,0,483}, 143,143);
    c.seed({2900,0,538});
    c.plot(G::Stone, {3750,0,970}, 466,466);
    c.seed({3490,0,970});
    c.rescue(Job::Slam, {3830,0,970}, "Cap the Volcano");
    seedPad(c, G::Ember, {4490,0,790}, 222);
    seedPad(c, G::Gear, {3800,-1020,840}, 242);
    seedPad(c, G::Gear, {3800,998,804}, 242);

    // The broken rim has two pockets of solid ground among drifting coals.
    seedPad(c, G::Ember, {2200,-1010,405}, 204);
    c.plot(G::Meadow, {2650,-1630,512}, 386,350,246);
    c.item(T::Crate, {2470,-1760,512});
    c.item(T::Lamp, {2760,-1510,512});
    c.item(T::Bug, {2740,-1790,512}, {123,0},1.62f);
    seedPad(c, G::Ember, {3300,-1880,622}, 209, {0,105},1.46f);
    seedPad(c, G::Ember, {3850,-2050,685}, 194);
    c.plot(G::Meadow, {4550,-2030,790}, 398,416,284);
    c.item(T::Lamp, {4640,-2150,790});
    c.item(T::Heart, {4350,-1960,790});
    seedPad(c, G::Gear, {4900,-1350,716}, 220);
    c.plot(G::Stone, {5200,-875,642}, 189,189);

    // The other side has an intact catwalk between the two furnaces.
    seedPad(c, G::Stone, {2260,1030,402}, 220);
    seedPad(c, G::Ember, {2580,1520,510}, 205);
    c.plot(G::Meadow, {3230,1820,578}, 465,390,260);
    c.item(T::Lamp, {3110,1720,578});
    c.item(T::Spikes, {3290,2010,578});
    c.plot(G::Bridge, {4030,1810,587}, 370,153,15);
    c.trail({3780,1810,587}, {4240,1810,587}, 3);
    c.plot(G::Stone, {4630,1810,602}, 264,312,200);
    c.item(T::Crate, {4650,1890,602});
    c.plot(G::Meadow, {5320,1580,700}, 380,395,255);
    c.item(T::Lamp, {5430,1580,700});
    c.item(T::Bee, {5220,1530,700}, {0,219},1.53f);
    seedPad(c, G::Ember, {5540,905,679}, 205);
    c.rescue(Job::Lights, {2760,-1510,512}, "Stoke the Four Braziers", 4);

    c.plot(G::Meadow, {5350,0,655}, 603,560,285);
    c.item(T::Flag, {5090,0,655});
    c.item(T::Crate, {5570,285,655});
    c.item(T::Spikes, {5550,-283,655});
    c.seed({5700,0,655});
    c.rescue(Job::Crates, {320,-270,0}, "Unpack the Blast Powder", 4);
    c.plot(G::Stone, {6270,40,780}, 215,215);
    c.plot(G::Spring, {6270,40,835}, 150,150);
    c.seed({6270,40,890});
    seedPad(c, G::Cloud, {6910,-50,1305}, 255);
    const V furnace{8270,0,1410};
    arena(c, furnace, 1000,980);
    c.rescue(Job::Boss, furnace, "Douse the Furnace Dragon");
}

static void breezeflowerBluffs(Course& c)
{
    c.name = "Breezeflower Bluffs";
    c.plot(G::Meadow, {0,0,0}, 650,625,440);
    c.trail({130,0,0}, {530,0,0}, 3);
    c.plot(G::Bridge, {850,0,10}, 210,148,14);
    c.seed({850,0,10});
    c.plot(G::Timber, {1300,0,75}, 223,223);
    c.plot(G::Spring, {1300,0,130}, 147,147);
    c.seed({1300,0,185});
    seedPad(c, G::Cloud, {1920,0,590}, 244);
    c.plot(G::Meadow, {2940,0,675}, 675,835,610);
    c.item(T::Flag, {2500,0,675});
    c.item(T::Parcel, {3100,0,675});
    c.item(T::Heart, {2880,560,675});
    c.item(T::Bug, {2930,-405,675}, {315,0},1.3f);
    c.seed({2880,225,675});

    // The upwind petal bends all the way back above the opening bridge.
    seedPad(c, G::Lily, {2680,1180,765}, 220);
    seedPad(c, G::Lily, {2220,1570,898}, 205, {0,100},1.3f);
    seedPad(c, G::Lily, {1610,1680,1038}, 201);
    c.plot(G::Meadow, {955,1390,1190}, 361,356,276);
    c.item(T::Heart, {760,1470,1190});
    c.seed({915,1170,1190});
    c.rescue(Job::Find, {1030,1430,1190}, "Upwind Picnic");
    seedPad(c, G::Cloud, {1280,865,924}, 210);
    seedPad(c, G::Cloud, {1710,555,695}, 213);

    // A curl of five hoops leads to the high bluff from its far side.
    ringPad(c, G::Lily, {2620,-1170,752}, 220);
    ringPad(c, G::Lily, {2940,-1660,880}, 212);
    ringPad(c, G::Lily, {3440,-1940,998}, 208);
    ringPad(c, G::Lily, {3990,-1750,1100}, 211);
    ringPad(c, G::Lily, {4310,-1240,1225}, 222);
    c.rescue(Job::Rings, {2620,-1170,752}, "Petal Loop", 5);

    // Air mail can take the direct launch or follow the drifting clouds.
    c.plot(G::Timber, {3900,-60,740}, 222,222);
    c.plot(G::Spring, {3900,-60,795}, 157,157);
    c.seed({3900,-60,850});
    seedPad(c, G::Lily, {3760,905,835}, 229);
    seedPad(c, G::Cloud, {4270,1160,965}, 221, {0,120},1.36f);
    seedPad(c, G::Lily, {4820,915,1100}, 219);
    c.plot(G::Meadow, {4770,-170,1245}, 565,610,390);
    c.item(T::Flag, {4550,-120,1245});
    c.item(T::Bee, {4820,-540,1245}, {269,0},1.67f);
    c.seed({5040,-200,1245});
    seedPad(c, G::Cloud, {5660,-285,1380}, 235, {0,175},1.29f);
    seedPad(c, G::Lily, {6160,-80,1485}, 212);
    seedPad(c, G::Cloud, {6660,235,1570}, 213, {0,115},1.23f,Pi);
    c.plot(G::Meadow, {7490,410,1695}, 578,582,395);
    c.seed({7400,140,1695});
    c.rescue(Job::Parcel, {7250,397,1695}, "Windflower Air Mail");
    c.rescue(Job::Seeds, {1920,0,590}, "Pollen Patrol", 13);
    c.item(T::Bell, {7740,430,1695});
}

static void zephyrArmada(Course& c)
{
    c.name = "Zephyr Armada";
    c.plot(G::Meadow, {0,0,0}, 650,580,365);
    c.trail({145,0,0}, {535,0,0}, 3);
    c.plot(G::Bridge, {975,0,12}, 340,158,16);
    c.seed({975,0,12});
    c.plot(G::Meadow, {2440,0,23}, 1165,430,245);
    c.item(T::Flag, {1540,0,23});
    c.item(T::Target, {2120,0,23});
    c.item(T::Bug, {2840,0,23}, {0,232},1.59f);
    c.seed({2490,0,23});
    c.seed({3170,0,23});

    // Port frigate. Board at the stern, climb the mast, then drop along
    // the line of propellers toward the bow of the central ship.
    seedPad(c, G::Gear, {1590,-795,150}, 228);
    c.plot(G::Lift, {1300,-1300,254}, 210,180,49, {130,0},1.21f);
    c.seed({1300,-1300,254}, {130,0},1.21f);
    c.plot(G::Meadow, {1970,-1950,360}, 1140,393,218);
    c.item(T::Target, {1360,-1940,360});
    c.item(T::Bee, {2430,-1950,360}, {370,0},1.26f);
    c.item(T::Heart, {1880,-2150,360});
    c.seed({1880,-1750,360});
    c.plot(G::Timber, {1330,-2710,460}, 232,232);
    c.plot(G::Spring, {1330,-2710,515}, 147,147);
    c.seed({1330,-2710,570});
    seedPad(c, G::Cloud, {1940,-2920,960}, 250);
    c.plot(G::Stone, {2580,-2820,1080}, 300,300);
    c.rescue(Job::Find, {2610,-2820,1080}, "High in the Rigging");
    seedPad(c, G::Cloud, {3070,-2390,773}, 215);
    seedPad(c, G::Gear, {3420,-1850,545}, 213);
    c.plot(G::Raft, {3590,-1270,384}, 207,207);
    seedPad(c, G::Gear, {3290,-780,195}, 219);

    // The fourth target sits on the freighter's escort. Drop down from
    // the high gears or board from the bow of the freighter.
    seedPad(c, G::Gear, {2850,825,141}, 202);
    c.plot(G::Lift, {3380,1100,275}, 214,191,40, {90,0},1.54f);
    c.plot(G::Meadow, {4170,1810,409}, 1190,425,225);
    c.item(T::Target, {4450,1780,409});
    c.item(T::Bug, {3680,1810,409}, {0,265},1.49f);
    c.item(T::Heart, {5020,1610,409});
    c.seed({4090,1990,409});
    seedPad(c, G::Gear, {4650,2630,545}, 229);
    seedPad(c, G::Gear, {5180,2910,690}, 214);
    c.plot(G::Cloud, {5760,2710,830}, 260,260);
    c.plot(G::Stone, {6000,2040,810}, 309,315,185);
    c.item(T::Target, {5970,2060,810});
    c.plot(G::Gear, {5600,1430,545}, 213,213);
    seedPad(c, G::Raft, {6050,1220,680}, 219);
    c.rescue(Job::Dash, {2120,0,23}, "Clip Their Wings", 4);

    // Boarding parties can also cross straight between the two center decks.
    seedPad(c, G::Gear, {3950,0,170}, 222);
    seedPad(c, G::Raft, {4490,-90,315}, 211, {0,123},1.55f);
    seedPad(c, G::Gear, {4990,105,455}, 205);
    c.plot(G::Meadow, {5880,180,585}, 565,484,261);
    c.item(T::Flag, {5580,130,585});
    c.item(T::Bug, {6120,180,585}, {0,275},1.67f);
    c.item(T::Spikes, {5890,-113,585});
    seedPad(c, G::Gear, {6820,110,726}, 234);
    c.rescue(Job::Hunt, {2840,0,23}, "Clear the Flight Decks", 4);
    const V flagship{8250,140,867};
    arena(c, flagship, 1050,965);
    c.rescue(Job::Boss, flagship, "Ground the Whirligig");
}

static void thunderheadCircuit(Course& c)
{
    c.name = "Thunderhead Circuit";
    c.plot(G::Meadow, {0,0,0}, 610,628,391);
    c.trail({125,0,0}, {505,0,0}, 3);
    seedPad(c, G::Cloud, {960,0,62}, 227);
    seedPad(c, G::Ice, {1490,-45,122}, 221);
    c.plot(G::Meadow, {2330,-135,190}, 502,605,310);
    c.item(T::Flag, {2130,-40,190});
    c.item(T::StartGate, {2440,-430,190});

    // The banked circuit climbs to the far turn, where the bell spur leaves
    // the track. Wide ice discs give a running start into the next jump.
    seedPad(c, G::Gear, {2410,-1110,294}, 246);
    seedPad(c, G::Ice, {2650,-1660,399}, 238);
    seedPad(c, G::Gear, {3190,-1930,485}, 222);
    seedPad(c, G::Cloud, {3770,-2000,558}, 255);
    seedPad(c, G::Ice, {4350,-1980,630}, 238);
    seedPad(c, G::Gear, {4910,-1770,698}, 227);
    seedPad(c, G::Cloud, {5310,-1290,783}, 238);
    c.plot(G::Meadow, {5570,-265,850}, 550,686,359);
    c.item(T::Flag, {5540,-550,850});
    c.item(T::Spikes, {5890,-515,850});
    c.item(T::Heart, {5800,55,850});

    // The bank dips before a last climb. The finish is high enough above
    // the starting bank to make the drop back to the gate a one-way trip.
    seedPad(c, G::Ice, {5540,780,760}, 228);
    seedPad(c, G::Gear, {5370,1320,665}, 209);
    seedPad(c, G::Ice, {4980,1750,610}, 244);
    seedPad(c, G::Cloud, {4430,1950,678}, 227, {0,95},1.31f);
    seedPad(c, G::Gear, {3870,2020,766}, 221);
    seedPad(c, G::Ice, {3300,1920,850}, 232);
    c.plot(G::Meadow, {2670,1620,930}, 373,381,274);
    c.item(T::Heart, {2470,1750,930});
    c.rescue(Job::Race, {2770,1570,930}, "Beat the Thunderclap", 43);
    seedPad(c, G::Gear, {2240,961,255}, 237);

    // Three circuit breakers span the infield. A spring in the middle
    // reaches the small, calm patch above the racing line.
    c.plot(G::Stone, {3200,0,335}, 266,266);
    c.item(T::Plate, {3200,0,335});
    seedPad(c, G::Gear, {3660,-507,480}, 231);
    c.plot(G::Stone, {4110,-240,631}, 260,260);
    c.item(T::Plate, {4110,-240,631});
    seedPad(c, G::Gear, {4660,10,759}, 221);
    c.plot(G::Gear, {4020,1210,610}, 249,249);
    c.item(T::Plate, {4020,1210,610});
    c.rescue(Job::Plates, {3200,0,335}, "Trip the Breakers", 3);
    c.plot(G::Stone, {3940,635,713}, 213,213);
    c.plot(G::Spring, {3940,635,768}, 149,149);
    c.seed({3940,635,823});
    c.plot(G::Cloud, {4580,648,1230}, 308,308);
    c.rescue(Job::Find, {4580,648,1230}, "Eye of the Storm");
    c.plot(G::Cloud, {4120,-1120,670}, 237,237);
    c.item(T::Bee, {4120,-1120,670}, {137,0},1.7f);

    seedPad(c, G::Gear, {6400,-180,978}, 222);
    seedPad(c, G::Ice, {6940,45,1105}, 237);
    seedPad(c, G::Glass, {7520,-155,1235}, 218);
    c.plot(G::Meadow, {8270,-245,1370}, 455,552,296);
    c.item(T::Bug, {8150,-472,1370}, {180,0},1.44f);
    c.rescue(Job::Seeds, {3190,-1930,485}, "Charge the Cloudbank", 14);
    c.item(T::Bell, {8420,-190,1370});
}

static void stormspire(Course& c)
{
    c.name = "Stormspire";
    c.plot(G::Meadow, {0,0,0}, 640,640,460);
    c.trail({110,0,0}, {540,0,0}, 3);
    ringPad(c, G::Gear, {990,0,110}, 227);
    ringPad(c, G::Cloud, {1510,120,219}, 220);
    ringPad(c, G::Gear, {1900,540,327}, 218);
    ringPad(c, G::Cloud, {2040,1140,432}, 216);
    ringPad(c, G::Glass, {2540,1470,548}, 222);
    c.rescue(Job::Rings, {990,0,110}, "Ride the Lightning", 5);
    c.plot(G::Meadow, {3300,1700,669}, 490,451,296);
    c.item(T::Flag, {3080,1650,669});
    c.item(T::Lamp, {3510,1910,669});
    c.item(T::Bug, {3400,1510,669}, {202,0},1.56f);
    seedPad(c, G::Gear, {4010,1340,760}, 225);

    // The spire is split in two. Climbing the seam skips a whole turn
    // around the mountain, but leaves one beacon on the outside path.
    c.plot(G::Meadow, {4400,100,800}, 955,900,510);
    c.plot(G::Wall, {4380,-283,1470}, 548,218,23);
    c.plot(G::Wall, {4380,483,1470}, 548,218,23);
    c.item(T::Flag, {3630,405,800});
    c.item(T::Lamp, {3670,45,800});
    c.item(T::Heart, {5150,100,800});
    c.trail({4030,100,800}, {4740,100,800}, 3);
    c.item(T::Lamp, {4570,480,1470});
    c.seed({4680,-280,1470});
    c.seed({4130,495,1470});
    c.rescue(Job::Slam, {4150,-283,1470}, "Silence the Sky Gong");

    // The long way spirals from the ring trail, around the back of the
    // tower, and up a final thermal to the same lookout as the wall jumps.
    seedPad(c, G::Cloud, {3150,870,563}, 235);
    seedPad(c, G::Glass, {2900,355,430}, 200);
    c.plot(G::Cloud, {2380,237,324}, 184,184);
    seedPad(c, G::Gear, {2820,-260,380}, 219);
    seedPad(c, G::Cloud, {3010,-920,480}, 233, {105,0},1.54f);
    c.plot(G::Meadow, {3660,-1520,600}, 400,350,261);
    c.item(T::Lamp, {3650,-1530,600});
    c.item(T::Spikes, {3500,-1310,600});
    c.item(T::Heart, {3860,-1650,600});
    c.rescue(Job::Lights, {3510,1910,669}, "Cloudtop Beacon Crew", 4);
    seedPad(c, G::Glass, {4360,-1720,760}, 215);
    seedPad(c, G::Gear, {4900,-1500,895}, 208);
    seedPad(c, G::Cloud, {5420,-1200,1040}, 218);
    c.plot(G::Stone, {5700,-630,1145}, 224,224);
    c.plot(G::Spring, {5700,-630,1200}, 148,148);
    c.seed({5700,-630,1255});
    seedPad(c, G::Gear, {5220,115,1545}, 187);
    seedPad(c, G::Cloud, {5700,90,1630}, 248);
    seedPad(c, G::Cloud, {6240,295,1690}, 220, {0,113},1.37f);
    seedPad(c, G::Glass, {6760,70,1775}, 224);
    const V nest{8190,95,1880};
    arena(c, nest, 1075,1080);
    c.rescue(Job::Boss, nest, "Ruffle the Storm Bird");
}

static void moonbellWoods(Course& c)
{
    c.name = "Moonbell Woods";
    c.plot(G::Meadow, {0,0,0}, 658,571,380);
    c.item(T::Crate, {305,-275,0});
    c.trail({115,0,0}, {545,0,0}, 3);
    seedPad(c, G::Timber, {935,0,100}, 237);
    seedPad(c, G::Timber, {1450,-285,207}, 213);
    seedPad(c, G::Timber, {1800,-755,318}, 215);
    c.plot(G::Meadow, {2100,-1580,429}, 515,492,348);
    c.item(T::Flag, {1990,-1330,429});
    c.item(T::Parcel, {2300,-1530,429});
    c.item(T::Heart, {1800,-1690,429});

    // The canopy walk starts at the hollow tree. Follow the treetops down
    // past the far end of the pond for a shortcut to the bell.
    c.plot(G::Timber, {2200,-2390,525}, 231,231);
    c.plot(G::Spring, {2200,-2390,580}, 160,160);
    c.seed({2200,-2390,635});
    seedPad(c, G::Cloud, {2810,-2670,1030}, 244);
    seedPad(c, G::Timber, {3420,-2720,1150}, 209);
    c.plot(G::Meadow, {4110,-2450,1270}, 390,402,272);
    c.item(T::Crate, {3920,-2520,1270});
    c.item(T::Bee, {4110,-2270,1270}, {218,0},1.3f);
    c.rescue(Job::Slam, {4230,-2590,1270}, "Knock on the Old Oak");
    seedPad(c, G::Cloud, {4750,-1960,1015}, 215);
    c.plot(G::Timber, {5020,-1410,816}, 205,205);
    seedPad(c, G::Lily, {5300,-940,686}, 214);
    c.plot(G::Timber, {5640,-470,595}, 205,205);

    // The parcel trail follows the S bend of the stream down to the pond.
    seedPad(c, G::Lily, {2890,-1140,385}, 233);
    seedPad(c, G::Raft, {3160,-630,295}, 210, {105,0},1.35f);
    seedPad(c, G::Lily, {3390,-62,226}, 225);
    c.plot(G::Meadow, {3530,706,186}, 476,461,310);
    c.item(T::Flag, {3400,515,186});
    c.item(T::Crate, {3290,900,186});
    c.item(T::Heart, {3780,565,186});
    seedPad(c, G::Timber, {4050,1350,264}, 201);
    seedPad(c, G::Lily, {4550,1640,344}, 209, {0,125},1.18f);
    seedPad(c, G::Timber, {5110,1770,430}, 208);
    c.plot(G::Meadow, {5920,1680,525}, 460,489,336);
    c.item(T::Bug, {6020,1940,525}, {193,0},1.54f);
    c.rescue(Job::Parcel, {5690,1700,525}, "Bedtime Delivery");

    // The firefly grove can also be approached directly from the start.
    seedPad(c, G::Lily, {450,890,98}, 212);
    c.plot(G::Raft, {900,1250,207}, 212,212);
    seedPad(c, G::Timber, {1430,1470,330}, 205);
    c.plot(G::Meadow, {2160,1500,395}, 391,403,281);
    c.item(T::Bug, {2300,1530,395}, {0,225},1.6f);
    c.item(T::Crate, {2020,1450,395});
    seedPad(c, G::Timber, {2870,1210,282}, 212);
    c.plot(G::Lily, {4300,115,293}, 231,231);
    c.plot(G::Lily, {4820,-185,452}, 228,228);

    seedPad(c, G::Timber, {6330,900,600}, 227);
    c.plot(G::Meadow, {6330,90,692}, 495,476,316);
    c.item(T::Flag, {6300,335,692});
    c.item(T::Bee, {6300,-120,692}, {270,0},1.43f);
    c.item(T::Spikes, {6600,205,692});
    c.rescue(Job::Hunt, {2300,1530,395}, "The Night Shift", 4);
    seedPad(c, G::Timber, {7110,0,821}, 224);
    c.plot(G::Meadow, {7850,160,936}, 435,458,319);
    c.item(T::Crate, {7790,375,936});
    c.rescue(Job::Crates, {305,-275,0}, "Acorns in the Attic", 5);
    c.item(T::Bell, {7990,120,936});
}

static void lanternLabyrinth(Course& c)
{
    c.name = "Lantern Labyrinth";
    c.plot(G::Meadow, {0,0,0}, 620,640,403);
    c.trail({110,0,0}, {528,0,0}, 3);
    c.plot(G::Bridge, {929,0,14}, 328,150,19);
    c.seed({930,0,14});

    // All five lamps are accessible on foot. The tall end partitions have
    // small bypasses on their outer ends and wide openings on the inside.
    c.plot(G::Meadow, {3600,0,28}, 2350,2200,385);
    c.plot(G::Stone, {2290,-570,940}, 155,1300,62);
    c.plot(G::Stone, {4910,570,940}, 155,1300,62);
    c.plot(G::Wall, {3240,-1300,818}, 795,185,23);
    c.plot(G::Wall, {3960,1300,818}, 795,185,23);
    c.plot(G::Wall, {3600,-365,700}, 790,200,23);
    c.plot(G::Wall, {3600,365,700}, 790,200,23);
    c.item(T::Flag, {1540,0,28});
    c.item(T::Lamp, {1830,-1590,28});
    c.item(T::Lamp, {2700,930,28});
    c.item(T::Lamp, {3600,0,28});
    c.item(T::Lamp, {4530,-935,28});
    c.item(T::Lamp, {5550,1540,28});
    c.seed({1860,535,28});
    c.seed({2240,970,28});
    c.seed({2625,455,28});
    c.seed({3050,0,28});
    c.seed({4150,0,28});
    c.seed({4570,-480,28});
    c.seed({4970,-1040,28});
    c.seed({5310,-490,28});
    c.item(T::Bug, {1770,-810,28}, {185,0},1.48f);
    c.item(T::Bee, {5400,750,28}, {193,0},1.65f);
    c.item(T::Heart, {3210,1760,28});
    c.item(T::Spikes, {3720,860,28});
    c.rescue(Job::Lights, {1830,-1590,28}, "Five Flames in the Fog", 5);

    // The narrow central street doubles as a wall-jump shaft.
    // A spring beside the entry provides a second route onto the roofs.
    c.plot(G::Spring, {1610,1120,83}, 150,150);
    c.seed({1610,1120,138});
    seedPad(c, G::Cloud, {2200,1360,545}, 240);
    seedPad(c, G::Glass, {2710,1490,680}, 207);
    c.item(T::Plate, {2290,-1660,940});
    c.item(T::Plate, {3650,-365,700});
    c.item(T::Plate, {4910,1640,940});
    c.seed({3000,-1300,818});
    c.seed({3600,1300,818});
    c.seed({3940,365,700});
    c.rescue(Job::Plates, {3650,-365,700}, "Rooftop Riddles", 3);

    // The outer lane leads to a little island behind the lanterns.
    seedPad(c, G::Glass, {3130,-2580,173}, 221);
    seedPad(c, G::Timber, {3680,-2830,325}, 217);
    c.plot(G::Meadow, {4450,-2990,460}, 396,401,302);
    c.item(T::Heart, {4660,-3060,460});
    c.rescue(Job::Find, {4370,-2950,460}, "A Light Beyond the Maze");
    seedPad(c, G::Glass, {5170,-2580,300}, 223);
    c.plot(G::Cloud, {5655,-2450,177}, 219,219);

    c.item(T::Flag, {5600,0,28});
    seedPad(c, G::Gear, {6250,0,170}, 222);
    seedPad(c, G::Glass, {6750,0,300}, 216);
    const V crypt{8210,0,430};
    arena(c, crypt, 1060,1030);
    c.rescue(Job::Boss, crypt, "Snuff the Phantom Flame");
}

static void starlightSteps(Course& c)
{
    c.name = "Starlight Steps";
    c.plot(G::Meadow, {0,0,0}, 675,605,381);
    c.item(T::StartGate, {130,0,0});
    c.item(T::Target, {310,-285,0});
    c.trail({280,0,0}, {575,0,0}, 3);
    seedPad(c, G::Glass, {1020,0,143}, 231);
    seedPad(c, G::Glass, {1530,115,288}, 213);
    seedPad(c, G::Glass, {1980,465,432}, 199);
    c.plot(G::Meadow, {2510,1110,581}, 483,472,311);
    c.item(T::Flag, {2330,1010,581});
    c.item(T::Target, {2570,1320,581});
    c.item(T::Heart, {2770,985,581});

    // Five long strides around the outside of the staircase. The comet
    // launch across its center is a much quicker way to the upper landing.
    seedPad(c, G::Gear, {2500,1900,727}, 220);
    seedPad(c, G::Glass, {2830,2340,868}, 214, {105,0},1.31f);
    seedPad(c, G::Glass, {3390,2500,1012}, 204);
    seedPad(c, G::Cloud, {3960,2280,1156}, 218);
    seedPad(c, G::Glass, {4330,1850,1290}, 212);
    c.plot(G::Stone, {3280,1090,700}, 216,216);
    c.plot(G::Spring, {3280,1090,755}, 152,152);
    c.seed({3280,1090,810});
    seedPad(c, G::Glass, {3790,875,1265}, 185);
    c.plot(G::Meadow, {4490,1030,1425}, 492,485,304);
    c.item(T::Flag, {4310,1120,1425});
    c.item(T::Target, {4690,859,1425});
    c.item(T::Spikes, {4530,1330,1425});

    // The inner steps trace a second arc of rising hoops.
    seedPad(c, G::Cloud, {3000,420,715}, 216);
    ringPad(c, G::Glass, {2840,-145,810}, 210);
    ringPad(c, G::Glass, {3060,-675,940}, 215);
    ringPad(c, G::Glass, {3580,-910,1070}, 221);
    ringPad(c, G::Glass, {4130,-870,1210}, 211);
    ringPad(c, G::Glass, {4660,-600,1325}, 204);
    ringPad(c, G::Glass, {4820,-85,1430}, 215);
    c.rescue(Job::Rings, {2840,-145,810}, "A Halo for the Moon", 6);

    // Leave the hoops halfway round to visit the small moon. The far end
    // of this path rejoins the last flight of stairs above the clouds.
    seedPad(c, G::Cloud, {3770,-1510,1220}, 223);
    seedPad(c, G::Glass, {3750,-2090,1380}, 201);
    c.plot(G::Meadow, {4250,-2650,1520}, 421,403,345);
    c.item(T::Target, {4240,-2650,1520});
    c.item(T::Bee, {4300,-2860,1520}, {174,0},1.45f);
    c.item(T::Heart, {4090,-2480,1520});
    seedPad(c, G::Glass, {4960,-2330,1615}, 232);
    seedPad(c, G::Cloud, {5280,-1820,1700}, 213, {89,0},1.44f);
    c.plot(G::Glass, {5390,-1190,1580}, 210,210);
    seedPad(c, G::Cloud, {6030,-940,1650}, 224);
    c.plot(G::Glass, {6450,-415,1750}, 230,230);

    seedPad(c, G::Glass, {5350,1110,1530}, 225, {0,125},1.21f);
    seedPad(c, G::Cloud, {5900,910,1645}, 215);
    seedPad(c, G::Glass, {6460,620,1745}, 225);
    c.plot(G::Meadow, {7280,430,1860}, 550,485,349);
    c.item(T::Target, {7350,130,1860});
    c.rescue(Job::Dash, {310,-285,0}, "Pinball Planets", 5);
    c.rescue(Job::Race, {7050,445,1860}, "Shoot for the Stars", 41);
    c.rescue(Job::Seeds, {1530,115,288}, "Pocketful of Stardust", 13);
    c.item(T::Bell, {7530,460,1860});
}

static void graftThrone(Course& c)
{
    c.name = "The Graft Throne";
    c.plot(G::Meadow, {0,0,0}, 677,642,427);
    c.trail({120,0,0}, {545,0,0}, 3);
    c.item(T::Bug, {450,-245,0}, {0,164},1.3f);
    seedPad(c, G::Timber, {1010,0,118}, 240);
    seedPad(c, G::Hive, {1530,-120,232}, 218);
    seedPad(c, G::Lily, {2070,100,346}, 222);
    c.plot(G::Meadow, {2890,0,460}, 535,790,346);
    c.item(T::Flag, {2640,0,460});
    c.item(T::Bug, {3010,-340,460}, {215,0},1.6f);
    c.item(T::Heart, {2720,411,460});

    // The two grafts mix terrain from the earlier gardens. Each bears a
    // seal, and each gives a different approach to the top of the keep.
    seedPad(c, G::Sand, {2660,-1160,580}, 223);
    seedPad(c, G::Ember, {2930,-1690,710}, 224, {95,0},1.39f);
    c.plot(G::Meadow, {3590,-2120,836}, 420,389,291);
    c.item(T::Plate, {3470,-2270,836});
    c.item(T::Bee, {3750,-2020,836}, {0,190},1.57f);
    seedPad(c, G::Gear, {4270,-1860,960}, 210);
    c.plot(G::Stone, {4720,-1440,1100}, 218,218);
    seedPad(c, G::Glass, {5320,-1090,1290}, 225);

    seedPad(c, G::Ice, {3150,1190,560}, 242);
    seedPad(c, G::Glass, {3540,1640,687}, 211);
    seedPad(c, G::Cloud, {3800,2160,816}, 226, {90,0},1.45f);
    c.plot(G::Meadow, {4520,2430,956}, 440,371,295);
    c.item(T::Plate, {4670,2570,956});
    c.item(T::Bug, {4450,2270,956}, {236,0},1.62f);
    c.item(T::Heart, {4310,2560,956});
    c.plot(G::Cloud, {5230,2110,1050}, 225,225);
    seedPad(c, G::Gear, {5440,1550,1130}, 216);
    seedPad(c, G::Timber, {5500,1010,1275}, 215);

    // The root of the keep runs under the third seal. The central path
    // ends in a wall climb between the two battlements.
    seedPad(c, G::Gear, {3700,0,594}, 212);
    seedPad(c, G::Stone, {4240,0,730}, 202);
    c.plot(G::Meadow, {5240,0,855}, 705,700,292);
    c.plot(G::Wall, {5190,-354,1510}, 470,189,26);
    c.plot(G::Wall, {5190,354,1510}, 470,189,26);
    c.item(T::Flag, {4710,0,855});
    c.item(T::Bug, {5310,0,855}, {215,0},1.45f);
    c.item(T::Heart, {5740,354,855});
    c.item(T::Plate, {4990,-354,1510});
    c.seed({5450,350,1510});
    c.rescue(Job::Hunt, {450,-245,0}, "Dethorn the Royal Guard", 5);
    c.rescue(Job::Plates, {3470,-2270,836}, "Break the Three Seals", 3);

    // A last rescue hangs directly above the fork. Reach it from either
    // battlement or take a hidden spring from the volcanic branch.
    c.plot(G::Stone, {4260,-940,1110}, 208,208);
    c.plot(G::Spring, {4260,-940,1165}, 146,146);
    c.seed({4260,-940,1220});
    seedPad(c, G::Glass, {4330,-305,1620}, 225);
    c.plot(G::Cloud, {3980,230,1710}, 213,213);
    seedPad(c, G::Cloud, {4480,760,1625}, 220);
    seedPad(c, G::Glass, {3960,905,1740}, 225);
    c.plot(G::Glass, {3480,500,1860}, 277,277);
    c.rescue(Job::Find, {3460,500,1860}, "The Last Little Sprout");

    seedPad(c, G::Glass, {6150,0,1530}, 238);
    seedPad(c, G::Gear, {6710,0,1650}, 226);
    const V throne{8230,0,1770};
    arena(c, throne, 1120,1170);
    c.rescue(Job::Boss, throne, "Uproot King Nightshade");
}

} // namespace summit_layouts

void summitCourse(Course& c, int index)
{
    if (index < 12 || index > 23) return;
    c.start = {-140,0,0};
    switch (index)
    {
        case 12: summit_layouts::cactusCaravan(c); break;
        case 13: summit_layouts::copperCanyon(c); break;
        case 14: summit_layouts::kilnsideCrossing(c); break;
        case 15: summit_layouts::calderaCrucible(c); break;
        case 16: summit_layouts::breezeflowerBluffs(c); break;
        case 17: summit_layouts::zephyrArmada(c); break;
        case 18: summit_layouts::thunderheadCircuit(c); break;
        case 19: summit_layouts::stormspire(c); break;
        case 20: summit_layouts::moonbellWoods(c); break;
        case 21: summit_layouts::lanternLabyrinth(c); break;
        case 22: summit_layouts::starlightSteps(c); break;
        case 23: summit_layouts::graftThrone(c); break;
    }
}
} // namespace garden
