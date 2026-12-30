#include "engine/uGrass2.h"
#include "engine/cDraw.h"
#include "engine/sGrass.h"
#include "engine/sLtShader.h"

#include <string.h>

uGrass2::MyDTI uGrass2::DTI("uGrass2", dtiOf<cUnit>(), sizeof(uGrass2));

MT_NEW_INSTANCE(uGrass2)

rGrass2* uGrass2::FUN_00668c7c() {
    return mpGrass;
}

void uGrass2::FUN_00668c84(rGrass2* grass) {
    if (grass) {
        grass->FUN_00697924();
    }
    releaseResource(mpGrass);
    mpGrass = grass;
    if (grass) {
        const sLtShader::Unk18* constants = sLtShader::getInstance()->unk18[cDraw::STATE_157];
        for (u32 i = 0; i < 3; i++) {
            if (mpGrass->getSetting(i)) {
                for (u32 j = 0; j < 8; j++) {
                    if (unk8918[i][j]) {
                        DTI.FUN_008048e0()->memFree(unk8918[i][j]);
                    }
                    unk8918[i][j] = static_cast<u8*>(DTI.FUN_008048e0()->memAlloc((constants->unk14 & 0xffff) * 4, 16));
                    memcpy(unk8918[i][j], constants->unk20, (constants->unk14 & 0xffff) * 4);
                }
            }
        }
    }
}

void uGrass2::vf10(MtPropertyList* list) {
    cUnit::vf10(list);
    list->FUN_002234b8(MtProperty(this, "mpGrass", "resource",
                                  reinterpret_cast<MtProperty::GetResource>(&uGrass2::FUN_00668c7c),
                                  reinterpret_cast<MtProperty::SetResource>(&uGrass2::FUN_00668c84)));
    list->FUN_002234b8(MtProperty(this, "Fade", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mFadeBeginDistance", &mFadeBeginDistance));
    list->FUN_002234b8(MtProperty(this, "mFadeEndDistance", &mFadeEndDistance));
    list->FUN_002234b8(MtProperty(this, "mNearClipDistance", &mNearClipDistance));
    list->FUN_002234b8(MtProperty(this, "mForcedFade", &mForcedFade));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "RenderOption", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mVisiblePercent", &mVisiblePercent));
    list->FUN_002234b8(MtProperty(this, "mPopping", &mPopping));
    list->FUN_002234b8(MtProperty(this, "mRenderMode", &mRenderMode));
    list->FUN_002234b8(MtProperty(this, "mTextureQuality", &mTextureQuality));
    list->FUN_002234b8(MtProperty(this, "mPCFType", &mPCFType));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "Static Lighting", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "AmbientOcclusionScale", &mAmbientOcclusion.x));
    list->FUN_002234b8(MtProperty(this, "AmbientOcclusionOffset", &mAmbientOcclusion.y));
    list->FUN_002234b8(MtProperty(this, "LightMapScale", &mLightMap.x));
    list->FUN_002234b8(MtProperty(this, "LightMapOffset", &mLightMap.y));
    list->FUN_002234b8(MtProperty(this, "mColorTweak", &mColorTweak));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "Dynamic Lighting", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mLightGroup", &mLightGroup, MtProperty::ATTR_800));
    list->FUN_002234b8(MtProperty(this, "mMaxLightNum", &mMaxLightNum));
    list->FUN_002234b8(MtProperty(this, "mSH", &mSH));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "Dynamic Wind", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mWindGroup", &mWindGroup, MtProperty::ATTR_800));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "mOneFrameTrial", &mOneFrameTrial));
    list->FUN_002234b8(MtProperty(this, "mCacheBeginDistance", &mCacheBeginDistance));
    list->FUN_002234b8(MtProperty(this, "mDebug", &mDebug));
}

void uGrass2::vf28() {
}

void uGrass2::vf18() {
    sGrass::getInstance()->FUN_00619b64(this);
}

#ifdef NON_MATCHING
// 0066ae98. 7 words differ: the original stores the four numbers of the lighting with other registers.
uGrass2::uGrass2() {
    mDrawMode = 1;
    mCacheBeginDistance = 400000.0f;
    mOneFrameTrial = 100;
    mDebug = false;
    mVisiblePercent = 1.0f;
    mpGrass = 0;
    mPopping = true;
    unk3A = false;
    mPCFType = 4;
    mRenderMode = 9;
    mNearClipDistance = 100.0f;
    mFadeBeginDistance = 1000.0f;
    mFadeEndDistance = 40000.0f;
    mForcedFade = false;
    mMaxLightNum = 4;
    mSH = false;
    mLightGroup = 1;
    mWindGroup = 1;
    mAmbientOcclusion = MtVector2(0.0f, 1.0f);
    mLightMap = MtVector2(0.0f, 0.25f);
    mTextureQuality = 0;
    unkE0 = DAT_008edab0;
    mColorTweak = DAT_008eda10;
    memset(unk8918, 0, sizeof(unk8918));
}
#endif

uGrass2::~uGrass2() {
    for (u32 i = 0; i < 3; i++) {
        for (u32 j = 0; j < 8; j++) {
            if (unk8918[i][j]) {
                DTI.FUN_008048e0()->memFree(unk8918[i][j]);
            }
        }
    }
    sGrass::getInstance()->FUN_00619308(this);
    releaseResource(mpGrass);
}
