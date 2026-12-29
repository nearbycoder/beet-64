#pragma once

// The fixed-step game rules have no renderer dependency. Tests drive the exact
// same collision, input buffering and course logic as the Unreal pawn.
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <vector>

namespace garden
{
constexpr float Step = 1.f / 120;
constexpr float Pi = 3.14159265f;
constexpr int CourseCount = 24;
constexpr int WingCount = 6;
constexpr int Hub = CourseCount;
constexpr float WaterZ = -245;
constexpr float PlayerRadius = 26;

struct V
{
    float x = 0, y = 0, z = 0;
    constexpr V() = default;
    constexpr V(float X, float Y, float Z = 0) : x(X), y(Y), z(Z) {}
    V operator+(V b) const { return {x+b.x, y+b.y, z+b.z}; }
    V operator-(V b) const { return {x-b.x, y-b.y, z-b.z}; }
    V operator*(float s) const { return {x*s, y*s, z*s}; }
    V& operator+=(V b) { return *this = *this + b; }
    float dot(V b) const { return x*b.x + y*b.y + z*b.z; }
    float size() const { return std::sqrt(dot(*this)); }
    V flat() const { return {x,y,0}; }
    V unit() const { const float d = size(); return d > 0.00001f ? (*this)*(1/d) : V{}; }
};

enum class Ground : uint8_t { Meadow, Timber, Bridge, Lily, Spring, Hive, Lift, Cloud, Stone, Wall,
    Ice, Ember, Gear, Raft, Glass, Sand, Floor };
enum class Thing : uint8_t { Seed, Bloom, Switch, Flag, Bell, Heart, Bug, Bee, Spikes, Sign, Crate, Painting, Ink,
    Ring, Lamp, Plate, StartGate, Parcel, Target, Key, Door };
enum class Job : uint8_t { Find, Slam, Seeds, Crates, Hunt, Rings, Lights, Plates, Race, Parcel, Dash, Boss };
struct Mission
{
    Job kind = Job::Find;
    V p;
    const char* name = "";
    int amount = 1;
};
enum class Cue : uint8_t { Jump, Spin, Dash, Pound, Land, Spring, Collect, Bloom, Press, Flag, Hit,
                           Break, Defeat, Heal, Fall, Reset, Locked, Clear, StepDust, Kick, Portal, Ink,
                           ClaimKey, OpenDoor, Sealed, Challenge, RaceLost, BossWake, BossHit, Stun, Fire };
struct Block
{
    V p, half;
    int door=-1;
    float distance(V point, V* normal=nullptr) const;
};

struct Plot
{
    V p;                      // Center of the walkable top
    V extent;                 // Half-widths and depth
    float corner = 0;
    Ground kind = Ground::Meadow;
    V travel;
    float rate = 0, phase = 0;
    V at(float time) const { return rate == 0 ? p : p + travel * std::sin(rate*time + phase); }
    float distance(V point, float time, V* normal = nullptr) const;
    bool solid() const { return kind==Ground::Meadow || kind==Ground::Stone || kind==Ground::Timber || kind==Ground::Wall; }
};

struct Item
{
    Thing type;
    V p;                       // Base of the model, in course space
    int value = 0;             // A stable pickup bit, checkpoint index or sign ID
    V travel;
    float rate = 0, phase = 0;
    bool gone = false;
    float timer = 0;
    V at(float time) const { return rate == 0 ? p : p + travel * std::sin(rate*time + phase); }
};

struct Course
{
    const char* name = "";
    V start;
    Mission jobs[4];
    std::vector<Plot> plots;
    std::vector<Item> items;
    std::vector<Block> blocks;
    int seeds = 0;
    int blooms = 0;
    int flags = 0;
    void plot(Ground kind, V center, float halfX, float halfY, float corner = -1, V travel = {}, float rate = 0, float phase = 0);
    void item(Thing type, V p, V travel = {}, float rate = 0, int value = 0, float phase = 0);
    void seed(V p, V travel = {}, float rate = 0, float phase = 0);
    void trail(V from, V to, int count, float arc = 0);
    void rescue(Job kind, V p, const char* title, int amount = 1);
    float floor(V point, float time, int* plotId = nullptr, float margin = 0) const;
    const Item* find(Thing type, int value = 0) const;
};
Course makeCourse(int course);

struct Progress
{
    uint32_t seeds = 0;
    uint8_t blooms = 0;
    uint8_t flag = 0;
    bool cleared = false;
    int seedCount() const;
    int bloomCount() const;
};

struct Input
{
    V dir; // World-space direction, clamped to a unit disk
    bool jump = false, jumpHeld = false, dash = false, pound = false;
};

struct Event { Cue cue; V p; int arg; };

enum class Phase : uint8_t { Idle, Aim, Rush, Rise, Crash, Shoot, Dazed, Recoil, Gone };
struct Hazard
{
    V p, velocity;
    float radius=0, speed=0, ttl=0;
};
struct Boss
{
    int id=-1, health=0, full=0, cycle=0;
    V home, p, facing{-1,0}, origin, target;
    float timer=0, duration=0;
    Phase phase=Phase::Idle;
    std::vector<Hazard> attacks;
    bool alive() const { return id>=0 && health>0; }
    bool active() const { return alive() && phase!=Phase::Idle; }
    bool major() const { return id%2==1; }
    float progress() const { return duration<=0 ? 0 : 1-timer/duration; }
    void enter(Phase state,float seconds);
};

struct Player
{
    V p, velocity, facing{1,0}, dashDir;
    int hp = 3, floorId = -1, combo = 0;
    float grace = 0, buffer = 0, dash = 0, dashWait = 0, pound = 0, spin = 0, hurt = 0;
    float invulnerable = 0, squash = 0, stepClock = 0, landTime = 10, downTime = 0;
    bool canSpin = true, canDash = true;
    V wallNormal;
    float wallTime = 0, kickTime = 0, minSpinDelay = 0, dashBuffer = 0;
    bool sliding = false;
    bool grounded() const { return floorId >= 0; }
};

struct Game
{
    int index = 0;
    Course level;
    Progress progress;
    Player beet;
    Boss boss;
    std::vector<Event> events;
    float time = 0, lockNotice = 0, respawn = 0;
    bool won = false;
    int portal = -1;
    int keys=0, wards=0;
    float doors[WingCount]={};
    int counts[4]={};
    float race=0;
    bool carrying=false;
    void load(int course, Progress data = {},int keyMask=0,int wardMask=0);
    void tick(const Input& input);
    void resetPlayer(bool useFlag);
    void emit(Cue cue, V p, int arg = 0) { events.push_back({cue, p, arg}); }
    int closestSign() const;
    int nearbyFrame() const;
    int nearbyDoor() const;
    bool frameOpen(int id) const;
    int job(Job type) const;
    bool goalMet(int slot) const;
    bool bellReady() const;
    V guide(int slot) const;
    V objective() const;
private:
    void collect(Item& i);
    void award(int slot);
    void credit(Job type, V p);
    void stepBoss();
    void stepCastle();
    void dropParcel();
    void touch(Item& i, bool landedHard);
    void hurt(V from);
    void move(const Input& input);
    void press(V p);
};
}
