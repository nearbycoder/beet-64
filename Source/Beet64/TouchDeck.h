#pragma once
#include "Garden.h"

namespace garden
{
// Triggers one radial dead zone after sampling both raw axes. Full diagonal
// travel is the same speed as full forward travel. Preserve small tilt for
// accurate steps near a ledge and slow the centre of the camera stick.
inline V stick(float x,float y,float inner,bool look=false)
{
    const V v{x,y};
    const float length=v.size();
    if(length<=inner) return {};
    const float r=std::min(1.f,(length-inner)/(1-inner));
    return v*((look?r*(.41f+.59f*r):r)/length);
}

struct StickRange { float walk, look; };
inline constexpr StickRange ranges[]={{.085f,.07f},{.145f,.12f},{.235f,.21f}};

enum class Finger : uint8_t { None, Walk, Look, Jump, Dash, Slam, Focus, Center, Map, Pause };
struct TouchButton
{
    Finger key;
    float x,y,radius;
};
struct TouchFrame
{
    V walk, drag;
    float pinch=0;
    bool tapped=false,jump=false,held=false,dash=false,slam=false,focus=false;
    bool center=false,map=false,pause=false;
};

struct TouchDeck
{
    // Positions use the HUD's 1600 x 900 reference frame. On wider devices
    // the outer edges follow the thumbs, while the centre stays unobstructed.
    static constexpr TouchButton buttons[]={
        {Finger::Jump,1438,735,97}, {Finger::Dash,1226,764,74},
        {Finger::Slam,1490,507,69}, {Finger::Focus,1287,534,63},
        {Finger::Center,1106,609,49}, {Finger::Map,201,187,46},
        {Finger::Pause,79,187,46}
    };
    static constexpr int count=10;
    struct Contact { Finger key=Finger::None; V start,last; bool aiming=false; };
    Contact fingers[count];
    V origin{199,693};
    V travel,swipe;
    unsigned pressed=0;
    float extraX=0,extraY=0,pinch=0;
    void fit(float w,float h)
    {
        const float scale=std::max(.001f,std::min(w/1600,h/900));
        extraX=std::max(0.f,w/(2*scale)-800);
        extraY=std::max(0.f,h/(2*scale)-450);
        if(!down(Finger::Walk)) origin=home();
    }
    V home() const { return {199-extraX,693+extraY}; }
    V at(TouchButton b) const
    {
        return {b.x+(b.x<800?-extraX:extraX),b.y+(b.y<300?-extraY:extraY)};
    }
    bool down(Finger key) const
    {
        for(const auto& f:fingers) if(f.key==key) return true;
        return false;
    }
    static unsigned mask(Finger key) { return 1u<<static_cast<unsigned>(key); }
    bool hit(Finger key) const { return (pressed&mask(key))!=0; }
    bool active() const
    {
        for(const auto& f:fingers) if(f.key!=Finger::None) return true;
        return false;
    }
    void end(int i)
    {
        if(i<0 || i>=count) return;
        if(fingers[i].key==Finger::Walk) { travel={}; origin=home(); }
        fingers[i]={};
    }
    void keepWalk()
    {
        // A thumb already holding forward should continue through the frame.
        // Discard the launching jump and camera delta before the new course.
        for(int i=0;i<count;++i) if(fingers[i].key!=Finger::Walk) end(i);
        swipe={};
        pinch=0;
        pressed=0;
    }
    void begin(int i,V p)
    {
        if(i<0 || i>=count) return;
        end(i);
        Finger key=Finger::None;
        for(auto b:buttons)
        {
            if((at(b)-p).size()>b.radius+12) continue;
            key=b.key;
            break;
        }
        if(key==Finger::None && p.x<634 && p.y>231 && !down(Finger::Walk))
        {
            key=Finger::Walk;
            const V anchor=home();
            origin=(p-anchor).size()<139?anchor:V{std::clamp(p.x,94-extraX,538.f),std::clamp(p.y,315.f,806+extraY)};
            travel=p-origin;
        }
        if(key==Finger::None)
        {
            int lookers=0;
            for(const auto& other:fingers) if(other.key==Finger::Look) ++lookers;
            if(!lookers || (lookers==1 && p.x>=634)) key=Finger::Look;
        }
        fingers[i]={key,p,p};
        pressed|=mask(key);
    }
    void move(int i,V p)
    {
        if(i<0 || i>=count) return;
        auto& f=fingers[i];
        if(f.key==Finger::Walk)
        {
            travel=p-origin;
            // Slide the base with long swipes. Reversing direction no longer
            // requires dragging back across half of the screen.
            if(travel.size()>143)
            {
                V proposed=p-travel.unit()*143;
                origin={std::clamp(proposed.x,103-extraX,544.f),std::clamp(proposed.y,319.f,797+extraY)};
                travel=p-origin;
            }
        }
        if(f.key==Finger::Look)
        {
            // Only two contacts on free camera space form a pinch. Neither
            // the movement thumb nor a held action changes the field of view.
            // Accumulate changes in span so finger event order doesn't matter.
            for(const auto& other:fingers) if(&other!=&f && other.key==Finger::Look)
            {
                pinch+=(p-other.last).size()-(f.last-other.last).size();
                f.last=p;
                return;
            }
            swipe+=p-f.last;
        }
        // Two thumbs are enough to steer through a double jump. A deliberate
        // drag on an action button becomes camera motion without releasing
        // that action or pressing another button. A dedicated look finger wins.
        if(f.key==Finger::Jump || f.key==Finger::Dash || f.key==Finger::Slam)
        {
            if(down(Finger::Look)) { f.start=p; f.aiming=false; }
            else if(f.aiming) swipe+=p-f.last;
            else if((p-f.start).size()>19)
            {
                f.aiming=true;
                V delta=p-f.start;
                swipe+=delta-delta.unit()*19;
            }
        }
        f.last=p;
    }
    TouchFrame sample()
    {
        TouchFrame r;
        r.walk=stick(travel.x/103,-travel.y/103,.08f);
        r.drag=swipe;
        r.pinch=pinch;
        r.tapped=pressed!=0;
        r.jump=hit(Finger::Jump);
        r.held=down(Finger::Jump);
        r.dash=hit(Finger::Dash);
        r.slam=hit(Finger::Slam);
        r.focus=down(Finger::Focus);
        r.center=hit(Finger::Center);
        r.map=hit(Finger::Map);
        r.pause=hit(Finger::Pause);
        swipe={};
        pinch=0;
        pressed=0;
        return r;
    }
};
}
