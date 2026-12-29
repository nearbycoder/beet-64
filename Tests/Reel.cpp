// Generate short input recordings from passing Pilgrimage routes. The recorded
// data contains only the buttons and world-space stick vector for each tick.
#include "PilgrimageRoutes.h"
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <stdexcept>

int main()
{
    using namespace pilgrimage;
    using namespace garden;
    const auto dir=std::filesystem::path("Saved")/"Footage";
    std::filesystem::create_directories(dir);
    for(int course:{0,2,4,9,15,16,19,22})
    {
        Game g;
        g.load(course);
        std::ofstream output(dir/("Run"+std::to_string(course)+".bin"),std::ios::binary);
        if(!output) throw std::runtime_error("Cannot write inputs");
        for(auto leg:route(course))
        {
            Pilot pilot(g,leg);
            int ticks=0;
            while(!pilot.done(g))
            {
                if(++ticks>4800 || g.respawn>0 || g.won) throw std::runtime_error("Bad replay");
                const Input in=pilot.drive(g);
                const float sample[]={in.dir.x,in.dir.y,
                    float(int(in.jump)+2*in.jumpHeld+4*in.dash+8*in.pound)};
                output.write(reinterpret_cast<const char*>(sample),sizeof(sample));
                g.tick(in);
            }
        }
        if(!g.won || g.progress.blooms!=15 || !output) throw std::runtime_error("Incomplete course");
        std::printf("Recorded %s (%.2fs)\n",g.level.name,g.time);
    }
}
