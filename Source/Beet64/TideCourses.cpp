#include "Garden.h"

namespace garden
{
namespace tide_layout
{
using G = Ground;
using T = Thing;

// Keep a seed on the center of its pad throughout the pad's entire stroke.
static void seededPad(Course& c, G kind, V p, float radius, V travel = {}, float rate = 0, float phase = 0)
{
    c.plot(kind,p,radius,radius,-1,travel,rate,phase);
    c.seed(p,travel,rate,phase);
}

static void ringPad(Course& c, G kind, V p, float radius)
{
    c.plot(kind,p,radius,radius);
    c.item(T::Ring,p+V{0,0,115});
}

static void arena(Course& c, V center)
{
    c.plot(G::Meadow,center,900,900,315);
    c.item(T::Flag,center+V{-700,0});
    c.item(T::Bell,center+V{600,0});
}

static void ciderworks(Course& c)
{
    c.name = "Crimson Ciderworks";
    c.plot(G::Meadow,{0,0,0},640,615,402);
    c.plot(G::Bridge,{865,0,6},285,162,15);
    c.plot(G::Meadow,{1580,0,12},485,650,245);
    c.trail({105,0,0},{485,0,0},3);
    c.seed({865,0,6});
    c.item(T::Flag,{1320,0,12});
    c.item(T::Crate,{1450,263,12});
    c.item(T::Crate,{1730,263,12});
    c.item(T::Bug,{1810,-200,12},{0,191,0},1.32f);

    // Follow the intake gears up to the cider press. The shuttle on the
    // far side leads back to the same floor as the central conveyor.
    seededPad(c,G::Timber,{1450,-1000,117},218);
    seededPad(c,G::Gear,{1700,-1470,221},208);
    seededPad(c,G::Gear,{2220,-1700,320},205,{0,108,0},1.14f);
    c.plot(G::Stone,{2870,-1610,438},365,337,92);
    c.plot(G::Lift,{3420,-1040,341},207,181,56,{104,0,0},1.18f);
    c.seed({3420,-1040,341},{104,0,0},1.18f);
    c.item(T::Heart,{3040,-1790,438});

    // A second shipment waits across the loading bridge. The turning
    // wheel at the end also leads straight to the loft spring.
    c.plot(G::Bridge,{1850,894,20},149,321,12);
    c.plot(G::Meadow,{2450,1510,28},760,345,145);
    c.seed({1850,897,20});
    c.item(T::Crate,{2150,1510,28});
    c.item(T::Crate,{2790,1510,28});
    c.seed({2460,1510,28});
    seededPad(c,G::Gear,{3520,1190,136},218);

    c.plot(G::Lift,{2360,0,87},205,173,45,{0,144,0},1.12f);
    c.seed({2360,0,87},{0,144,0},1.12f);
    seededPad(c,G::Gear,{2880,0,165},210);
    c.plot(G::Meadow,{3600,0,230},485,650,269);
    c.item(T::Flag,{3380,0,230});
    c.item(T::Spikes,{3770,-260,230});
    c.item(T::Spikes,{3890,-260,230});
    c.item(T::Heart,{3510,390,230});
    c.seed({3890,55,230});

    // The high route over the rafters rejoins the last pair of mill wheels.
    c.plot(G::Timber,{4140,1010,235},202,202);
    c.plot(G::Spring,{4140,1010,286},155,155);
    c.seed({4140,1010,329});
    seededPad(c,G::Cloud,{4690,1300,715},253);
    c.plot(G::Meadow,{5340,1180,827},346,373,238);
    c.seed({5200,1320,827});
    c.item(T::Bee,{5440,960,890},{145,0,0},1.24f);
    seededPad(c,G::Gear,{5530,525,624},185);

    seededPad(c,G::Gear,{4370,-65,305},208);
    seededPad(c,G::Gear,{4900,-192,392},197,{0,109,0},1.3f,Pi);
    seededPad(c,G::Gear,{5480,-10,465},221);
    const V yard{6750,0,535};
    arena(c,yard);
    c.item(T::Heart,{6650,606,535});

    c.rescue(Job::Crates,{2150,1510,28},"Smash the Apple Shipment",4);
    c.rescue(Job::Slam,{2850,-1590,438},"A Pressing Matter");
    c.rescue(Job::Find,{5420,1250,827},"Up in the Cider Loft");
    c.rescue(Job::Boss,yard,"Crack the Beetle's Armor");
}

static void cove(Course& c)
{
    c.name = "Coral Cove";
    c.plot(G::Meadow,{0,0,0},632,620,402);
    c.trail({104,0,0},{459,0,0},3);
    seededPad(c,G::Sand,{944,0,36},237);
    seededPad(c,G::Raft,{1490,53,51},215,{0,130,0},1.07f);
    c.plot(G::Meadow,{2200,0,68},450,610,335);
    c.item(T::Flag,{2030,0,68});
    c.item(T::Bug,{2360,252,68},{164,0,0},1.28f);
    c.seed({2250,-404,68});

    // Three crossings of the lagoon. The sandy crescent is a chain of
    // five rings, with a shorter raft crossing visible inside the curve.
    ringPad(c,G::Sand,{2400,-950,114},234);
    ringPad(c,G::Sand,{2780,-1380,184},225);
    ringPad(c,G::Sand,{3310,-1550,266},247);
    ringPad(c,G::Sand,{3850,-1370,213},220);
    ringPad(c,G::Sand,{4280,-944,152},231);
    c.seed({2810,-1235,184});
    c.seed({3310,-1710,266});
    c.seed({3800,-1225,213});
    seededPad(c,G::Raft,{3040,-50,62},242,{0,112,0},1.17f);
    seededPad(c,G::Raft,{3650,53,62},228,{0,126,0},1.17f,Pi);

    // A castaway is stranded on the other rim. Two lower shelves allow
    // a climb back from the east beach without riding the spring again.
    c.plot(G::Timber,{2080,973,96},208,208);
    c.plot(G::Spring,{2080,973,151},153,153);
    c.seed({2080,973,203});
    seededPad(c,G::Stone,{2500,1550,569},258);
    seededPad(c,G::Timber,{3000,1910,685},198);
    c.plot(G::Meadow,{3670,1870,780},402,393,290);
    c.item(T::Heart,{3460,1820,780});
    c.item(T::Bee,{3830,1650,837},{147,88,0},1.41f);
    seededPad(c,G::Stone,{4170,1280,565},223);
    c.plot(G::Stone,{4660,975,340},207,207);

    // The finish gate is on the bell island. A broad bank halfway through
    // the race gives room to line up the turn back towards the coast.
    c.plot(G::Meadow,{4540,0,108},540,650,361);
    c.item(T::Flag,{4350,-134,108});
    c.item(T::StartGate,{4830,55,108});
    c.item(T::Heart,{4530,398,108});
    seededPad(c,G::Raft,{5400,120,135},234,{0,146,0},1.1f);
    seededPad(c,G::Sand,{5890,410,188},225);
    seededPad(c,G::Raft,{6130,970,243},224,{122,0,0},1.15f,Pi);
    c.plot(G::Meadow,{6420,1640,276},370,418,317);
    c.seed({6470,1510,276});
    c.item(T::Spikes,{6440,1830,276});
    seededPad(c,G::Sand,{7050,1610,370},210);
    seededPad(c,G::Sand,{7520,1320,462},213);
    c.plot(G::Meadow,{8240,1050,563},474,515,409);
    c.seed({8150,1060,563});
    c.item(T::Bell,{8400,1050,563});

    c.rescue(Job::Rings,{2400,-950,114},"Skip the Tide Rings",5);
    c.rescue(Job::Find,{3720,2070,780},"Castaway on Coral Bluff");
    c.rescue(Job::Seeds,{3310,-1550,266},"Gold in the Sand",13);
    c.rescue(Job::Race,{8000,1130,563},"Beat the High Tide",30);
}

static void docks(Course& c)
{
    c.name = "Driftwood Docks";
    c.plot(G::Meadow,{0,0,0},644,618,367);
    c.plot(G::Bridge,{844,0,8},282,174,12);
    c.plot(G::Meadow,{1540,0,14},455,535,145);
    c.trail({102,0,0},{502,0,0},3);
    c.seed({844,0,8});
    c.item(T::Flag,{1340,0,14});
    c.item(T::Parcel,{1670,243,14});
    c.item(T::Bug,{1630,-310,14},{162,0,0},1.29f);

    // The pirate boarding party holds both ends of the high gangplank.
    seededPad(c,G::Timber,{1640,-858,100},201);
    seededPad(c,G::Timber,{1850,-1360,201},192);
    c.plot(G::Meadow,{2590,-1610,284},500,526,170);
    c.item(T::Bug,{2510,-1610,284},{0,155,0},1.47f);
    c.item(T::Heart,{2820,-1880,284});
    c.plot(G::Bridge,{3480,-1610,293},432,155,12);
    c.trail({3190,-1610,293},{3770,-1610,293},3);
    c.plot(G::Meadow,{4320,-1610,305},454,410,156);
    c.item(T::Bug,{4350,-1620,305},{0,215,0},1.58f);
    c.item(T::Spikes,{4110,-1830,305});
    seededPad(c,G::Timber,{4680,-950,199},211);
    seededPad(c,G::Raft,{4900,-468,128},209,{92,0,0},1.3f);

    // A long level breakwater lets the player chain dashes, even while
    // carrying the parcel. The last target leaves a full stopping distance.
    c.plot(G::Bridge,{1600,859,24},155,354,13);
    c.plot(G::Stone,{1810,1490,36},442,344,92);
    c.plot(G::Bridge,{2760,1490,47},546,170,12);
    c.plot(G::Meadow,{3640,1490,63},432,422,149);
    c.seed({1600,859,24});
    c.item(T::Target,{1910,1490,36});
    c.item(T::Target,{2460,1490,47});
    c.item(T::Target,{3030,1490,47});
    c.item(T::Target,{3580,1490,63});
    c.seed({2180,1490,36});
    c.seed({2750,1490,47});
    c.seed({3350,1490,63});
    c.item(T::Heart,{3810,1720,63});
    seededPad(c,G::Raft,{4330,1060,82},218,{25,95,0},1.08f);

    // Take a risk on the three ferries to cut straight through the harbor.
    seededPad(c,G::Raft,{2490,-110,43},233,{97,64,0},1.17f);
    seededPad(c,G::Raft,{3230,0,61},214,{0,127,0},1.31f);
    seededPad(c,G::Raft,{3950,140,78},222,{94,46,0},1.17f,Pi);
    c.plot(G::Meadow,{4930,340,96},535,494,233);
    c.item(T::Flag,{5040,168,96});
    c.seed({5270,344,96});
    seededPad(c,G::Timber,{5780,340,203},215);
    seededPad(c,G::Timber,{6240,0,314},199);
    const V pier{7490,0,390};
    arena(c,pier);
    c.item(T::Heart,{7280,-569,390});

    c.rescue(Job::Parcel,{4750,513,96},"Special Pier Delivery");
    c.rescue(Job::Dash,{1910,1490,36},"Breakwater Blitz",4);
    c.rescue(Job::Hunt,{1630,-310,14},"Repel the Boarding Party",3);
    c.rescue(Job::Boss,pier,"Captain Crab's Last Stand");
}

static void grotto(Course& c)
{
    c.name = "Pearlglass Grotto";
    c.plot(G::Meadow,{0,0,0},620,635,393);
    c.trail({129,0,0},{470,0,0},3);
    seededPad(c,G::Glass,{930,0,91},215);
    seededPad(c,G::Glass,{1450,-88,188},220,{0,118,0},1.25f);

    // The 330 cm fissure is a shortcut up through the shell. Both halves
    // have stepping stones around the outside for a climb without kicks.
    c.plot(G::Meadow,{2790,0,250},895,837,345);
    c.item(T::Flag,{2080,0,250});
    c.item(T::Lamp,{2300,-350,250});
    c.item(T::Heart,{2250,385,250});
    c.plot(G::Wall,{3070,-365,825},520,200,22);
    c.plot(G::Wall,{3070,365,825},520,200,22);
    c.seed({2620,0,250});
    c.seed({3070,0,250});
    c.seed({3070,-365,825});
    c.item(T::Lamp,{3070,365,825});
    ringPad(c,G::Glass,{2450,-1260,365},212);
    ringPad(c,G::Glass,{2890,-1570,498},203);
    ringPad(c,G::Glass,{3440,-1480,627},207);
    ringPad(c,G::Glass,{3720,-1000,749},221);
    c.seed({2920,-1710,498});
    c.seed({3590,-1460,627});

    c.plot(G::Stone,{2470,1260,260},222,222);
    c.plot(G::Spring,{2470,1260,315},157,157);
    c.seed({2470,1260,365});
    seededPad(c,G::Glass,{3020,1540,789},242);
    c.plot(G::Meadow,{3660,1570,905},360,368,287);
    c.item(T::Bee,{3830,1430,962},{96,123,0},1.46f);
    seededPad(c,G::Glass,{3910,918,856},204);
    seededPad(c,G::Glass,{3940,0,875},225);

    // Two arcs of crystal surround a second pool. The left rim holds the
    // three seals. The last lamp lies across the moving right rim.
    c.plot(G::Meadow,{4610,0,947},405,570,300);
    c.item(T::Flag,{4430,0,947});
    c.item(T::Bug,{4770,-70,947},{0,257,0},1.39f);
    c.item(T::Heart,{4510,-355,947});
    c.plot(G::Stone,{4860,-990,1060},257,257);
    c.plot(G::Glass,{5460,-1300,1190},248,248);
    c.plot(G::Stone,{6040,-1050,1320},261,261);
    c.item(T::Plate,{4860,-990,1060});
    c.item(T::Plate,{5460,-1300,1190});
    c.item(T::Plate,{6040,-1050,1320});
    seededPad(c,G::Glass,{6610,-823,1430},206);
    seededPad(c,G::Glass,{7110,-525,1510},201);

    seededPad(c,G::Glass,{5260,315,1050},210);
    seededPad(c,G::Glass,{5660,728,1150},206,{66,0,0},1.38f);
    c.plot(G::Stone,{6250,1050,1256},329,299,153);
    c.item(T::Lamp,{6240,1040,1256});
    c.item(T::Spikes,{6400,1200,1256});
    seededPad(c,G::Glass,{6840,765,1380},213);
    seededPad(c,G::Glass,{7120,256,1460},219);
    c.plot(G::Meadow,{7820,-70,1580},475,510,411);
    c.trail({7520,-30,1580},{7770,-70,1580},2);
    c.item(T::Bell,{7970,-70,1580});

    c.rescue(Job::Lights,{2300,-350,250},"Kindle the Cave Pearls",3);
    c.rescue(Job::Rings,{2450,-1260,365},"Hoops in the Half Shell",4);
    c.rescue(Job::Find,{3590,1690,905},"Peek Inside the Oyster");
    c.rescue(Job::Plates,{4860,-990,1060},"Crack the Geode Seals",3);
}

static void fort(Course& c)
{
    c.name = "Anchorfall Fort";
    c.plot(G::Meadow,{0,0,0},625,612,371);
    c.trail({98,0,0},{455,0,0},3);

    // Two spans of drawbridge and a stone pivot form one straight run.
    c.plot(G::Bridge,{1010,0,9},438,195,15);
    c.plot(G::Stone,{1630,0,25},257,270,56);
    c.plot(G::Bridge,{2270,0,38},433,171,15);
    c.item(T::Target,{685,0,9});
    c.item(T::Target,{1285,0,9});
    c.item(T::Target,{1775,0,25});
    c.item(T::Target,{2485,0,38});
    c.seed({985,0,9});
    c.seed({1585,0,25});
    c.seed({2185,0,38});
    c.plot(G::Meadow,{3180,0,54},540,755,234);
    c.item(T::Flag,{2890,0,54});
    c.item(T::Bug,{3320,-93,54},{0,324,0},1.35f);
    c.item(T::Heart,{3040,470,54});

    // Curl back over the drawbridge to the two powder magazines.
    seededPad(c,G::Stone,{2910,-1110,197},219);
    seededPad(c,G::Stone,{2610,-1590,322},201);
    seededPad(c,G::Stone,{2800,-2090,458},221);
    c.plot(G::Meadow,{3500,-2240,588},431,357,128);
    c.item(T::Crate,{3330,-2190,588});
    c.item(T::Crate,{3610,-2190,588});
    c.plot(G::Bridge,{4230,-2220,602},322,161,12);
    c.seed({4230,-2220,602});
    c.plot(G::Stone,{4880,-2190,616},375,331,97);
    c.item(T::Crate,{4750,-2260,616});
    c.item(T::Crate,{5030,-2260,616});
    c.item(T::Bee,{4840,-1980,671},{174,0,0},1.52f);
    c.plot(G::Lift,{5150,-1265,572},203,242,45,{117,0,0},1.24f);
    c.seed({5150,-1265,572},{117,0,0},1.24f);

    // A spring on the opposite battlement fires up to the anchor winch.
    c.plot(G::Timber,{3130,1110,155},204,204);
    c.plot(G::Spring,{3130,1110,210},151,151);
    c.seed({3130,1110,264});
    seededPad(c,G::Stone,{3510,1720,668},272);
    c.plot(G::Meadow,{4140,1980,749},342,365,215);
    c.item(T::Bug,{4150,2030,749},{150,0,0},1.44f);
    seededPad(c,G::Timber,{4690,2250,875},202);
    c.plot(G::Stone,{5310,2120,1008},370,399,139);
    c.item(T::Heart,{5510,2210,1008});
    c.plot(G::Lift,{5660,1470,824},203,181,48,{105,0,0},1.32f);
    c.seed({5660,1470,824},{105,0,0},1.32f);
    seededPad(c,G::Stone,{5410,968,626},195);

    // The shorter cut through the sluice joins both parapets at the keep.
    c.plot(G::Lift,{3980,0,190},210,183,46,{0,183,0},1.29f);
    c.seed({3980,0,190},{0,183,0},1.29f);
    seededPad(c,G::Stone,{4490,0,336},205);
    c.plot(G::Meadow,{5120,0,461},398,690,209);
    c.item(T::Flag,{4930,0,461});
    c.item(T::Spikes,{5330,-196,461});
    c.item(T::Spikes,{5330,196,461});
    c.item(T::Heart,{5050,-452,461});
    seededPad(c,G::Stone,{5850,-100,596},211);
    c.plot(G::Lift,{6350,106,726},195,180,46,{0,147,0},1.4f,Pi);
    c.seed({6350,106,726},{0,147,0},1.4f,Pi);
    seededPad(c,G::Stone,{6860,0,876},201);
    const V roof{8130,0,964};
    arena(c,roof);
    c.item(T::Heart,{7970,611,964});
    c.item(T::Heart,{8250,-647,964});

    c.rescue(Job::Dash,{685,0,9},"Storm the Drawbridge",4);
    c.rescue(Job::Crates,{3330,-2190,588},"Raid the Powder Stores",4);
    c.rescue(Job::Slam,{5310,2120,1008},"Drop the Great Anchor");
    c.rescue(Job::Boss,roof,"Untangle the Kraken");
}

static void slopes(Course& c)
{
    c.name = "Snowcap Slopes";
    c.plot(G::Meadow,{0,0,0},620,616,387);
    c.trail({106,0,0},{466,0,0},3);

    // Two launches reach the starting line high above the tree tops.
    c.plot(G::Timber,{906,0,58},205,205);
    c.plot(G::Spring,{906,0,113},156,156);
    c.seed({906,0,163});
    seededPad(c,G::Cloud,{1500,0,565},257);
    seededPad(c,G::Ice,{2010,-250,692},234);
    c.plot(G::Stone,{2320,-740,820},241,241);
    c.plot(G::Spring,{2320,-740,875},163,163);
    c.seed({2320,-740,925});
    c.plot(G::Meadow,{3000,-1160,1345},423,416,293);
    c.item(T::Flag,{2740,-1100,1345});
    c.item(T::StartGate,{3170,-1120,1345});

    // A loop over the ridge brings the stranded skier back to the course
    // just below the gate, with a clear view of the first downhill turn.
    seededPad(c,G::Cloud,{2600,-1810,1440},226);
    seededPad(c,G::Ice,{3000,-2230,1540},222);
    c.plot(G::Meadow,{3660,-2280,1648},373,367,237);
    c.item(T::Heart,{3500,-2100,1648});
    seededPad(c,G::Cloud,{4140,-1760,1420},235);

    // Wide, descending ice floes form a slalom. Snow banks on the two
    // bends restore full ground friction before the next change of line.
    seededPad(c,G::Ice,{3730,-1030,1240},258);
    seededPad(c,G::Ice,{4230,-770,1080},248);
    seededPad(c,G::Ice,{4600,-306,923},255);
    c.plot(G::Meadow,{4840,432,790},475,443,318);
    c.item(T::Flag,{4790,217,790});
    c.seed({4920,674,790});
    seededPad(c,G::Ice,{5040,1180,639},250);
    seededPad(c,G::Ice,{5460,1570,514},249);
    seededPad(c,G::Ice,{6030,1650,391},247);
    c.plot(G::Meadow,{6760,1560,260},436,476,308);
    c.item(T::Heart,{6970,1730,260});
    c.seed({6850,1360,260});

    // The old patrol path cuts across the inside of the S bend. It also
    // connects the bell to the halfway lodge for a return trip uphill.
    c.plot(G::Stone,{5310,-558,850},435,481,158);
    c.item(T::Bug,{5310,-558,850},{0,125,0},1.31f);
    c.plot(G::Meadow,{6230,-380,938},445,562,200);
    c.item(T::Bug,{6100,-445,938},{0,145,0},1.54f);
    c.item(T::Bug,{6360,-315,938},{0,147,0},1.43f,0,Pi);
    c.seed({6230,-772,938});
    c.item(T::Heart,{6200,-26,938});
    seededPad(c,G::Cloud,{6960,-463,779},223);
    seededPad(c,G::Stone,{7400,-327,584},205);

    seededPad(c,G::Ice,{6980,780,336},228);
    seededPad(c,G::Cloud,{7410,421,426},223);
    c.plot(G::Meadow,{8120,146,526},459,521,386);
    c.seed({7820,195,526});
    c.item(T::Bell,{8250,120,526});

    c.rescue(Job::Race,{6600,1540,260},"Snowball Slalom",36);
    c.rescue(Job::Find,{3730,-2370,1648},"Skier Off the Trail");
    c.rescue(Job::Hunt,{5310,-558,850},"Clear the Patrol Path",3);
    c.rescue(Job::Seeds,{4840,432,790},"A Blizzard of Gold",14);
}

static void chalet(Course& c)
{
    c.name = "Clockwork Chalet";
    c.plot(G::Meadow,{0,0,0},617,626,389);
    c.trail({108,0,0},{459,0,0},3);
    seededPad(c,G::Gear,{966,0,80},240,{0,122,0},1.21f);

    // A tilted clock face. From nine o'clock the two arcs climb to three.
    // Only the four quarter hours carry lamps.
    c.plot(G::Meadow,{1740,0,185},345,353,234);
    c.item(T::Flag,{1550,0,185});
    c.item(T::Lamp,{1860,0,185});
    seededPad(c,G::Gear,{1900,-600,293},201);
    seededPad(c,G::Gear,{2340,-1040,402},209);
    c.plot(G::Gear,{2940,-1200,516},272,272);
    c.item(T::Lamp,{2940,-1200,516});
    seededPad(c,G::Gear,{3540,-1040,612},195);
    seededPad(c,G::Gear,{3980,-600,698},201);
    c.plot(G::Meadow,{4140,0,758},352,352,225);
    c.item(T::Lamp,{4200,-181,758});
    c.item(T::Flag,{4070,118,758});
    seededPad(c,G::Gear,{3980,600,630},207);
    seededPad(c,G::Gear,{3540,1040,545},189);
    c.plot(G::Gear,{2940,1200,450},270,270);
    c.item(T::Lamp,{2940,1200,450});
    seededPad(c,G::Gear,{2340,1040,364},194);
    seededPad(c,G::Gear,{1900,600,268},203);
    c.item(T::Bee,{3270,1110,550},{135,161,0},1.38f);

    // Spring past the hour hand to wind the spindle. A swinging minute
    // hand can be boarded from either the spindle or the upper landing.
    c.plot(G::Timber,{2350,0,227},195,195);
    c.plot(G::Spring,{2350,0,282},153,153);
    c.seed({2350,0,332});
    c.plot(G::Gear,{2940,0,682},273,273);
    c.plot(G::Lift,{3540,0,727},191,167,46,{0,173,0},1.54f);
    c.seed({3540,0,727},{0,173,0},1.54f);
    c.item(T::Heart,{4300,200,758});

    // Two levels of the parts store, connected by the counterweight.
    c.plot(G::Lift,{4740,-579,859},197,178,42,{93,0,0},1.46f);
    c.seed({4740,-579,859},{93,0,0},1.46f);
    c.plot(G::Meadow,{5240,-1090,1003},340,320,141);
    c.item(T::Crate,{5110,-1120,1003});
    c.item(T::Crate,{5370,-1120,1003});
    seededPad(c,G::Timber,{5850,-760,1110},207);
    seededPad(c,G::Gear,{4840,139,874},209);
    seededPad(c,G::Gear,{5370,341,1001},198,{0,98,0},1.34f,Pi);
    c.plot(G::Meadow,{6110,260,1108},491,526,236);
    c.item(T::Crate,{5950,495,1108});
    c.item(T::Crate,{6210,495,1108});
    c.item(T::Spikes,{6210,-56,1108});
    c.item(T::Bug,{6060,175,1108},{231,0,0},1.57f);
    c.seed({6370,174,1108});
    seededPad(c,G::Gear,{6880,90,1218},224,{0,147,0},1.44f);
    const V balcony{8090,0,1345};
    arena(c,balcony);
    c.item(T::Heart,{7850,-560,1345});

    c.rescue(Job::Lights,{1860,0,185},"Light the Quarter Hours",4);
    c.rescue(Job::Slam,{2940,0,682},"Wind the Cuckoo Clock");
    c.rescue(Job::Crates,{5110,-1120,1003},"Unbox the Spare Parts",4);
    c.rescue(Job::Boss,balcony,"Defrost the Tin Snowman");
}

static void aurora(Course& c)
{
    c.name = "Aurora Ascent";
    c.plot(G::Meadow,{0,0,0},628,621,383);
    c.trail({117,0,0},{462,0,0},3);
    seededPad(c,G::Glass,{950,-40,103},214,{0,157,0},1.31f);
    seededPad(c,G::Ice,{1470,100,226},221);
    c.plot(G::Meadow,{2170,0,358},440,615,320);
    c.item(T::Flag,{1940,50,358});
    c.item(T::Bug,{2360,-40,358},{0,223,0},1.52f);
    c.seed({2130,-398,358});

    // The aurora doubles back towards the start before curling up and
    // over the first pass. A separate spring route cuts across the bend.
    ringPad(c,G::Glass,{2040,-974,483},220);
    ringPad(c,G::Glass,{1590,-1300,607},211);
    ringPad(c,G::Glass,{1240,-1780,748},204);
    ringPad(c,G::Glass,{1550,-2230,875},210);
    ringPad(c,G::Glass,{2090,-2410,1016},225);
    c.seed({1100,-1780,748});
    c.seed({2090,-2550,1016});
    c.plot(G::Meadow,{2830,-2230,1148},440,440,308);
    c.item(T::Lamp,{2720,-2330,1148});
    c.item(T::Heart,{3020,-2040,1148});
    seededPad(c,G::Ice,{3510,-2000,1254},225);
    seededPad(c,G::Cloud,{3930,-1550,1370},226);
    c.item(T::Bee,{3620,-1710,1370},{131,-109,0},1.62f);

    c.plot(G::Stone,{2940,200,470},213,213);
    c.plot(G::Spring,{2940,200,525},156,156);
    c.seed({2940,200,575});
    c.plot(G::Stone,{3540,420,980},252,252);
    c.item(T::Lamp,{3540,420,980});
    seededPad(c,G::Ice,{4110,485,1104},228);
    c.plot(G::Lift,{4430,-48,1266},211,190,55,{84,0,0},1.33f);
    c.seed({4430,-48,1266},{84,0,0},1.33f);

    // The mail run crests above the clouds. The little spur at its apex
    // is safe to explore with the parcel and returns to the same landing.
    c.plot(G::Meadow,{4300,-820,1450},465,472,307);
    c.item(T::Flag,{4140,-855,1450});
    c.item(T::Parcel,{4530,-887,1450});
    seededPad(c,G::Cloud,{5070,-1060,1540},220,{0,124,0},1.29f);
    seededPad(c,G::Glass,{5620,-1310,1660},202);
    c.plot(G::Stone,{6230,-1170,1765},350,324,139);
    c.seed({6140,-1140,1765});
    c.item(T::Heart,{6390,-1320,1765});
    seededPad(c,G::Cloud,{6440,-1790,1760},204);
    c.plot(G::Stone,{6960,-2150,1840},295,295);
    seededPad(c,G::Ice,{6660,-642,1635},221);
    seededPad(c,G::Cloud,{6810,-120,1490},231,{100,0,0},1.36f);
    c.plot(G::Meadow,{6600,630,1370},484,480,307);
    c.item(T::Flag,{6870,717,1370});
    c.item(T::Spikes,{6380,878,1370});

    // The last spring fires at the summit. The drifting shelf on its
    // inside edge is a stepped alternative for the trip back down.
    c.plot(G::Stone,{7380,830,1390},215,215);
    c.plot(G::Spring,{7380,830,1445},161,161);
    c.seed({7380,830,1495});
    seededPad(c,G::Cloud,{7500,180,1620},232,{88,0,0},1.18f);
    c.plot(G::Meadow,{8150,720,1830},443,477,356);
    c.item(T::Lamp,{7940,969,1830});
    c.seed({7920,633,1830});
    c.item(T::Bell,{8250,681,1830});

    c.rescue(Job::Rings,{2040,-974,483},"Thread the Aurora",5);
    c.rescue(Job::Lights,{2720,-2330,1148},"Three Stars to Guide You",3);
    c.rescue(Job::Parcel,{6530,493,1370},"Cloud Nine Air Mail");
    c.rescue(Job::Find,{7000,-2180,1840},"A Wish on a Snowflake");
}

static void crown(Course& c)
{
    c.name = "Glacier Crown";
    c.plot(G::Meadow,{0,0,0},640,642,418);
    c.trail({128,0,0},{476,0,0},3);
    seededPad(c,G::Ice,{949,-20,121},226);
    seededPad(c,G::Ice,{1460,140,242},215,{0,127,0},1.42f);
    c.plot(G::Meadow,{2200,0,370},462,670,295);
    c.item(T::Flag,{1990,40,370});
    c.item(T::Bug,{2360,-178,370},{0,187,0},1.57f);

    // Three points of the crown, each with a seal. The western ridge is
    // a series of rising ice steps, then a crystal crossing to the keep.
    seededPad(c,G::Ice,{2070,-1070,498},213);
    seededPad(c,G::Ice,{2160,-1620,685},206);
    seededPad(c,G::Ice,{2600,-2010,845},209);
    c.plot(G::Stone,{3210,-2150,1002},340,331,192);
    c.item(T::Plate,{3210,-2150,1002});
    c.item(T::Heart,{3390,-2290,1002});
    seededPad(c,G::Glass,{3790,-1810,1103},212,{0,88,0},1.41f);
    seededPad(c,G::Ice,{4010,-1270,1185},216);

    // A launch on the eastern ridge trades a long ascent for a moving
    // descent. The last shelf lands beside the second palace guard.
    c.plot(G::Timber,{2110,1050,500},212,212);
    c.plot(G::Spring,{2110,1050,555},150,150);
    c.seed({2110,1050,605});
    seededPad(c,G::Cloud,{2460,1680,1006},240);
    c.plot(G::Stone,{3020,2050,1165},322,304,213);
    c.item(T::Plate,{3020,2050,1165});
    seededPad(c,G::Glass,{3590,1950,1285},202,{0,121,0},1.44f,Pi);
    seededPad(c,G::Ice,{4090,1570,1220},216);
    c.plot(G::Ice,{4350,1100,1080},206,206);

    // A narrow cut through the ice lets wall kickers bypass either ridge
    // or return to the lower fork without retracing the outside steps.
    c.plot(G::Stone,{3070,0,499},320,595,105);
    c.plot(G::Wall,{3100,-350,1045},296,185,18);
    c.plot(G::Wall,{3100,350,1045},296,185,18);
    c.seed({3070,0,499});
    c.seed({3100,-350,1045});
    c.seed({3100,350,1045});
    c.plot(G::Meadow,{4190,0,1100},622,777,306);
    c.item(T::Flag,{3850,0,1100});
    c.item(T::Bug,{4260,-348,1100},{211,0,0},1.5f);
    c.item(T::Bug,{4260,367,1100},{211,0,0},1.64f,0,Pi);
    c.item(T::Heart,{4040,555,1100});
    c.item(T::Spikes,{4550,-150,1100});
    c.seed({4610,108,1100});

    // Two ways to the central jewel. The ice stair favors double jumps,
    // while the spring sends the player over the tip to the far ledge.
    seededPad(c,G::Ice,{5100,182,1265},220);
    seededPad(c,G::Ice,{5600,20,1450},209);
    c.plot(G::Stone,{4850,-965,1135},218,218);
    c.plot(G::Spring,{4850,-965,1190},154,154);
    c.seed({4850,-965,1240});
    seededPad(c,G::Cloud,{5440,-1140,1640},230);
    seededPad(c,G::Glass,{5940,-785,1810},207);
    c.plot(G::Stone,{6260,0,1630},427,499,170);
    c.item(T::Plate,{6050,-50,1630});
    c.item(T::Bug,{6270,45,1630},{0,134,0},1.57f);
    seededPad(c,G::Ice,{6975,0,1680},219,{0,155,0},1.45f);
    const V summit{8170,0,1730};
    arena(c,summit);
    c.item(T::Heart,{7890,-610,1730});
    c.item(T::Heart,{8300,654,1730});

    c.rescue(Job::Hunt,{2360,-178,370},"Thaw the Palace Guard",4);
    c.rescue(Job::Plates,{3210,-2150,1002},"Three Jewels of the Crown",3);
    c.rescue(Job::Seeds,{4610,108,1100},"Gold Under the Ice",14);
    c.rescue(Job::Boss,summit,"Mammoth on the Mountain");
}
} // namespace tide_layout

void tideCourse(Course& c, int index)
{
    if (index < 3 || index > 11) return;
    c.start = {-140,0,0};
    switch (index)
    {
        case 3:  tide_layout::ciderworks(c); break;
        case 4:  tide_layout::cove(c); break;
        case 5:  tide_layout::docks(c); break;
        case 6:  tide_layout::grotto(c); break;
        case 7:  tide_layout::fort(c); break;
        case 8:  tide_layout::slopes(c); break;
        case 9:  tide_layout::chalet(c); break;
        case 10: tide_layout::aurora(c); break;
        case 11: tide_layout::crown(c); break;
    }
}
} // namespace garden
