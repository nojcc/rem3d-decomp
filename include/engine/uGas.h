#ifndef ENGINE_U_GAS_H
#define ENGINE_U_GAS_H

#include "engine/MtColor.h"
#include "engine/MtHermiteCurve.h"
#include "engine/MtMatrix.h"
#include "engine/MtVector.h"
#include "engine/cUnit.h"
#include "engine/uFog.h"

namespace nDraw {
class RasterizerState;
class Texture;
} // namespace nDraw

class cDraw;
class uCamera;

// Gas that colours what lies behind it, more with the distance. The names of the members that no property gives are
// ours.
class uGas : public cUnit {
    MT_CLASS(uGas)

    uGas();
    virtual ~uGas();
    virtual void vf10(MtPropertyList* list);
    virtual void vf24();               // probably moves
    virtual void vf2C(cDraw* context); // probably draws

    // The accessors of vf10's properties. Those whose names would not lie where they do in the image keep their
    // addresses.
    f32 getDensity() const {
        return mDensity;
    }
    u32 getColorLUT() const {
        return static_cast<u8>(mColorLUT);
    }
    f32 getLightMax() const {
        return unk78.y;
    }
    f32 getLightMin() const {
        return unk78.x;
    }
    MtColor getLightColor() const {
        return unk54;
    }
    f32 getAttenuation() const {
        return mAttenuation;
    }
    MtHermiteCurve FUN_006f0ba8() const {
        return mCurve;
    }
    u32 getDistanceType() const {
        return mDistanceType;
    }
    u32 FUN_006f0be0() const { // mDensitySrc
        return static_cast<u8>(mDensitySrc);
    }
    f32 getScatteringMax() const {
        return unk88.y;
    }
    f32 getScatteringMin() const {
        return unk88.x;
    }
    f32 getAccumulationMax() const {
        return mAccumulationMax;
    }
    f32 getExponentDensity() const {
        return mExponentDensity;
    }
    f32 getScatteringDepth() const {
        return unk88.w;
    }
    f32 getLightAttenuation() const {
        return unk78.z;
    }
    f32 getScatteringAttenuation() const {
        return unk88.z;
    }
    f32 getEnd() const {
        return mEnd;
    }
    s8 isZFlip() const {
        return mZFlip;
    }
    f32 getStart() const {
        return mStart;
    }
    f32 getDeltaZ() const {
        return mDeltaZ;
    }
    template <u32 N> MtColor FUN_007fd13c() const { // Color0 to Color8
        return mColor[N];
    }

    void setDensity(f32 density);
    void FUN_004769ec(s8 flip); // mZFlip
    void setColorLUT(u32 lut);
    void setLightMax(f32 value);
    void setLightMin(f32 value);
    void setLightColor(const MtColor& color);
    void setAttenuation(f32 attenuation);
    void FUN_00477bf4(const MtHermiteCurve& curve); // mCurve
    void setDistanceType(u32 type);
    void FUN_00477ef0(u32 source); // mDensitySrc
    void setScatteringMax(f32 value);
    void setScatteringMin(f32 value);
    void setAccumulationMax(f32 value);
    void setExponentDensity(f32 density);
    void setScatteringDepth(f32 depth);
    void setLightAttenuation(f32 attenuation);
    void setScatteringAttenuation(f32 attenuation);
    void setEnd(f32 end);
    void setStart(f32 start);
    void setDeltaZ(f32 delta);
    template <u32 N> void FUN_007f48e8(const MtColor& color); // Color0 to Color8

    void FUN_00476a48();                // makes the textures of the colour tables
    void FUN_00477c40();                // fills in what is handed to the draw context
    void FUN_00478464(uCamera* camera); // makes the texture of the distance table

    MtColor mColor[9];
    MtColor unk54;         // LightColor
    bool unk58;            // the distance table has to be made again
    nDraw::Texture* unk5C; // the distance table
    bool unk60;            // what is handed over has to be filled in again
    u32 mDensitySrc;
    bool unk68;
    f32 mAccumulationMax;
    u32 mColorLUT;
    MtVector4 unk78; // LightMin, LightMax and LightAttenuation, in x, y and z
    MtVector4 unk88; // ScatteringMin, ScatteringMax, ScatteringAttenuation and ScatteringDepth
    f32 mAttenuation;
    u32 mViewportNo;
    bool unkA0;               // the colour tables have to be made again
    nDraw::Texture* unkA4[3]; // the red, green and blue of the colours, as tables
    MtMatrix unkB0;           // the projection the distance table was made for
    u32 mDistanceType;        // picks the curve of the distance table
    f32 mStart;
    f32 mEnd;
    f32 mDensity;
    f32 mExponentDensity;
    MtHermiteCurve mCurve;
    f32 mDeltaZ;
    s8 mZFlip;
    Unk006ab59c unk14C[2];          // what is handed to the draw context, filled in turn
    u32 unk1A4;                     // the one that was filled last
    bool unk1A8;                    // the two states have to be made again
    nDraw::RasterizerState* unk1AC; // the two states the gas is drawn with
    nDraw::RasterizerState* unk1B0;
};

#endif
