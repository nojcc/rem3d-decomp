#include "engine/cGUIObjColorAdjust.h"

#include "engine/Draw.h"
#include "engine/MtMath.h"

#ifdef NON_MATCHING
// The copies of the scale's constant take two registers in the other order (2 words).
MT_NEW_INSTANCE(cGUIObjColorAdjust)
#endif

void cGUIObjColorAdjust::FUN_002747f0(const MtVector4& scale) {
    mColorScale.x = MtMin(scale.x, 2.0f);
    mColorScale.y = MtMin(scale.y, 2.0f);
    mColorScale.z = MtMin(scale.z, 2.0f);
    mColorScale.w = MtMin(scale.w, 2.0f);
}

void cGUIObjColorAdjust::FUN_00274a90(const MtColor& color) {
    mAmbientColor = color;
}

void cGUIObjColorAdjust::FUN_00274a9c(u32 control) {
    if (mColorControl != control) {
        mColorControl = control;
    }
}

void cGUIObjColorAdjust::vf2C(Draw* context) {
    if (!mColorControl) {
        context->FUN_0046b3d0();
    }
}

void cGUIObjColorAdjust::vf24(Draw* context) {
    if (!mColorControl) {
        u32 rgba = mAmbientColor.rgba;
        context->FUN_0046b5e8(mColorScale, MtVector4((rgba & 0xff) / 255.0f, ((rgba >> 8) & 0xff) / 255.0f,
                                                     ((rgba >> 16) & 0xff) / 255.0f, (rgba >> 24) / 255.0f));
    }
}

cGUIObjColorAdjust::~cGUIObjColorAdjust() {
}

MtVector4 cGUIObjColorAdjust::FUN_006cdd80() const {
    return mColorScale;
}

MtColor cGUIObjColorAdjust::FUN_006cdda4() const {
    return mAmbientColor;
}

u32 cGUIObjColorAdjust::FUN_006cddb0() const {
    return mColorControl;
}
