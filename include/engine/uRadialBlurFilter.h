#ifndef ENGINE_U_RADIAL_BLUR_FILTER_H
#define ENGINE_U_RADIAL_BLUR_FILTER_H

#include "engine/MtVector.h"
#include "engine/uFilter.h"

class cDraw;
class rTexture;

namespace nDraw {
class Texture;
}

class uRadialBlurFilter : public uFilter {
    MT_CLASS(uRadialBlurFilter)

    // What the blur is drawn with; uMultiBlurFilter passes one of its own to the drawing functions. The name is ours.
    struct Param {
        MtVector3 mBlendColor;
        MtVector3 mCenterPos;
        MtVector2 mBias;
        MtVector2 mMaskUv[2];
        rTexture* mpAlphaMap;
        f32 mBlendRate;
        u32 mSampleCount;
        bool mMode3D;
        bool mUvClamp;
        bool mOld;
        bool mType2;
        f32 mStartZ;
        f32 mEndZ;
        MtVector3 mCullingDir;
        f32 mCullingAngleStart;
        f32 mCullingAngleEnd;
        f32 mCullingRate;
        bool mCullingEnable;
        bool mCullingBothDir;
        bool mCullingOverlap;
        bool mScreenAttenuateFlag;
        f32 mScreenAttenuateDist;
        f32 mScreenAttenuateRate;
    };

    uRadialBlurFilter();
    virtual ~uRadialBlurFilter();
    virtual void vf10(MtPropertyList* list);
    virtual void vf2C(cDraw* draw);

    rTexture* FUN_0026e0a8(); // the alpha map
    void FUN_0026e0b0(rTexture* texture);
    void FUN_00270cbc(); // the button Preset New
    void FUN_00270cf4(); // the button Preset Old

    // Draw the blur through the two textures of half the screen's size; the second one for mOld.
    static void FUN_0026ecf8(cDraw* draw, uFilter* filter, nDraw::Texture** halfScene, const Param& param, f32 rate);
    static void FUN_0026f698(cDraw* draw, uFilter* filter, nDraw::Texture** halfScene, const Param& param, f32 rate);

    nDraw::Texture* mpHalfScene[2];
    s32 unk40; // probably the screen's width, rounded up to a power of two
    s32 unk44; // probably its height, the same way
    Param mParam;
};

#endif
