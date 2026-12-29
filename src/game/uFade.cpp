#include "game/uFade.h"

#include "engine/MtPropertyList.h"
#include "engine/rTexture.h"
#include "engine/sResource.h"

namespace mercs {

uFade::MyDTI uFade::DTI("uFade", dtiOf<cUnit>(), sizeof(uFade), 0, 0, 0, 1);

#ifdef NON_MATCHING
// 006fc1ac. One word longer: the original passes the timer's address on to FUN_005f2234 in the register it
// already has.
MT_NEW_INSTANCE(uFade)
#endif

void uFade::vf10(MtPropertyList* list) {
    uImagePlaneFilter::vf10(list);
    list->FUN_002234b8(MtProperty(this, "mSrcColor", &mSrcColor));
    list->FUN_002234b8(MtProperty(this, "mDstColor", &mDstColor));
    list->FUN_002234b8(MtProperty(this, "mCurColor", &mCurColor));
    list->FUN_002234b8(MtProperty(this, "mIsActive", &mIsActive));
    list->FUN_002234b8(MtProperty(this, "mIsEnd", &mIsEnd));
    list->FUN_002234b8(MtProperty(this, "mIsWait", &mIsWait));
}

void uFade::FUN_004e9f44() {
    if (mIsActive) {
        mIsActive = false;
    }
}

void uFade::vf2C(cDraw* draw) {
    if (mIsActive) {
        uImagePlaneFilter::vf2C(draw);
    }
}

void uFade::vf3C() {
    if (!isFix() && cUnit::vf0C()) {
        mBeFlag = 3;
    }
}

#ifdef NON_MATCHING
// 004e9f98. 37 words off: the original extracts the channels of mSrcColor later and adds them after the
// shift, two words more than this.
// The colour ratio / 256 of the way from one colour to another. The name is ours.
static inline void blend(MtColor& out, MtColor from, MtColor to, s32 ratio) {
    out.c.r = from.c.r + (((to.c.r - from.c.r) * ratio) >> 8);
    out.c.g = from.c.g + (((to.c.g - from.c.g) * ratio) >> 8);
    out.c.b = from.c.b + (((to.c.b - from.c.b) * ratio) >> 8);
    out.c.a = from.c.a + (((to.c.a - from.c.a) * ratio) >> 8);
}

void uFade::vf20() {
    uImagePlaneFilter::vf20();
    if (mIsActive) {
        if (mIsEnd) {
            if ((mCurColor.rgba & 0xff000000) == 0) {
                mIsActive = false;
            }
        } else if (!mIsWait) {
            bool end = unk11C.FUN_005e5334();
            s32 ratio = static_cast<s32>(unk11C.FUN_00715d7c() * 256.0f);
            blend(mCurColor, mSrcColor, mDstColor, ratio);
            MtVector4 color = unk38;
            color.w = (mCurColor.rgba >> 24) * (1.0f / 255.0f);
            FUN_0026d858(color);
            if (end) {
                mIsEnd = true;
            }
        }
    }
}
#endif

void uFade::vf18() {
    cUnit::vf18();
    rTexture* texture =
        static_cast<rTexture*>(sResource::mpInstance->vf30(rTexture::DTI, "game\\system\\Black_NOMIP_BM", 1));
    FUN_0026b318(texture);
    if (texture) {
        texture->FUN_00697960();
    }
    unk34 = 0x07fffffe;
    unk32 = 6;
    unk10C = 1;
    setUnk4C(MtVector2(0.0f, 0.0f));
    setUnk54(MtVector2(1.0f, 1.0f));
}

uFade::uFade() {
    const MtColor black = DAT_008b6494;
    mCurColor = black;
    mSrcColor = black;
    mDstColor = black;
    unk11C.FUN_005f2234();
    mIsActive = false;
    mIsEnd = false;
    mIsWait = false;
    mDrawMode = 1;
}

uFade::~uFade() {
}

} // namespace mercs
