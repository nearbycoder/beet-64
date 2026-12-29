#pragma once

#include "BiomeArtModels.h"
#include <initializer_list>

namespace orchard::celestial
{
// A shop, mast or lantern faces local +X. Set pieces live in the static
// scenery batch. Only the little still lifes get contact shadows on the lawn.
struct Site
{
    double x,y,yaw,scale;
};

void Edges(Landscape& land,const garden::Course& course,const Batch& art,double radius,
           std::initializer_list<Site> sites);
void Strut(Batch& b,P a,P d,double radius,Color col);
P Sag(P a,P d,double drop,double t);
void Cable(Batch& b,P a,P d,double drop,double width,Color col,int n=10);
void Rosette(Batch& b,P p,P normal,double r,Color petal,Color center,int count=7);
void Shoots(Batch& b,P p,double h,Color leaf,Color light);
void Ripples(Batch& b,P p,double r,Color foam);
void WallPanels(Landscape& land,const garden::Course& course,bool royal);

namespace flowers { void Dress(Landscape& land,const garden::Course& course); }
namespace armada { void Dress(Landscape& land,const garden::Course& course); }
namespace circuit { void Dress(Landscape& land,const garden::Course& course); }
namespace storm { void Dress(Landscape& land,const garden::Course& course); }
namespace woods { void Dress(Landscape& land,const garden::Course& course); }
namespace lanterns { void Dress(Landscape& land,const garden::Course& course); }
namespace stars { void Dress(Landscape& land,const garden::Course& course); }
namespace throne { void Dress(Landscape& land,const garden::Course& course); }
} // namespace orchard::celestial
