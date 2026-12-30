#ifndef ENGINE_U_GS_PARTICLE_H
#define ENGINE_U_GS_PARTICLE_H

#include "engine/MtPropertyList.h"
#include "engine/Unk0023505c.h"
#include "engine/cResource.h"
#include "engine/cUnit.h"

class cDraw;

// A unit that owns one particle system and its textures, and shows its settings as properties. Where a property's label
// lacks the m, the member's name adds it; the names that no property gives are ours.
class uGsParticle : public cUnit {
    MT_CLASS(uGsParticle)

    uGsParticle();
    virtual ~uGsParticle();
    virtual void vf10(MtPropertyList* list);
    virtual void vf20();
    virtual void vf2C(cDraw* context);

    void FUN_00234884(u32 preset); // the "Preset" buttons

    void FUN_001d7f40(bool clip);
    void setTexture(cResource* texture);
    void FUN_001d7f9c(bool useColor);
    void FUN_001d7fb8(u32 type); // the "Type-1" and "Type-2" buttons
    void setPosition(const MtVector3& position);
    void setRotation(const MtVector3& rotation);
    void FUN_001d8088(bool textureRotation);
    void setIntensity(u32 intensity);
    void setBlendState(u32 blendState);
    void FUN_001d9ddc(bool multiTexture);
    void FUN_001d9df8(f32 maxSize);
    void FUN_001d9e04(f32 minSize);
    void FUN_001d9e10(u32 quantity);
    void FUN_001d9e24(bool depthTest);
    void FUN_001d9e3c(bool depthWrite);
    void FUN_001d9e54(bool pointSampling);
    void FUN_001d9e6c(cResource* procTex);
    void setPRNG(const MtVector3& prng);
    void setScale(const MtVector3& scale);

    cResource* getTexture() const;
    MtVector3 getPosition() const;
    MtVector3 getRotation() const;
    bool FUN_006bed14() const; // depth test
    f32 getDeltaTime() const;
    MtVector3 FUN_006bed30() const; // distance attenuation
    u32 getIntensity() const;
    bool FUN_006bed6c() const; // depth write
    void setDeltaTime(f32 deltaTime) const;
    void FUN_006bed9c(const MtVector3& attenuation) const;
    u32 getBlendState() const;
    bool FUN_006beddc() const; // clip
    f32 FUN_006bedf0() const;  // the largest size
    f32 FUN_006bedfc() const;  // the smallest size
    u32 FUN_006bee08() const;  // quantity
    bool FUN_006bee1c() const; // use colour
    bool FUN_006bee30() const; // texture rotation
    bool FUN_006bee44() const; // point sampling
    f32 FUN_006bee54() const;  // simulation time
    bool FUN_006bee60() const; // multi-texture
    void FUN_006bee70(f32 simulationTime) const;
    cResource* FUN_006bee7c() const; // the procedural texture
    MtVector3 getPRNG() const;
    f32 getSeed() const;
    void setSeed(f32 seed) const;
    MtVector3 getScale() const;
    f32 getSpeed() const;
    void setSpeed(f32 speed) const;

    // The settings of node N, one of four. Each template takes its name from its first copy.
    template <u32 N> f32 FUN_007fbdb4() const; // scale
    template <u32 N> void FUN_007b0ecc(f32 scale);
    template <u32 N> MtVector3 FUN_007fbde4() const; // bounding box
    template <u32 N> void FUN_007fbea4(const MtVector3& box) const;
    template <u32 N> MtVector3 FUN_007fbf64() const; // centre
    template <u32 N> void FUN_007b0f8c(const MtVector3& center);
    template <u32 N> f32 FUN_007fc024() const; // size
    template <u32 N> void FUN_007b104c(f32 size);
    template <u32 N> f32 FUN_007fc054() const; // alpha
    template <u32 N> void FUN_007b114c(f32 alpha);
    template <u32 N> f32 FUN_007fc084() const; // angle in degrees
    template <u32 N> void FUN_007b129c(f32 angle);
    template <u32 N> MtColor FUN_007fc0e4() const; // colour
    template <u32 N> void FUN_007b147c(const MtColor& color);

    Unk0023505c* unk30;
    u32 mDrawPass;
    cResource* mpTexture;
    cResource* mpProcTex;
    cPrimTagList::Tag::Head unk40; // how the system is drawn
};

#endif
