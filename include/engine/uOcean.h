#ifndef ENGINE_U_OCEAN_H
#define ENGINE_U_OCEAN_H

#include "engine/MtVector.h"
#include "engine/cUnit.h"

class rModel;
class rTexture;

namespace nDraw {
class Resource;
class Texture;
class VertexBuffer;
} // namespace nDraw

// A table of 32-bit values, probably, and what it is worked out from. The names are ours.
struct Unk0069a71c {
    struct Desc {
        Desc(u32 kind, f32 value) : mKind(kind), mFormat(13), mWidth(512), mHeight(1) {
            mValues[0] = 0.0f;
            mValues[1] = 1.0f;
            mValues[2] = value;
        }

        u32 mKind;
        u32 mFormat;
        u32 mWidth;
        u32 mHeight;
        f32 mValues[12];
    };

    void FUN_0069a71c(const Desc& desc);

    u32 mTexels[512];
};

// The properties give most of the members' names; the others and the names of the functions are ours.
class uOcean : public cUnit {
    MT_CLASS(uOcean)

    uOcean();
    virtual ~uOcean();
    virtual void vf10(MtPropertyList* list);
    virtual void vf20();
    virtual void vf2C(cDraw* draw);

    void FUN_0064b29c(); // probably makes the mesh
    u32 FUN_0064b6f0();  // X of the mesh
    void FUN_0064b700(u32 x);
    u32 FUN_0064b6f8(); // Z of the mesh
    void FUN_0064b718(u32 z);
    f32 FUN_0064c448(); // the Fresnel factor
    void FUN_0064c458(f32 factor);
    f32 FUN_0064c450(); // the specular power
    void FUN_0064c56c(f32 power);
    MtVector2 FUN_0064b730(); // BaseOffset
    void FUN_0064b73c(const MtVector2& offset);
    MtVector2 FUN_0064c428(); // NormalOffset
    void FUN_0064c434(const MtVector2& offset);
    MtVector2 FUN_0064c680(); // BaseOffsetSpeed
    void FUN_0064c68c(const MtVector2& speed);
    MtVector2 FUN_0064c6a0(); // NormalOffsetSpeed
    void FUN_0064c6ac(const MtVector2& speed);

    MtVector3 mPosition;
    MtVector3 mScale;
    f32 mBaseMapRepeatFactor;
    f32 mNormalMapRepeatFactor;
    f32 mPeakFactor;
    f32 mFrequencyFactor;
    f32 mWeight;
    f32 mFresnelFactor;
    f32 mSpecularPower;
    MtVector4 mOffset;      // of the base map in x and y, of the normal map in z and w
    MtVector4 mOffsetSpeed; // the same way
    bool mUseModelTexcoord;
    u32 mGridX;
    u32 mGridZ;
    rTexture* mpTexture;
    rTexture* mpNormalTexture;
    nDraw::Texture* mpSpecularMap; // probably, drawn up from the specular power
    nDraw::Texture* mpFresnelMap;  // probably, from the Fresnel factor
    nDraw::VertexBuffer* mpVertexBuffer;
    nDraw::Resource* mpIndexBuffer; // probably; its class is not declared
    u32 unkB4;
    MtVector4 mDeepColor;
    MtVector4 mSurfaceColor;
    MtVector4 mBaseDiffuse;
    MtVector4 mBaseAmbient;
    rModel* mpModel;
    u32 mLightGroup;
    u32 mWindGroup;
    u32 unk104;
};

#endif
