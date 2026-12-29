#pragma once
#include "Garden.h"

namespace garden
{
// All locks derive from lifetime rescues, never from a replay's temporary
// counters. Each odd-numbered course reserves its fourth baby for its guardian.
struct Album
{
    Progress pages[CourseCount];
    bool brassKey=false;

    bool guardian(int course) const { return (course%2==1) && (pages[course].blooms&8); }
    int rescues(int wing) const
    {
        int n=0;
        for(int j=0;j<3;j++) n+=pages[wing*4+j].bloomCount();
        return n;
    }
    int explored(int wing) const
    {
        int n=0;
        for(int j=0;j<3;j++) n+=pages[wing*4+j].blooms!=0;
        return n;
    }
    int keys() const
    {
        int mask=brassKey?1:0;
        for(int w=1;w<WingCount && (mask&(1<<(w-1)));w++)
            if(guardian(w*4-1)) mask|=1<<w;
        return mask;
    }
    int wards() const
    {
        int mask=0;
        for(int w=0;w<WingCount;w++)
            if(guardian(w*4+1) && explored(w)==3 && rescues(w)>=6) mask|=1<<w;
        return mask;
    }
    int next(int wing) const
    {
        int first=wing*4;
        if((wards()&(1<<wing)) && !guardian(first+3)) return first+3;
        for(int j=0;j<3;j++) if(!pages[first+j].blooms) return first+j;
        if(!guardian(first+1)) return first+1;
        int choice=first;
        const int available=(wards()&(1<<wing))?4:3;
        for(int j=1;j<available;j++) if(pages[first+j].bloomCount()<pages[choice].bloomCount()) choice=first+j;
        return choice;
    }
    int currentWing() const
    {
        int open=keys(),last=0;
        for(int w=0;w<WingCount;w++) if(open&(1<<w)) last=w;
        return last;
    }
    int totalBabies() const { int n=0; for(const auto& p:pages) n+=p.bloomCount(); return n; }
    int totalSeeds() const { int n=0; for(const auto& p:pages) n+=p.seedCount(); return n; }
};
}
