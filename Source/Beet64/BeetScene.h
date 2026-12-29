#pragma once
#include "LandscapeBake.h"
#include "Album.h"

class UDirectionalLightComponent;
class USceneComponent;
class UMaterialInstanceDynamic;
class UMaterialInterface;
class AActor;
class UTexture2D;

namespace orchard
{
UTexture2D* Texture(const FString& file);

struct Scene
{
    using Mesh = UProceduralMeshComponent;
    AActor* owner = nullptr;
    USceneComponent* root = nullptr;
    P origin = P(0);
    int id=-1;
    UDirectionalLightComponent* sun = nullptr;
    UMaterialInstanceDynamic* paints[garden::CourseCount]={};
    Mesh* chains[garden::CourseCount]={};
    Mesh* doors[6][2]={};
    Mesh* locks[6]={};
    Mesh *boss=nullptr, *wings=nullptr, *bossShadow=nullptr, *parcel=nullptr, *rescue=nullptr;
    float rescueTime=0, warpAlpha=0;
    Mesh* fauna=nullptr;
    Mesh* family[16]={};
    garden::Album residents;
    void Reunite(const garden::Album& album);
    void Life(const garden::Game& game,Batch& fx,P cam,float t);
    int outfit=-1;
    UMaterialInterface *lit = nullptr, *flat = nullptr, *shadow = nullptr, *skin = nullptr, *glow = nullptr;
    TArray<Mesh*> pieces, platforms, props, accents;
    UMaterialInstanceDynamic* thicket=nullptr;
    struct Dust { P p,v; Color color; float life,span,size; bool star; };
    TArray<Dust> particles;
    Mesh *sky = nullptr, *rotor = nullptr, *glints = nullptr, *dust = nullptr, *drop = nullptr;
    Mesh *body = nullptr, *eyes = nullptr, *tops[3] = {}, *arms[2] = {}, *feet[2] = {};
    FRandomStream dice{496};
    double runPhase = 0, turn = 180, lastStep = 0, travelTime=0;
    int lastFlowers = -1, lastFlag = -1;
    void Build(AActor* actor,const garden::Game& g,bool gold,bool painted=false,P location=P(0));
    void BeginGeometry(AActor* actor,const garden::Game& g,Landscape& land,P location,bool hidden);
    bool UploadGeometry(LandscapeBake& draft,const garden::Game& game,double budgetSeconds);
    void FinishGeometry(const garden::Game& g,bool gold,bool painted);
    void Reset();
    static bool Night(int index);
    void Daylight(float night);
    void Show(bool active);
    bool TravellingPart(const Mesh* piece) const;
    void Dress(bool gold,bool painted);
    void Doorway(const garden::Game& game,int index);
    void Guardians(const garden::Game& game,Batch& fx,float t);
    void Keep(const garden::Game& game);
    void Event(const garden::Event& e);
    void Animate(const garden::Game& g, float dt, float t, bool title, bool victory, P cam);
    void Pose(const garden::Player& b,float dt,float t,bool title,bool victory,P cam);
    void Celebration(const garden::Game& game,Batch& fx,P cam,float t,bool active);
    P FollowCamera(const garden::Game& g,P foot,FRotator& look,double distance,float& boom,float dt) const;
    double CameraRange(P target, P delta, const garden::Game& g) const;
private:
    Mesh* Piece(const Batch& batch, UMaterialInterface* mat=nullptr, bool casts=true);
    void Burst(P origin, int n, Color col, double size, double speed, bool stars);
};
}
