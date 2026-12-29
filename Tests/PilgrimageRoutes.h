#pragma once
#include "PilgrimagePilot.h"

namespace pilgrimage
{
// One uninterrupted trip from spawn to bell on each map. Coordinates are
// authored XY centers in centimetres. Jump to a moving pad's resting center
// and the pilot will lead it. A spring is always followed by a flight.
inline std::vector<Leg> route(int index)
{
    switch(index+1)
    {
    case 1: // Sunwheel Farm
        return {
            walk(1320,0), walk(1510,-460), jump(1510,-892), jump(1780,-1320),
            jump(2170,-1500), walk(2370,-1510), walk(2530,-1820), walk(2550,-1370),
            jump(3010,-950), jump(3190,-437), walk(3190,0), jump(2610,0), jump(1940,-110),
            // Land slightly upstage on the cap to catch the airborne seed.
            walk(1630,495), spring(1644,930), fly(1950,1660), walk(1870,1380),
            jump(2630,1120), jump(3110,490), smash(3480,176), walk(3800,0),
            jump(4240,0), jump(4710,0), walk(5120,0), walk(5170,-270),
            walk(5520,-270), bell()
        };
    case 2: // Honeycomb Heights
        return {
            walk(470,0), jump(927,-120), jump(1505,40), jump(2080,0), walk(2320,242),
            smash(2320,-272), walk(2220,-430), jump(2220,-1030), jump(2560,-1500),
            jump(3090,-1550), walk(3240,-1670), walk(3360,-1400), jump(3590,-945),
            jump(3740,-357), walk(3730,-25), walk(3580,0), jump(3080,0), jump(3730,-25),
            walk(4150,115), jump(4660,-102), jump(5160,70), jump(4660,-102),
            jump(4150,115), walk(3790,476), spring(3790,906), fly(3950,1570),
            jump(4510,1750), jump(5010,1690), walk(5260,1540), walk(5280,1340),
            jump(5490,844), jump(5630,10), walk(6010,10), fight(), bell()
        };
    case 3: // Moonglow Marsh
        return {
            walk(428,0), walk(247,240), walk(428,0), jump(908,-90), jump(1510,65),
            jump(2110,0), walk(2230,419), jump(2210,1130), jump(2655,1560),
            jump(3205,1870), jump(3660,1710), walk(3840,1710), jump(4060,1010),
            jump(3860,378), walk(3810,-42), walk(3620,0), jump(3080,0), jump(2500,0),
            walk(2130,-395), spring(2150,-1030), fly(2470,-1700), jump(3100,-1850),
            jump(3660,-1910), smash(3780,-1810), walk(3800,-1630), jump(3940,-1080),
            jump(3720,-274), walk(4200,-215), jump(4690,-215), spring(5210,20),
            fly(5820,160), jump(6330,0), walk(6830,0), bell()
        };
    case 4: // Crimson Ciderworks
        return {
            walk(1320,0), smash(1590,263), walk(1850,440), walk(1850,897), walk(1850,1510),
            smash(2150,1510), walk(2460,1510), smash(2790,1510), walk(3010,1510),
            jump(3520,1190), jump(3520,458), walk(3380,0), jump(2880,0), jump(2360,0),
            jump(1650,0), walk(1450,-473), jump(1450,-1000), jump(1700,-1470),
            jump(2220,-1700), jump(2850,-1590), smash(2850,-1590), walk(3000,-1430),
            jump(3420,-1040), jump(3380,-408), walk(3380,0), walk(3890,55),
            walk(3870,443), spring(4140,1010), fly(4690,1300), jump(5200,1320),
            walk(5420,1250), jump(5530,525), jump(5480,-10), jump(4900,-192),
            jump(4370,-65), jump(4900,-192), jump(5480,-10), jump(6050,0), fight(), bell()
        };
    case 5: // Coral Cove
        return {
            walk(459,0), jump(944,0), jump(1490,53), jump(2030,0), walk(2250,-404),
            jump(2400,-950), jump(2780,-1380), walk(2810,-1235), jump(3310,-1550),
            walk(3310,-1710), jump(3850,-1370), walk(3800,-1225), jump(4280,-944),
            jump(4350,-134), jump(3650,53), jump(3040,-50), jump(2250,0),
            walk(2080,442), spring(2080,973), fly(2500,1550), jump(3000,1910),
            jump(3720,2070), walk(3800,1740), jump(4170,1280), jump(4660,975),
            jump(4530,398), walk(4830,55), jump(5400,120), jump(5890,410),
            jump(6130,970), jump(6470,1510), jump(7050,1610), jump(7520,1320),
            jump(8000,1130), walk(8150,1060), bell()
        };
    case 6: // Driftwood Docks
        return {
            walk(1340,0), hunt(1630,-310), jump(1640,-858), jump(1850,-1360),
            jump(2260,-1610), hunt(2510,-1610), walk(2920,-1610), walk(4000,-1610),
            hunt(4350,-1620), jump(4680,-950), jump(4900,-468), jump(5040,168),
            walk(4610,130), jump(3950,140), jump(3230,0), jump(2490,-110), jump(1750,0),
            walk(1670,243), walk(1600,859), walk(1600,1490), dash(1910,1490),
            dash(2460,1490), dash(3030,1490), dash(3580,1490), walk(3830,1490),
            jump(4330,1060), jump(4750,513), walk(5270,344), jump(5780,340),
            jump(6240,0), jump(6790,0), fight(), bell()
        };
    case 7: // Pearlglass Grotto
        return {
            walk(470,0), jump(930,0), jump(1450,-88), jump(2080,0), walk(2300,-350),
            walk(2420,0), walk(3070,0), walk(2420,0), walk(2450,-618), jump(2450,-1260),
            jump(2890,-1570), walk(2920,-1710), jump(3440,-1480), walk(3590,-1460),
            jump(3720,-1000), jump(3070,-365), jump(3070,365), jump(2470,628),
            spring(2470,1260), fly(3020,1540), jump(3590,1690), jump(3910,918),
            jump(3940,0), jump(4430,0), walk(4510,-355), jump(4860,-990), smash(4860,-990),
            jump(5460,-1300), smash(5460,-1300), jump(6040,-1050), smash(6040,-1050),
            jump(6610,-823), jump(7110,-525), jump(7120,256), jump(6840,765),
            jump(6240,1040), jump(5660,728), jump(5260,315), jump(5660,728),
            jump(6240,1040), jump(6840,765), jump(7120,256), jump(7520,-30), walk(7770,-70), bell()
        };
    case 8: // Anchorfall Fort
        return {
            dash(685,0), dash(1285,0), dash(1775,0), dash(2485,0), walk(2890,0),
            walk(2910,-554), jump(2910,-1110), jump(2610,-1590), jump(2800,-2090),
            jump(3470,-2190), smash(3470,-2190), walk(4230,-2220), smash(4890,-2260),
            walk(5100,-2150), jump(5150,-1265), jump(5050,-452), walk(4930,0),
            jump(4490,0), jump(3980,0), jump(3420,0), walk(3130,484), spring(3130,1110),
            fly(3510,1720), jump(4140,1980), jump(4690,2250), jump(5310,2120),
            smash(5310,2120), jump(5660,1470), jump(5410,968), jump(5120,411),
            walk(5110,0), walk(5420,0), jump(5850,-100), jump(6350,106), jump(6860,0), jump(7430,0),
            fight(), bell()
        };
    case 9: // Snowcap Slopes
        return {
            walk(466,0), spring(906,0), fly(1500,0), jump(2010,-250), spring(2320,-740),
            fly(2740,-1100), jump(2600,-1810), jump(3000,-2230), jump(3730,-2370),
            jump(4140,-1760), jump(3730,-1030), jump(3170,-1120), jump(3730,-1030),
            jump(4230,-770), jump(4600,-306), jump(4790,217), walk(4920,674),
            jump(5040,1180), jump(5460,1570), jump(6030,1650), jump(6600,1540),
            walk(6850,1360), jump(6980,780), jump(7410,421), jump(7400,-327), jump(6960,-463),
            jump(6230,-772), hunt(6360,-315), hunt(6100,-445), walk(5980,-495),
            jump(5500,-558), hunt(5310,-558), jump(6100,-445), walk(6430,-430),
            jump(6960,-463), jump(7400,-327), jump(7820,195), bell()
        };
    case 10: // Clockwork Chalet
        return {
            walk(459,0), jump(966,0), jump(1550,0), walk(1860,0), jump(1900,-600),
            jump(2340,-1040), jump(2940,-1200), jump(3540,-1040), jump(3980,-600),
            jump(4200,-181), walk(4070,118), jump(3980,600), jump(3540,1040),
            jump(2940,1200), jump(2340,1040), jump(1900,600), jump(1860,0),
            spring(2350,0), fly(2940,0), smash(2940,0), jump(3540,0), jump(4200,-181),
            jump(4740,-579), jump(5240,-1120), smash(5240,-1120), jump(5850,-760),
            jump(5790,0), smash(6080,495), walk(5760,375), jump(5370,341), jump(4840,139),
            jump(5370,341), jump(5920,370), walk(6370,174), jump(6880,90), jump(7390,0),
            fight(), bell()
        };
    case 11: // Aurora Ascent
        return {
            walk(462,0), jump(950,-40), jump(1470,100), jump(1940,50), walk(2130,-398),
            jump(2040,-974), jump(1590,-1300), jump(1240,-1780), walk(1100,-1780),
            jump(1550,-2230), jump(2090,-2410), walk(2090,-2550), jump(2720,-2330),
            jump(3510,-2000), jump(3930,-1550), jump(4140,-855), jump(4430,-48),
            jump(4110,485), jump(3540,420), spring(2940,200), fly(3540,420),
            jump(4110,485), jump(4430,-48), jump(4280,-619), walk(4530,-887),
            jump(5070,-1060), jump(5620,-1310), jump(6140,-1140), jump(6440,-1790),
            jump(7000,-2180), jump(6440,-1790), jump(6230,-1170), jump(6660,-642),
            jump(6810,-120), jump(6530,493), walk(6870,717), spring(7380,830),
            fly(7500,180), jump(7920,633), walk(7940,969), bell()
        };
    case 12: // Glacier Crown
        return {
            walk(476,0), jump(949,-20), jump(1460,140), jump(1990,40), hunt(2360,-178),
            walk(2070,-495), jump(2070,-1070), jump(2160,-1620), jump(2600,-2010),
            jump(3210,-2150), smash(3210,-2150), jump(3790,-1810), jump(4010,-1270),
            jump(3850,-442), walk(3850,0), jump(3100,-350), jump(3100,350), jump(3070,0),
            jump(2360,0), walk(2110,490), spring(2110,1050), fly(2460,1680),
            jump(3020,2050), smash(3020,2050), jump(3590,1950), jump(4090,1570),
            jump(4350,1100), jump(4040,555), hunt(4260,367), hunt(4260,-348),
            walk(4280,80), walk(4610,108), jump(5100,182), jump(5600,20),
            jump(6050,-50), smash(6050,-50), hunt(6270,45), jump(5600,20), jump(5100,182),
            jump(4610,108), walk(4300,65), walk(4300,-499), spring(4850,-965),
            fly(5440,-1140), jump(5940,-785), jump(6260,0), jump(6975,0), jump(7470,0),
            fight(), bell()
        };
    case 13: // Cactus Caravan
        return {
            walk(100,0), smash(210,342), walk(275,0), walk(565,0), jump(995,0), jump(1540,-115),
            jump(2170,-100), smash(2540,290), walk(2720,-220), jump(3210,-345),
            jump(3720,-475), jump(4235,-350), jump(4810,-235), jump(4235,-350),
            jump(3720,-475), jump(3870,-1130), jump(3770,-1625), jump(3335,-2060),
            jump(2840,-2330), smash(2780,-2030), smash(2530,-2290), jump(1950,-1975),
            jump(1610,-1520), jump(1810,-1000), jump(2260,-487), walk(2640,325),
            jump(3000,783), jump(3390,1250), jump(3810,1680), smash(4070,1730),
            jump(4730,1460), jump(5090,935), jump(5110,60), walk(5280,-170),
            jump(5810,-145), jump(6300,140), jump(6810,330), jump(7280,350),
            walk(7510,350), smash(7530,620), bell()
        };
    case 14: // Copper Canyon
        return {
            walk(600,0), hunt(395,-245), walk(535,0), walk(1530,0), walk(2630,0),
            hunt(3020,-20), walk(2920,0), walk(2250,0), climb(2250,-386),
            walk(2420,-396), smash(2040,-380), jump(2370,396), jump(2060,998),
            jump(1600,1540), walk(1870,1620), jump(2540,1680), jump(3090,1530),
            jump(3490,1100), jump(3650,530), jump(3600,0), jump(4050,-290),
            jump(4390,-790), hunt(4770,-1100), smash(4330,-1360), jump(3700,-1510),
            jump(3140,-1470), jump(2650,-1130), jump(3140,-1470), jump(3700,-1510),
            jump(4270,-1640), jump(4270,-2130), jump(4360,-2670), jump(5010,-3050),
            smash(5010,-3050), hunt(5100,-2780), jump(5490,-2280), jump(5810,-1620),
            jump(5365,-1190), jump(5810,-1620), jump(6320,-1570), fight(), bell()
        };
    case 15: // Kilnside Crossing
        return {
            // Skirt the start gate for the freight line and chimney. Return
            // for a timed run through the kiln with the high rings.
            walk(-81,265), dash(340,265), walk(290,0), walk(565,0), jump(1020,15),
            jump(1550,310), jump(2120,0), dash(2470,375), walk(2740,448),
            jump(3210,500), jump(3720,805), jump(4250,955), jump(4780,720),
            jump(5340,170), dash(5650,460), walk(5620,820), walk(5300,-185),
            jump(4850,-470), jump(4290,-670), jump(3750,-690), spring(3630,-1260),
            fly(3370,-1890), jump(2860,-2250), jump(2070,-2060), jump(1880,-1470),
            jump(2240,-997), jump(2370,-415), jump(1530,-280), jump(1020,15),
            jump(565,0), walk(120,0), walk(565,0), jump(1020,15), jump(1530,-280),
            jump(2210,-205), walk(2660,-394), jump(3210,-450), jump(3750,-690),
            jump(4290,-670), jump(4850,-470), jump(5300,-175), walk(5620,820),
            jump(5790,1360), jump(6310,1640), jump(6830,1620), walk(7010,1870),
            dash(7180,1450), walk(7250,1390), jump(7620,1060), jump(7840,510),
            jump(8050,70), walk(8110,-140), bell()
        };
    case 16: // Caldera Crucible
        return {
            walk(510,0), smash(320,-270), walk(510,0), jump(950,0), jump(1470,-35),
            jump(2050,0), walk(2440,0), spring(2900,0), fly(3490,0), smash(3830,0),
            walk(3800,-310), jump(3800,-1020), jump(3800,-310), walk(3800,310),
            jump(3800,998), jump(3430,1640), walk(3110,1720), jump(2580,1520),
            jump(2260,1030), jump(2200,474), walk(2200,-450), jump(2200,-1010),
            jump(2470,-1760), smash(2470,-1760), walk(2760,-1510), jump(3300,-1880),
            jump(3850,-2050), jump(4640,-2150), jump(4900,-1350), jump(5200,-875),
            jump(5090,0), jump(4490,0), jump(5090,0), smash(5570,285),
            jump(5540,905), jump(5430,1580), jump(4720,1750), smash(4650,1890),
            walk(4240,1810), walk(3780,1810), walk(4550,1810), jump(5310,1580),
            jump(5540,905), jump(5550,239), walk(5700,0), spring(6270,40),
            fly(6910,-50), jump(7470,0), fight(), bell()
        };
    case 17: // Breezeflower Bluffs
        return {
            walk(850,0), spring(1300,0), fly(1920,0), jump(2500,0), walk(2880,225),
            walk(2680,616), jump(2680,1180), jump(2220,1570), jump(1610,1680),
            jump(1030,1430), walk(915,1170), jump(1280,865), jump(1710,555), jump(1920,0),
            jump(2500,0), walk(2580,-557), jump(2620,-1170), jump(2940,-1660),
            jump(3440,-1940), jump(3990,-1750), jump(4310,-1240), jump(4400,-462),
            walk(4550,-120), walk(5040,-200), walk(4820,219), jump(4820,915),
            jump(4270,1160), jump(3760,905), jump(3310,365), walk(3100,0), walk(3390,0),
            spring(3900,-60), fly(4550,-120), walk(5040,-200), jump(5660,-285),
            jump(6160,-80), jump(6660,235), jump(7250,397), walk(7400,140), bell()
        };
    case 18: // Zephyr Armada
        return {
            walk(1540,0), walk(1590,-300), jump(1590,-795), jump(1300,-1300),
            jump(1340,-1690), dash(1360,-1940), walk(1880,-1750), hunt(2430,-1950),
            walk(1330,-2160), spring(1330,-2710), fly(1940,-2920), jump(2610,-2820),
            jump(3070,-2390), jump(3420,-1850), jump(3590,-1270), jump(3290,-780),
            jump(3170,0), hunt(2840,0), walk(2490,0), dash(2120,0), walk(2850,0),
            walk(2850,269), jump(2850,825), jump(3380,1100), jump(3450,1590),
            hunt(3680,1810), walk(4090,1990), dash(4450,1780), walk(4650,2050),
            jump(4650,2630), jump(5180,2910), jump(5760,2710), jump(6000,2260),
            dash(5970,2060), walk(6010,1880), jump(6050,1220), jump(6130,475),
            hunt(6120,180), walk(5580,130), jump(4990,105), jump(4490,-90),
            jump(3950,0), jump(4490,-90), jump(4990,105), jump(5580,130),
            walk(6200,150), jump(6820,110), jump(7400,140), fight(), bell()
        };
    case 19: // Thunderhead Circuit
        return {
            walk(505,0), jump(960,0), jump(1490,-45), jump(2130,-40), walk(2440,-430),
            jump(2410,-1110), jump(2650,-1660), jump(3190,-1930), jump(3770,-2000),
            jump(4350,-1980), jump(4910,-1770), jump(5310,-1290), jump(5540,-550),
            walk(5540,235), jump(5540,780), jump(5370,1320), jump(4980,1750),
            jump(4430,1950), jump(3870,2020), jump(3300,1920), jump(2770,1570),
            jump(2240,961), jump(2240,200), walk(2610,0), jump(3200,0), smash(3200,0),
            jump(3660,-507), jump(4110,-240), smash(4110,-240), jump(4660,10),
            jump(4110,-240), spring(3940,635), fly(4580,648), jump(4020,1210),
            smash(4020,1210), spring(3940,635), fly(4580,648), jump(4660,10),
            jump(5250,-150), walk(5870,-156), jump(6400,-180), jump(6940,45),
            jump(7520,-155), jump(8100,-189), bell()
        };
    case 20: // Stormspire
        return {
            walk(540,0), jump(990,0), jump(1510,120), jump(1900,540), jump(2040,1140),
            jump(2540,1470), jump(3080,1650), walk(3510,1910), jump(4010,1340),
            jump(3810,821), walk(3630,405), walk(3670,45), walk(4740,100),
            walk(4380,100), climb(4380,-283), walk(4680,-280), smash(4150,-283),
            jump(4130,495), walk(4570,480), jump(3610,465), jump(3150,870),
            jump(2900,355), jump(2820,-260), jump(3010,-920), jump(3650,-1530),
            jump(4360,-1720), jump(4900,-1500), jump(5420,-1200), spring(5700,-630),
            fly(5220,115), jump(5700,90), jump(6240,295), jump(6760,70),
            jump(7315,95), fight(), bell()
        };
    case 21: // Moonbell Woods
        return {
            walk(545,0), smash(305,-275), walk(545,0), jump(935,0), jump(1450,-285),
            jump(1800,-755), jump(1990,-1330), walk(2120,-1840), spring(2200,-2390),
            fly(2810,-2670), jump(3420,-2720), jump(3900,-2660), smash(3920,-2520),
            smash(4230,-2590), hunt(4110,-2270), jump(4750,-1960), jump(5020,-1410),
            jump(5300,-940), jump(5640,-470), jump(6100,-225), hunt(6300,-120),
            walk(5950,0), jump(5640,-470), jump(4820,-185), jump(4300,115),
            jump(3720,470), walk(3400,515), smash(3290,900), jump(2870,1210),
            jump(2410,1520), hunt(2300,1530), smash(2020,1450), jump(1430,1470),
            jump(900,1250), jump(450,890), jump(340,335), walk(545,0),
            jump(935,0), jump(1450,-285), jump(1800,-755), jump(1990,-1330),
            walk(2300,-1530), jump(2890,-1140), jump(3160,-630), jump(3390,-62),
            jump(3400,515), walk(3810,982), jump(4050,1350), jump(4550,1640),
            jump(5110,1770), jump(5690,1700), hunt(6020,1940), walk(6100,1480),
            jump(6330,900), jump(6300,335), walk(6560,0), jump(7110,0), jump(7790,160),
            smash(7790,375), bell()
        };
    case 22: // Lantern Labyrinth
        return {
            walk(1540,0), hunt(1770,-810), walk(1830,-1590), walk(1830,-2020),
            walk(2900,-2020), jump(3130,-2580), jump(3680,-2830), jump(4370,-2950),
            jump(5170,-2580), jump(5655,-2450), jump(5460,-1870), walk(5310,-490),
            walk(5310,-1030), walk(4970,-1040), walk(4530,-935), walk(4570,-480),
            walk(4570,0), walk(3600,0), walk(2700,0), walk(2625,455), walk(2700,930),
            walk(2240,970), walk(1860,970), walk(1860,535), spring(1610,1120),
            fly(2200,1360), jump(2710,1490), jump(3600,1300), jump(3940,365),
            jump(3650,-365), smash(3650,-365), jump(3000,-1300), jump(2290,-1660),
            smash(2290,-1660), jump(3000,-1300), jump(3650,-365), jump(3940,365),
            jump(3600,1300), walk(4350,1300), jump(4910,1640), smash(4910,1640),
            jump(5550,1540), walk(5600,0), jump(6250,0), jump(6750,0),
            jump(7350,0), fight(), bell()
        };
    case 23: // Starlight Steps
        return {
            // Cover the outer staircase before racing around the inner arc.
            walk(-74,-285), dash(310,-285), walk(280,0), walk(575,0), jump(1020,0),
            jump(1530,115), jump(1980,465), jump(2330,1010), walk(2210,1320),
            dash(2570,1320), walk(2810,1090), spring(3280,1090), fly(3790,875),
            jump(4310,1120), dash(4690,859), walk(4280,1300), jump(4330,1850),
            jump(3960,2280), jump(3390,2500), jump(2830,2340), jump(2500,1900),
            jump(2510,1110), jump(1980,465), jump(1530,115), jump(1020,0),
            jump(575,0), walk(130,0), walk(575,0), jump(1020,0), jump(1530,115),
            jump(1980,465), jump(2510,1110), jump(3000,420), jump(2840,-145),
            jump(3060,-675), jump(3580,-910), jump(3770,-1510), jump(3750,-2090),
            jump(4090,-2480), dash(4240,-2650), walk(4470,-2510), jump(4960,-2330),
            jump(5280,-1820), jump(5390,-1190), jump(6030,-940), jump(5390,-1190),
            jump(4660,-600), jump(4130,-870), jump(4660,-600), jump(4820,-85),
            jump(4690,742), walk(4790,1060), jump(5350,1110), jump(5900,910),
            jump(6460,620), jump(7050,445), dash(7350,130), bell()
        };
    case 24: // The Graft Throne
        return {
            walk(545,0), hunt(450,-245), walk(545,0), jump(1010,0), jump(1530,-120),
            jump(2070,100), jump(2640,0), hunt(3010,-340), walk(2660,-590),
            jump(2660,-1160), jump(2930,-1690), jump(3470,-2270), smash(3470,-2270),
            hunt(3750,-2020), jump(4270,-1860), jump(4720,-1440), jump(5320,-1090),
            jump(4720,-1440), spring(4260,-940), fly(4330,-305), jump(3980,230),
            jump(4480,760), jump(3960,905), jump(3460,500), jump(3120,445),
            jump(3150,1190), jump(3540,1640), jump(3800,2160), jump(4310,2560),
            hunt(4450,2270), smash(4670,2570), jump(5230,2110), jump(5440,1550),
            jump(5500,1010), jump(5450,350), jump(5190,0), hunt(5310,0),
            walk(4710,0), jump(4240,0), jump(3700,0), jump(4240,0), jump(4710,0),
            walk(5190,0), climb(5190,-354), smash(4990,-354), jump(5450,350),
            jump(6150,0), jump(6710,0), jump(7310,0), fight(), bell()
        };
    default: throw std::runtime_error("no route");
    }
}
}
