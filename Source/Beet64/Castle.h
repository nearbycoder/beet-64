#pragma once
#include "Garden.h"

namespace garden
{
constexpr float GateX = 4480;
constexpr float HallEnd = 14680;
constexpr float HallHeight = 107;
constexpr float HallHalf = 1580;
constexpr float GalleryEdge = 4430;
constexpr float DoorHalf = 343;
constexpr float RoomPitch = 3280;
constexpr float WingX(int wing) { return GateX + 1800 + (wing/2)*RoomPitch; }
constexpr float Side(int wing) { return wing%2==0 ? -1.f:1.f; }
constexpr V Door(int wing) { return {WingX(wing),Side(wing)*HallHalf,HallHeight}; }
const char* wingName(int wing);
const char* courseName(int course);
void buildCastle(Course& c);
void tideCourse(Course& c,int index);
void summitCourse(Course& c,int index);
}
