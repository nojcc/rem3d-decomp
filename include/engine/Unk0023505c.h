#ifndef ENGINE_UNK0023505C_H
#define ENGINE_UNK0023505C_H

#include "engine/MtColorF.h"
#include "engine/MtObject.h"
#include "engine/MtVector.h"

class cDraw;
class cResource;

// How a particle system is drawn: the value of DAT_008be760 until it is changed. The names of the members are ours.
struct Unk008be760 {
    u32 unk0_0 : 5;
    u32 mBlendState : 11;
    u32 unk0_16 : 10;
    u32 mIntensity : 4;
    u32 unk0_30 : 2;
    u32 unk4; // bit 2: point sampling, bit 3: no depth test, bit 4: depth write

    // The names of these accessors are ours.
    bool isPointSampling() const {
        return (unk4 & 4) >> 2;
    }
    void setPointSampling(bool value) {
        if (value) {
            unk4 |= 4;
        } else {
            unk4 &= ~4;
        }
    }
    bool isDepthTest() const {
        return !(unk4 & 8);
    }
    void setDepthTest(bool value) {
        if (value) {
            unk4 &= ~8;
        } else {
            unk4 |= 8;
        }
    }
    bool isDepthWrite() const {
        return (unk4 & 16) >> 4;
    }
    void setDepthWrite(bool value) {
        if (value) {
            unk4 |= 16;
        } else {
            unk4 &= ~16;
        }
    }
};

extern const Unk008be760 DAT_008be760;
extern const s32 DAT_00839974; // probably the least sort key of an effect
extern const s32 DAT_00839978; // probably the most
extern const u32 DAT_0083997c;

// What the two texture setters are handed; what it holds is unknown.
struct __attribute__((aligned(8))) Unk0023543c {
    u32 unk0, unk4;

    Unk0023543c() {
    }
};

// The particle system behind uGsParticle, made by sLtGpuParticle. It is not registered. The members that
// uGsParticle's properties reach are named after the property labels.
class Unk0023505c {
  public:
    virtual u32 vf00(cDraw* context, cResource* texture, const Unk0023543c& work, u32 a = 0, u32 b = 0, u32 c = 0);
    virtual u32 vf04(cDraw* context, cResource* procTex, const Unk0023543c& work, u32 a = 0, u32 b = 0, u32 c = 0);
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10(cDraw* context, u8 pass, u32 a, const Unk008be760* state, u32 mask); // probably draws
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28(f32 deltaTime);

    // These four fill the members with one preset each.
    void FUN_002348a4();
    void FUN_00234a98();
    void FUN_00234c8c();
    void FUN_00234e70();

    // The names of these accessors are ours.
    MtVector3 getPosition() const {
        return mPosition;
    }
    void setPosition(const MtVector3& value) {
        mPosition = value;
    }
    MtVector3 getRotation() const {
        return mRotation;
    }
    void setRotation(const MtVector3& value) {
        mRotation = value;
    }
    MtVector3 getScale() const {
        return mScale;
    }
    void setScale(const MtVector3& value) {
        mScale = value;
    }
    const MtVector4& getCenter(u32 no) const {
        return mCenter[no];
    }
    void setCenter(u32 no, const MtVector4& value) {
        mCenter[no] = value;
    }
    MtColorF getColor(u32 no) const {
        MtColorF color;
        color.r = mColor[no].r;
        color.g = mColor[no].g;
        color.b = mColor[no].b;
        color.a = mColor[no].a;
        return color;
    }
    void setColor(u32 no, const MtColorF& color) {
        mColor[no].r = color.r;
        mColor[no].g = color.g;
        mColor[no].b = color.b;
        mColor[no].a = color.a;
    }
    const MtVector4& getBoundingBox(u32 no) const {
        return mBoundingBox[no];
    }
    void setBoundingBox(u32 no, const MtVector4& value) {
        mBoundingBox[no] = value;
    }
    MtVector4 getNode(u32 no) const {
        return mNode[no];
    }
    void setNode(u32 no, const MtVector4& value) {
        mNode[no] = value;
    }
    f32 getSpeed() const {
        return mSpeed;
    }
    void setSpeed(f32 value) {
        mSpeed = value;
    }
    f32 getQuantity() const {
        return mQuantity;
    }
    void setQuantity(f32 value) {
        mQuantity = value;
    }
    f32 getMinSize() const {
        return mMinSize;
    }
    void setMinSize(f32 value) {
        mMinSize = value;
    }
    f32 getMaxSize() const {
        return mMaxSize;
    }
    void setMaxSize(f32 value) {
        mMaxSize = value;
    }
    MtVector4 getPrng() const {
        return mPrng;
    }
    void setPrng(const MtVector4& prng) {
        mPrng = prng;
    }
    void setPrng(f32 x, f32 y, f32 z) {
        mPrng.x = x;
        mPrng.y = y;
        mPrng.z = z;
        mPrng.w = 1.0f / z;
    }
    f32 getSeed() const {
        return mSeed.x;
    }
    void setSeed(f32 seed) {
        mSeed.x = seed;
        mSeed.y = seed + 2.564f;
        mSeed.z = seed + 1.15f;
        mSeed.w = seed + 0.9875f;
    }
    MtVector3 getDistanceAttenuation() const {
        return mDistanceAttenuation;
    }
    void setDistanceAttenuation(const MtVector3& value) {
        mDistanceAttenuation = value;
    }
    f32 getSimulationTime() const {
        return mSimulationTime;
    }
    void setSimulationTime(f32 value) {
        mSimulationTime = value;
    }
    f32 getDeltaTime() const {
        return mDeltaTime;
    }
    void setDeltaTime(f32 value) {
        mDeltaTime = mSimulationTime >= value ? value : 0.0f;
    }
    bool isMultiTexture() const {
        return unk1A4 & 1;
    }
    void setMultiTexture(bool value) {
        if (value) {
            unk1A4 |= 1;
        } else {
            unk1A4 &= ~1;
        }
    }
    bool isUseColor() const {
        return (unk1A4 & 2) >> 1;
    }
    void setUseColor(bool value) {
        if (value) {
            unk1A4 |= 2;
        } else {
            unk1A4 &= ~2;
        }
    }
    bool isTextureRotation() const {
        return !(unk1A4 & 4);
    }
    void setTextureRotation(bool value) {
        if (value) {
            unk1A4 &= ~4;
        } else {
            unk1A4 |= 4;
        }
    }
    bool isClip() const {
        return !(unk1A4 & 8);
    }
    void setClip(bool value) {
        if (value) {
            unk1A4 &= ~8;
        } else {
            unk1A4 |= 8;
        }
    }

    char unk04[0x24];
    MtVector3 mPosition;
    MtVector3 mRotation;
    MtVector3 mScale;
    MtVector4 mCenter[4];
    MtColorF mColor[4];
    MtVector4 mBoundingBox[4];
    MtVector4 mNode[4]; // size, angle in radians, scale and alpha
    f32 mSpeed;
    f32 mQuantity;
    f32 mMinSize;
    f32 mMaxSize;
    MtVector4 mPrng; // the last is one over the third
    MtVector4 mSeed; // the seed and three numbers that far above it
    MtVector3 mDistanceAttenuation;
    f32 mSimulationTime;
    f32 mDeltaTime;
    f32 unk1A0;
    u32 unk1A4; // bit 0: multi-texture, bit 1: use colour, bit 2: no texture rotation, bit 3: no clip
};

#endif
