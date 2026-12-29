#include "BeetScene.h"
#include "CastleArt.h"
#include "CastArt.h"
#include "Castle.h"
#include "Components/DirectionalLightComponent.h"
#include "Engine/Texture2D.h"
#include "GameFramework/Actor.h"
#include "ImageUtils.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "ProceduralMeshComponent.h"

namespace orchard
{
using T=garden::Thing;
using C=garden::Cue;

UTexture2D* Texture(const FString& file)
{
    static TMap<FString,TWeakObjectPtr<UTexture2D>> cache;
    if(auto* ptr=cache.Find(file)) if(ptr->IsValid()) return ptr->Get();
    TArray<uint8> raw;
    if (FFileHelper::LoadFileToArray(raw,*(FPaths::ProjectContentDir()/TEXT("Garden")/file)))
    {
        UTexture2D* result=FImageUtils::ImportBufferAsTexture2D(raw);
        cache.Add(file,result);
        return result;
    }
    UE_LOG(LogTemp,Error,TEXT("Could not open Garden/%s"),*file);
    return nullptr;
}

Scene::Mesh* Scene::Piece(const Batch& batch,UMaterialInterface* mat,bool casts)
{
    Mesh* m=NewObject<Mesh>(owner);
    m->SetMobility(EComponentMobility::Movable);
    m->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    m->SetCanEverAffectNavigation(false);
    m->SetGenerateOverlapEvents(false);
    m->SetCastShadow(casts);
    m->SetupAttachment(root);
    // Each district has its own origin, 1140 m from its nearest neighbor.
    // Distance culling keeps GPU resources resident across a portal crossing.
    m->SetCullDistance(57100.f);
    m->RegisterComponent();
    m->SetRelativeTransform(FTransform::Identity);
    m->SetMaterial(0,mat?mat:lit);
    batch.Upload(m);
    pieces.Add(m);
    return m;
}

void Scene::Reset()
{
    for(auto* mesh:pieces) if(IsValid(mesh)) mesh->DestroyComponent();
    if(sun) sun->DestroyComponent();
    if(root) root->DestroyComponent();
    *this=Scene{};
}

bool Scene::TravellingPart(const Mesh* m) const
{
    if(m==body || m==eyes || m==parcel || m==rescue || m==drop) return true;
    for(auto* top:tops) if(m==top) return true;
    for(auto* arm:arms) if(m==arm) return true;
    for(auto* boot:feet) if(m==boot) return true;
    return false;
}

bool Scene::Night(int index)
{
    return index==2 || index==6 || index==10 || index==15 || (index>=20 && index<garden::Hub);
}

void Scene::Daylight(float night)
{
    sun->SetIntensity(FMath::Lerp(3.25f,1.95f,night));
    sun->SetLightColor(FMath::Lerp(FLinearColor(1.f,.92f,.76f),FLinearColor(.87f,.86f,1.f),night));
}

void Scene::Show(bool active)
{
    if(!root) return;
    if(active && id==garden::Hub) Daylight(0);
    sun->SetVisibility(active);
}

void Scene::Build(AActor* actor,const garden::Game& g,bool gold,bool painted,P location)
{
    Batch::LoadNursery();
    LandscapeBake draft(g.index);
    draft.Make(g.level);
    BeginGeometry(actor,g,draft.land,location,false);
    UploadGeometry(draft,g,0);
    FinishGeometry(g,gold,painted);
}

void Scene::BeginGeometry(AActor* actor,const garden::Game& g,Landscape& land,P location,bool hidden)
{
    Reset();
    owner=actor;
    id=g.index;
    origin=location;
    root=NewObject<USceneComponent>(actor);
    root->SetMobility(EComponentMobility::Movable);
    root->SetAbsolute(true,true,true);
    root->SetupAttachment(owner->GetRootComponent());
    root->RegisterComponent();
    root->SetWorldLocation(origin);

    auto* base=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/Art/M_Orchard.M_Orchard"));
    flat=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/Art/M_Sky.M_Sky"));
    shadow=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/Art/M_Dapple.M_Dapple"));
    UMaterialInstanceDynamic* material=UMaterialInstanceDynamic::Create(base,actor);
    auto* grain=Texture(TEXT("Grain.png"));
    auto* surfaceMap=Texture(TEXT("Surface.png"));
    material->SetTextureParameterValue(TEXT("Grain"),grain);
    material->SetTextureParameterValue(TEXT("Surface"),surfaceMap);
    material->SetVectorParameterValue(TEXT("Horizon"),FLinearColor::FromSRGBColor(Paint(land.ink.mist)));
    lit=material;
    auto* skinBase=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/Art/M_Skin.M_Skin"));
    auto* fruit=UMaterialInstanceDynamic::Create(skinBase,actor);
    fruit->SetTextureParameterValue(TEXT("Grain"),grain);
    fruit->SetTextureParameterValue(TEXT("Surface"),surfaceMap);
    fruit->SetVectorParameterValue(TEXT("Horizon"),FLinearColor::FromSRGBColor(Paint(land.ink.mist)));
    skin=fruit;
    glow=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/Art/M_Glow.M_Glow"));
    if (!sun)
    {
        sun=NewObject<UDirectionalLightComponent>(actor);
        sun->SetMobility(EComponentMobility::Movable);
        sun->SetupAttachment(actor->GetRootComponent());
        sun->SetAbsolute(true,true,true);
        sun->SetVisibility(!hidden);
        sun->RegisterComponent();
        sun->SetDynamicShadowDistanceMovableLight(5350);
        sun->SetDynamicShadowCascades(3);
        sun->SetCascadeDistributionExponent(2.4f);
        sun->SetLightSourceAngle(3.8f);
        sun->SetLightSourceSoftAngle(1.9f);
        sun->SetShadowSourceAngleFactor(1.5f);
        sun->SetCascadeTransitionFraction(.16f);
        sun->SetVolumetricScatteringIntensity(1.13f);
        sun->SetShadowAmount(.91f);
        sun->SetWorldRotation(FRotator(-49,32,0));
        sun->SetShadowBias(.42f);
    }
    Daylight(Night(g.index)?1.f:0.f);

    sky=Piece(land.sky,flat,false);
    Piece(land.water,lit,false);
    Piece(land.soft,shadow,false);
    // Registered components retain these materials across GC during upload.
    dust=Piece(Batch{},glow,false);
    rescue=Piece(Batch{},skin,false);
    rescue->SetVisibility(false);
    glints=Piece(land.glints,flat,false);
    rotor=Piece(land.rotors);
    rotor->SetRelativeLocation(land.mill);
}

bool Scene::UploadGeometry(LandscapeBake& draft,const garden::Game& game,double budgetSeconds)
{
    const double stop=FPlatformTime::Seconds()+budgetSeconds;
    int count=draft.scenery.Num();
    while(draft.upload<count+draft.terrain.Num())
    {
        int j=draft.upload++;
        if(j<count)
        {
            if(j==draft.detailStart)
            {
                auto* base=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/Art/M_Thicket.M_Thicket"));
                thicket=UMaterialInstanceDynamic::Create(base,owner);
                thicket->CopyInterpParameters(CastChecked<UMaterialInstanceDynamic>(lit));
            }
            Piece(draft.scenery[j],thicket);
            draft.scenery[j]=Batch{};
        }
        else
        {
            int slot=j-count;
            auto* platform=Piece(draft.terrain[slot]);
            draft.terrain[slot]=Batch{};
            platform->SetRelativeLocation(Vec(game.level.plots[slot].at(game.time)));
            platforms.Add(platform);
        }
        if(budgetSeconds>0 && FPlatformTime::Seconds()>=stop) return false;
    }
    return true;
}

void Scene::FinishGeometry(const garden::Game& g,bool gold,bool painted)
{
    if(g.index==garden::Hub) Keep(g);
    for (const auto& i : g.level.items)
    {
        Batch prop,extra;
        if(i.type==T::Door)
        {
            Doorway(g,i.value);
            props.Add(nullptr);
            accents.Add(nullptr);
            continue;
        }
        if(i.type==T::Bloom)
        {
            auto kind=g.level.jobs[i.value].kind;
            if(kind!=garden::Job::Find && kind!=garden::Job::Race && kind!=garden::Job::Parcel)
            {
                props.Add(nullptr);
                accents.Add(nullptr);
                continue;
            }
        }
        Prop(prop,i.type,i.value,g.index);
        const bool bright=i.type==T::Seed || i.type==T::Bloom || i.type==T::Heart || i.type==T::Ink || i.type==T::Key || i.type==T::Lamp || i.type==T::Ring;
        bool shines=i.type==T::Lamp || i.type==T::Ring || i.type==T::Key;
        Mesh* m=Piece(prop,shines?glow:i.type==T::Bloom?skin:bright?flat:lit,!bright);
        m->SetRelativeLocation(Vec(i.p));
        props.Add(m);
        Mesh* a=nullptr;
        if (bright || i.type==T::Bee || i.type==T::Bug)
        {
            double radius=i.type==T::Seed ? 22 : 46;
            extra.Shade(Up(0),radius,radius,101);
            a=Piece(extra,shadow,false);
        }
        if(i.type==T::Switch || i.type==T::Plate)
        {
            for(int side : {-1,1})
            {
                extra.Link(P(0,side*36,27),P(0,0,0),6.2,0xfffcbd);
                extra.Link(P(0,side*36,52),P(0,0,25),6.2,0xffc413);
            }
            a=Piece(extra,flat,false);
        }
        if(i.type==T::Painting)
        {
            auto* surface=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/Art/M_Picture.M_Picture"));
            auto* picture=UMaterialInstanceDynamic::Create(surface,owner);
            const FString path=FString::Printf(TEXT("/Game/Art/Canvases/Canvas%d.Canvas%d"),i.value,i.value);
            UTexture2D* oil=LoadObject<UTexture2D>(nullptr,*path);
            if(oil) picture->SetTextureParameterValue(TEXT("Artwork"),oil);
            else UE_LOG(LogTemp,Error,TEXT("Missing painting %s"),*path);
            paints[i.value]=picture;
            if(i.value%4==3)
            {
                Batch chain;
                Seal(chain);
                chains[i.value]=Piece(chain);
                chains[i.value]->SetRelativeLocationAndRotation(Vec(i.p),Vec(i.travel).Rotation());
            }
            P dir(1,0,0);
            extra.Vertex(P(34,361,497),dir,0xffffff);
            extra.Vertex(P(34,-361,497),dir,0xffffff);
            extra.Vertex(P(34,-361,91),dir,0xffffff);
            extra.Vertex(P(34,361,91),dir,0xffffff);
            extra.uv={FVector2D(0,0),FVector2D(1,0),FVector2D(1,1),FVector2D(0,1)};
            extra.Triangle(0,1,2); extra.Triangle(0,2,3);
            a=Piece(extra,picture,false);
            a->SetRelativeLocationAndRotation(Vec(i.p),Vec(i.travel).Rotation());
        }
        accents.Add(a);
    }
    if(g.boss.id>=0)
    {
        Batch core,limbs,oval;
        BossModel(core,limbs,g.boss.id);
        boss=Piece(core);
        wings=Piece(limbs);
        oval.Shade(Up(0),142,124,165);
        bossShadow=Piece(oval,shadow,false);
    }
    if(g.job(garden::Job::Parcel)>=0)
    {
        Batch box;
        Prop(box,T::Parcel,0,g.index);
        parcel=Piece(box);
        parcel->SetVisibility(false);
    }
    Batch face,blob;
    Dress(gold,painted);
    Eyes(face);
    eyes=Piece(face,lit,false);
    blob.Shade(Up(0),56,50,159,0x201934);
    drop=Piece(blob,shadow,false);
    fauna=Piece(Batch{},flat,false);
    UE_LOG(LogTemp,Display,TEXT("Beet 64 | %hs | %d scene components | %d seed models"),g.level.name,pieces.Num(),g.level.seeds);
}

void Scene::Dress(bool gold,bool painted)
{
    Costume suit=gold?Costume::Harvest:painted?Costume::Painter:Costume::Normal;
    if(outfit==int(suit)) return;
    outfit=int(suit);
    auto put=[&](Batch& art,Mesh*& part)
    {
        if(part) art.Upload(part); else part=Piece(art);
    };
    Batch main;
    Body(main,suit);
    put(main,body);
    body->SetMaterial(0,skin);
    for(int i=0;i<3;i++)
    {
        Batch top;
        Top(top,i,suit);
        put(top,tops[i]);
        tops[i]->SetMaterial(0,skin);
        if(i<2)
        {
            Batch arm,shoe;
            Arm(arm,i==0?-1:1,suit);
            Boot(shoe,i==0?-1:1,suit);
            put(arm,arms[i]); put(shoe,feet[i]);
        }
    }
}

void Scene::Burst(P p,int count,Color col,double radius,double speed,bool stars)
{
    for(int j=0;j<count;j++)
    {
        P dir=Ray(dice.FRandRange(0,6.284f),dice.FRandRange(.31,.97),dice.FRandRange(.45,1.44));
        float life=dice.FRandRange(.31,.61)*(stars?1.31f:.71f);
        particles.Add({p+dir*radius,dir*speed,Blend(col,0xfffee7,dice.FRandRange(0,.53)),life,life,float(radius*dice.FRandRange(.4,1.17)),stars});
    }
}

void Scene::Event(const garden::Event& e)
{
    P p=Vec(e.p);
    switch(e.cue)
    {
    case C::StepDust: Burst(p+Up(6),1,0xffe9ab,8,63,false); break;
    case C::Jump: case C::Land: Burst(p+Up(6),e.arg==1?13:7,0xffe8a6,13,109,false); break;
    case C::Spin: case C::Dash: Burst(p+Up(44),12,0x9bff4a,12,159,true); break;
    case C::Kick: Burst(p,13,0xffffda,12,141,false); break;
    case C::Portal: Burst(p+Up(44),42,0xffe349,33,376,true); break;
    case C::Ink: Burst(p,18,0x42e9fd,19,187,true); break;
    case C::Spring: Burst(p,19,0xff5a6c,14,190,true); break;
    case C::Collect: Burst(p,9,0xffe72c,11,121,true); break;
    case C::Bloom:
    {
        Batch baby;
        BabyModel(baby,e.arg);
        baby.Upload(rescue);
        rescueTime=1.82f;
        Burst(p,28,0xffc514,26,249,true); Burst(p,16,0xff4885,19,209,true); break;
    }
    case C::BossHit: Burst(p+Up(111),e.arg?25:64,0xff6730,33,338,true); break;
    case C::Stun: Burst(p+Up(196),16,0xffef61,21,148,true); break;
    case C::Challenge: Burst(p+Up(65),12,0x76ffff,24,176,true); break;
    case C::OpenDoor: Burst(p+Up(240),34,0xffec74,31,426,true); break;
    case C::Sealed: Burst(p+Up(237),33,0xff4a88,24,325,true); break;
    case C::ClaimKey: case C::Clear: case C::Flag:
        Burst(p,28,0xffc514,26,249,true); Burst(p,16,0xff4885,19,209,true); break;
    case C::Heal: case C::Hit: Burst(p+Up(53),13,0xff3950,16,207,true); break;
    case C::Break: case C::Defeat: case C::Press: Burst(p+Up(38),14,0xea8131,19,218,false); break;
    case C::Fall: Burst(p,27,0x8be9ff,25,275,false); break;
    default: break;
    }
}

static double Wave(double t) { return FMath::Sin(t); }

void Scene::Pose(const garden::Player& b,float dt,float t,bool title,bool victory,P cam)
{
    P p=Vec(b.p);
    if(title) p=P(-140,0,2);
    double speed=title||victory?0:b.velocity.flat().size();
    double moving=FMath::Clamp(speed/634.,0.,1.);
    bool air=!title&&!victory&&!b.grounded();
    bool dash=!title&&!victory&&b.dash>0;
    double target=title?208+4*Wave(t*1.62):victory?(cam-p).Rotation().Yaw:Vec(b.facing).Rotation().Yaw;
    turn+=FMath::FindDeltaAngleDegrees(turn,target)*(1.-FMath::Exp(-20.*dt));
    if(title || dt<=0) turn=target;
    runPhase+=dt*(7+moving*10.8);
    double stride=Wave(runPhase)*moving, jump=air?1:0;
    double breathe=Wave(t*3.33)*.023;
    double squash=title||victory?0:FMath::Clamp(b.squash/.17f,0.f,1.f)*.21;
    double twist=0;
    if(!title && !victory && b.spin>0) twist=360*(1-FMath::Clamp(b.spin/.44f,0.f,1.f));
    if(victory) p.Z+=FMath::Abs(Wave(t*4.2))*31.;
    double bob=(air?0:4.*FMath::Abs(stride))+breathe*56.;
    P scale(1+squash*.65-breathe*.45,1+squash*.6-breathe*.5,1-squash+breathe);
    if(dash) scale=P(1.12,1.02,.78);
    double lean=dash?-35:b.sliding?16:air?FMath::Clamp(b.velocity.z*.011,-19.,11.):moving*-12;
    double roll=title?Wave(t*2.1)*3:stride*3.5;
    if(b.pound>0 && air) { lean=-13; scale=P(.92,.92,1.12); }
    FQuat facing=FRotator(0,turn+twist,0).Quaternion();
    FQuat tilt=FRotator(lean,0,roll).Quaternion();
    FQuat q=facing*tilt;
    P base=p+Up(44+bob);
    auto joint=[&](P v){return base+q.RotateVector((v-Up(44))*scale);};
    bool blink=!title&&!victory&&b.invulnerable>0 && (int(t*14)%2==0);
    auto put=[&](Mesh* m,P point,FQuat orientation,P size)
    {
        double f=FMath::Max(.001f,1.f-warpAlpha);
        m->SetRelativeTransform(FTransform(orientation,base+(point-base)*f,size*f));
        m->SetVisibility(!blink && f>.01);
    };
    put(body,joint(P(0)),q,scale);
    double lid=1-FMath::Clamp((.091-FMath::Abs(FMath::Fmod(double(t)+1.1,3.7)-2.4))/.065,0.,.94);
    put(eyes,joint(Up(63.6)),q,scale*P(1,1,lid));
    for(int k=0;k<3;k++)
    {
        double sway=Wave(t*4.3+k*1.6)*(4+moving*7)+Wave(runPhase*2)*moving*4.;
        FQuat leaf=FRotator(moving*19+jump*10+sway,0,sway*.81).Quaternion();
        put(tops[k],joint(Up(83)),q*leaf,scale);
    }
    for(int j=0;j<2;j++)
    {
        int s=j==0?-1:1;
        double lift=air?(s<0?12.:2.):FMath::Max(stride*s,0.)*14;
        double swing=air?12*s:stride*s*19;
        P foot=p+facing.RotateVector(P(-1+swing,17*s,11.7+lift));
        FQuat step=FRotator(air?18*s:-stride*s*24,9*s,0).Quaternion();
        put(feet[j],foot,facing*step,P(1));
        double raise=air?56:11+6*Wave(t*3.3);
        if(title && j==0) raise=81+14*Wave(t*5.76);
        if(victory) raise=86+11*Wave(t*6.);
        double armSwing=dash?-73.:air?14:stride*s*51;
        FQuat arm=FRotator(armSwing,0,-raise*s).Quaternion();
        bool waving=(title&&j==0)||victory;
        put(arms[j],joint(P(waving?11:1,32*s,waving?55:48)),q*arm,P(waving?1.16:1));
    }
}

P Scene::FollowCamera(const garden::Game& g,P foot,FRotator& look,double distance,float& boom,float dt) const
{
    const P heading=FRotator(0,look.Yaw,0).Vector();
    const P target=foot+Up(89)+heading*71;
    const P ray=-look.Vector();
    const double range=CameraRange(target,ray*distance,g);
    boom=dt<=0 || range<boom?float(range):FMath::Lerp(boom,float(range),1.f-FMath::Exp(-9.6f*dt));
    // Preserve the size of the hero in a narrow passage by raising the
    // camera as the horizontal space runs out. Yaw and controls stay fixed.
    const double lift=1.-FMath::SmoothStep(147.,427.,double(boom));
    P eye=target+ray*boom+Up(238*lift);
    eye.Z=FMath::Max(eye.Z,garden::WaterZ+35.);
    if(lift>0)
    {
        const P aim=target-(heading*58+Up(18))*lift;
        look.Pitch=(aim-eye).Rotation().Pitch;
    }
    return eye;
}

double Scene::CameraRange(P target,P delta,const garden::Game& g) const
{
    // Start above the character. Testing the look-ahead point would treat
    // the wall in front of the player as an obstacle behind the camera.
    const double length=delta.Size();
    const double head=71.*length/FMath::Max(1.,delta.Size2D());
    if(length<=head+2) return length;
    auto blocked=[&](double d)
    {
        const P p=target+delta*(d/length);
        for(const auto& plot : g.level.plots)
        {
            const float z=plot.rate>0?plot.at(g.time).z:plot.p.z;
            if (p.Z>z+24 || p.Z<z-plot.extent.z-10) continue;
            if (plot.distance({float(p.X),float(p.Y)},g.time)<23) return true;
        }
        if(g.index==garden::Hub)
        {
            for(const auto& block:g.level.blocks)
            {
                if(block.door>=0 && g.doors[block.door]>.66f) continue;
                if(block.distance({float(p.X),float(p.Y)})<40) return true;
            }
            for(const auto& frame:g.level.items)
            {
                if(frame.type!=T::Painting) continue;
                P a=p-Vec(frame.p), normal=Vec(frame.travel);
                if((delta|normal)>0 && (a|normal)>0) continue;
                if(a.Z<610 && FMath::Abs(a|normal)<86 && a.Size2D()<446) return true;
            }
        }
        return false;
    };
    // Keep the inexpensive coarse sweep in the open. At the first hit,
    // find the surface to within 0.03 cm so backing up does not move the
    // camera a full probe stride at once. Include the clearance in the last
    // probe to make the transition between free and blocked continuous.
    constexpr double clearance=9.;
    const double end=length+clearance;
    for(double lo=head+2;lo<end;)
    {
        double hi=FMath::Min(lo+14.,end);
        if(!blocked(hi)) { lo=hi; continue; }
        for(int i=0;i<9;++i)
        {
            const double mid=(lo+hi)*.5;
            if(blocked(mid)) hi=mid;
            else lo=mid;
        }
        return FMath::Max(head+2,lo-clearance);
    }
    return length;
}

void Scene::Animate(const garden::Game& g,float dt,float t,bool title,bool victory,P cam)
{
    sky->SetRelativeLocation(cam);
    if(thicket)
    {
        const P target=origin+(title?P(-140,0,74):Vec(g.beet.p)+Up(69));
        const P from=origin+cam;
        thicket->SetVectorParameterValue(TEXT("Observer"),FLinearColor(from.X,from.Y,from.Z));
        thicket->SetVectorParameterValue(TEXT("Sprout"),FLinearColor(target.X,target.Y,target.Z));
    }
    glints->SetRelativeLocation(P(Wave(.55*t)*13,Wave(1.17*t)*19,Wave(1.45*t)*2));
    rotor->SetRelativeRotation(FRotator(0,160,t*19.));
    for(int k=0;k<platforms.Num();k++)
    {
        const auto& a=g.level.plots[k];
        if (a.rate>0) platforms[k]->SetRelativeLocation(Vec(a.at(g.time)));
    }
    bool refresh=g.progress.bloomCount()!=lastFlowers || g.progress.flag!=lastFlag;
    lastFlowers=g.progress.bloomCount(); lastFlag=g.progress.flag;
    for(int k=0;k<props.Num();k++)
    {
        const auto& item=g.level.items[k];
        Mesh* m=props[k], *a=accents[k];
        if(item.type==T::Door)
        {
            const int wing=item.value;
            const double f=FMath::SmoothStep(0.,1.,double(g.doors[wing]));
            P center=Vec(item.p);
            for(int j=0;j<2;j++)
                doors[wing][j]->SetRelativeLocation(center+P((j*2-1)*f*358,0,0));
            locks[wing]->SetVisibility(f<.08);
            locks[wing]->SetRelativeScale3D(P((g.keys&(1<<wing))?.69:1.));
            continue;
        }
        if(!m) continue;
        bool visible=(!item.gone || item.type==T::Switch || item.type==T::Plate) && !(title && (item.type==T::Seed || item.type==T::Sign || item.type==T::Flag || item.type==T::Crate));
        if(victory && (item.type==T::Bell ||
            ((item.type==T::Seed || item.type==T::Heart || item.type==T::Bee || item.type==T::Bug) &&
             (item.at(g.time)-g.beet.p).size()<460.f))) visible=false;
        if(visible && (item.type==T::Flag || item.type==T::Sign || item.type==T::Bell))
        {
            P u=Vec(g.beet.p)+Up(77)-cam, v=Vec(item.p)+Up(114)-cam;
            double along=(u|v)/FMath::Max(1.,u.SizeSquared());
            if(along>.03 && along<.97 && (u*along-v).Size()<143) visible=false;
        }
        m->SetVisibility(visible);
        if (a) a->SetVisibility(visible && !item.gone);
        if(!visible) continue;
        P p=Vec(item.at(g.time));
        double phase=k*1.2+t*3.9;
        FRotator turnTo=FRotator::ZeroRotator;
        if (refresh && (item.type==T::Bell || item.type==T::Flag))
        {
            Batch newArt;
            Prop(newArt,item.type,item.type==T::Bell ? (g.bellReady()?3:FMath::Min(lastFlowers,2)) : lastFlag==item.value,g.index);
            newArt.Upload(m);
        }
        if (a && item.type!=T::Switch && item.type!=T::Plate && item.type!=T::Painting)
        {
            double z=g.level.floor({float(p.X),float(p.Y),float(p.Z+2)},g.time);
            a->SetRelativeLocation(P(p.X,p.Y,z+2.6));
        }
        switch(item.type)
        {
        case T::Painting:
            turnTo=Vec(item.travel).Rotation();
            if(chains[item.value]) chains[item.value]->SetVisibility(!g.frameOpen(item.value));
            break;
        case T::Key: p.Z+=Wave(phase)*12; turnTo=FRotator(0,180+t*91,Wave(phase)*10); m->SetRelativeScale3D(P(1.34)); break;
        case T::Ring: turnTo=FRotator(0,Wave(phase*.42)*13,0); break;
        case T::Lamp: p.Z+=Wave(phase)*6; break;
        case T::Parcel: p.Z+=Wave(phase)*6; turnTo.Yaw=Wave(phase*.46)*18; break;
        case T::Ink: p.Z+=Wave(phase)*9; turnTo=FRotator(0,t*115,Wave(phase)*13); break;
        case T::Seed: p.Z+=Wave(phase)*7; turnTo=FRotator(Wave(phase)*9,t*127+k*12,13); break;
        case T::Bloom:
            p.Z+=27+Wave(phase)*9;
            turnTo=FRotator(0,(cam-p).Rotation().Yaw+Wave(t*1.67)*23,Wave(phase)*6);
            m->SetRelativeScale3D(P(1.27));
            break;
        case T::Heart: p.Z+=65+Wave(phase)*9; turnTo.Yaw=t*84; break;
        case T::Plate: case T::Switch:
            a->SetRelativeLocation(p+Up(116+Wave(phase)*14));
            a->SetRelativeRotation(FRotator(0,t*68,0));
            m->SetRelativeScale3D(P(1,1,item.gone?.2:1));
            break;
        case T::Bug: case T::Bee:
        {
            turnTo.Yaw=Vec(item.travel).Rotation().Yaw+(FMath::Cos(g.time*item.rate+item.phase)<0?180:0);
            turnTo.Roll=7*Wave(t*10);
            p.Z+=item.type==T::Bee ? 19+16*Wave(phase) : 3*FMath::Abs(Wave(t*9));
            break;
        }
        default: break;
        }
        m->SetRelativeLocationAndRotation(p,turnTo);
    }
    garden::Player player=g.beet;
    if(g.portal>=0)
    {
        travelTime+=dt;
        const auto* frame=g.level.find(T::Painting,g.portal);
        double f=FMath::SmoothStep(0.,.61,travelTime);
        warpAlpha=f;
        player.p=player.p+(frame->p+garden::V(0,0,213)-player.p)*float(f);
        player.spin=float(.44*(1.-f));
        player.p.z+=float(74*Wave(f*UE_DOUBLE_PI));
    }
    Pose(player,dt,t,title,victory,cam);
    P foot=title?P(-140,0,2):Vec(g.beet.p);
    if(parcel)
    {
        parcel->SetVisibility(g.carrying && !victory);
        parcel->SetRelativeLocationAndRotation(foot+Up(149+Wave(t*6)*5),FRotator(0,turn,0));
        parcel->SetRelativeScale3D(P(.72));
    }
    rescueTime=victory?0.f:FMath::Max(0.f,rescueTime-dt);
    rescue->SetVisibility(rescueTime>0);
    if(rescueTime>0)
    {
        double scale=FMath::SmoothStep(0.,.33,double(rescueTime))*1.35;
        P point=foot+Up(133+Wave((1.82-rescueTime)*2)*48);
        rescue->SetRelativeLocationAndRotation(point,FRotator(0,(cam-foot).Rotation().Yaw,Wave(t*9)*11));
        rescue->SetRelativeScale3D(P(scale));
    }
    double ground=title?0:g.level.floor(g.beet.p+garden::V(0,0,1),g.time,nullptr,6);
    drop->SetRelativeLocation(P(foot.X,foot.Y,ground+3));
    drop->SetRelativeScale3D(P(FMath::Clamp(1.04-(foot.Z-ground)*.00066,.48,1.)*FMath::Max(.001f,1-warpAlpha)));
    drop->SetVisibility(ground>garden::WaterZ && g.portal<0 && warpAlpha<.97f);
    Batch fx;
    if(boss) Guardians(g,fx,t);
    if(g.index==garden::Hub)
    {
        for(const auto& item : g.level.items) if(item.type==T::Painting && g.frameOpen(item.value) && (item.p-g.beet.p).size()<3200)
        {
            if(g.portal==item.value && travelTime>.61) continue;
            P n=Vec(item.travel), tangent(n.Y,-n.X,0);
            for(int j=0;j<16;j++)
            {
                double a=t*1.1+j*2.41+item.value;
                P center=Vec(item.p)+Up(291)+n*56+tangent*(351*Wave(a))+Up(196*FMath::Cos(a));
                double scale=(1.12+Wave(3*t+j*9))*6.6;
                if(g.portal==item.value) scale*=1-FMath::SmoothStep(.41,.61,travelTime);
                else scale*=1-warpAlpha;
                Spark(fx,center,tangent*scale,Up(scale*1.34),j%2?0xffef6b:0xfffbd6);
            }
        }
    }
    for(int j=particles.Num()-1;j>=0;--j)
    {
        Dust& part=particles[j];
        part.life-=dt;
        if (part.life<=0) { particles.RemoveAtSwap(j); continue; }
        part.p+=part.v*dt;
        part.v.Z-=dt*(part.star?420:282);
        double size=part.size*FMath::Sqrt(part.life/part.span);
        if(part.star)
        {
            P right,up;
            (cam-part.p).GetSafeNormal().FindBestAxisVectors(right,up);
            Spark(fx,part.p,right*size,up*size*1.2,part.color);
        }
        else fx.Ball(part.p,P(size),part.color,6,3);
    }
    for(int k=0;k<(g.index==2?168:76);++k)
    {
        P p(3050+Wave(k*7.11)*3600,Wave(k*26.26)*1890,286+Wave(k*17.27)*218);
        p+=P(Wave(k+1.04*t)*76,Wave(k*21+t)*81,Wave(k+t*2.)*56);
        double s=(g.index==2?6:3.5)*(.6+.4*Wave(k*7+t*2));
        Spark(fx,p,P(0,s,0),Up(s*1.39),g.index==2?0xeaff88:0xfff2a8);
    }
    if(g.index!=garden::Hub) Celebration(g,fx,cam,t,victory);
    Life(g,fx,cam,t);
    fx.Upload(dust);
}
}
