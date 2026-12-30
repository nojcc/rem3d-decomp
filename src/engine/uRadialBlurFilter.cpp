#include "engine/uRadialBlurFilter.h"
#include "engine/MtPropertyList.h"
#include "engine/cDraw.h"
#include "engine/nDrawScene.h"
#include "engine/nDrawTexture.h"
#include "engine/rTexture.h"
#include "engine/sLtRender.h"

MT_NEW_INSTANCE(uRadialBlurFilter)

uRadialBlurFilter::MyDTI uRadialBlurFilter::DTI("uRadialBlurFilter", dtiOf<uFilter>(), sizeof(uRadialBlurFilter));

uRadialBlurFilter::uRadialBlurFilter() {
    mPriority = 20000;
    unk30 = true;
    mpHalfScene[0] = mpHalfScene[1] = 0;
    nDraw::Scene* scene = sLtRender::getInstance()->unk6c30;
    if (scene) {
        u32 width = scene->unkD4->getRenderTargetView(0)->mWidth;
        u32 height = scene->unkD4->getRenderTargetView(0)->mHeight;
        unk40 = 1 << nDraw::Texture::FUN_005fec1c(width - 1);
        unk44 = 1 << nDraw::Texture::FUN_005fec1c(height - 1);
        mpHalfScene[0] = new (16) nDraw::Texture(DTI.getName(), "HalfScene0", unk40 / 2, unk44 / 2, 1, 1, 3, 2, 0, 2);
        mpHalfScene[1] = new (16) nDraw::Texture(DTI.getName(), "HalfScene1", unk40 / 2, unk44 / 2, 1, 1, 3, 2, 0, 2);
    }
    mParam.mpAlphaMap = 0;
    mParam.mBlendColor = DAT_008edac0;
    mParam.mCenterPos = DAT_008edab0;
    mParam.mBias = MtVector2(0.045f, 0.045f);
    mParam.mMaskUv[0] = DAT_008be5b0;
    mParam.mMaskUv[1] = DAT_008be5b8;
    mParam.mBlendRate = 0.5f;
    mParam.mSampleCount = 3;
    mParam.mMode3D = false;
    mParam.mUvClamp = false;
    mParam.mOld = false;
    mParam.mType2 = false;
    mParam.mStartZ = 0.0f;
    mParam.mEndZ = 10000.0f;
    mParam.mCullingEnable = false;
    mParam.mScreenAttenuateFlag = false;
}

#ifdef NON_MATCHING
// The original keeps this in r6 and the zero in r7; here they are the other way round. 7 of 33 words differ.
uRadialBlurFilter::~uRadialBlurFilter() {
    for (u32 i = 0; i < 2; i++) {
        if (mpHalfScene[i]) {
            mpHalfScene[i]->FUN_006024dc();
            mpHalfScene[i] = 0;
        }
    }
    releaseResource(mParam.mpAlphaMap);
}
#endif

rTexture* uRadialBlurFilter::FUN_0026e0a8() {
    return mParam.mpAlphaMap;
}

void uRadialBlurFilter::FUN_0026e0b0(rTexture* texture) {
    if (mParam.mpAlphaMap != texture) {
        releaseResource(mParam.mpAlphaMap);
        if (texture) {
            texture->FUN_00697924();
        }
        mParam.mpAlphaMap = texture;
    }
}

void uRadialBlurFilter::vf10(MtPropertyList* list) {
    uFilter::vf10(list);
    list->FUN_002234b8(MtProperty(this, "uRadialBlurFilter", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mBlendColor", &mParam.mBlendColor));
    list->FUN_002234b8(MtProperty(this, "mBlendRate", &mParam.mBlendRate));
    list->FUN_002234b8(MtProperty(this, "mSampleCount", &mParam.mSampleCount));
    list->FUN_002234b8(MtProperty(this, "mBias", &mParam.mBias));
    list->FUN_002234b8(MtProperty(this, "mCenterPos", &mParam.mCenterPos));
    list->FUN_002234b8(MtProperty(this, "mMode3D", &mParam.mMode3D));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "AlphaMask", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mpAlphaMap", "resource",
                                  reinterpret_cast<MtProperty::GetResource>(&uRadialBlurFilter::FUN_0026e0a8),
                                  reinterpret_cast<MtProperty::SetResource>(&uRadialBlurFilter::FUN_0026e0b0)));
    list->FUN_002234b8(MtProperty(this, "mMaskUv", mParam.mMaskUv, MtProperty::ATTR_ARRAY, 2));
    list->FUN_002234b8(MtProperty(this, "mUvClamp", &mParam.mUvClamp));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "BlurType", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mOld", &mParam.mOld));
    list->FUN_002234b8(MtProperty(this, "mType2", &mParam.mType2));
    list->FUN_002234b8(MtProperty(this, "Preset New",
                                  reinterpret_cast<MtProperty::Func>(&uRadialBlurFilter::FUN_00270cbc),
                                  MtProperty::ATTR_GROUP | MtProperty::ATTR_BUTTON));
    list->FUN_002234b8(MtProperty(this, "Preset Old",
                                  reinterpret_cast<MtProperty::Func>(&uRadialBlurFilter::FUN_00270cf4),
                                  MtProperty::ATTR_GROUP | MtProperty::ATTR_BUTTON));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "uRadialBlurFilter Option", MtProperty::TYPE_GROUP));
    list->FUN_002234b8(MtProperty(this, "mStartZ", &mParam.mStartZ));
    list->FUN_002234b8(MtProperty(this, "mEndZ", &mParam.mEndZ));
    list->FUN_002234b8(MtProperty(this, "mCullingDir", &mParam.mCullingDir));
    list->FUN_002234b8(MtProperty(this, "mCullingAngleStart", &mParam.mCullingAngleStart));
    list->FUN_002234b8(MtProperty(this, "mCullingAngleEnd", &mParam.mCullingAngleEnd));
    list->FUN_002234b8(MtProperty(this, "mCullingRate", &mParam.mCullingRate));
    list->FUN_002234b8(MtProperty(this, "mCullingEnable", &mParam.mCullingEnable));
    list->FUN_002234b8(MtProperty(this, "mCullingBothDir", &mParam.mCullingBothDir));
    list->FUN_002234b8(MtProperty(this, "mCullingOverlap", &mParam.mCullingOverlap));
    list->FUN_002234b8(MtProperty(this, "mScreenAttenuateFlag", &mParam.mScreenAttenuateFlag));
    list->FUN_002234b8(MtProperty(this, "mScreenAttenuateDist", &mParam.mScreenAttenuateDist));
    list->FUN_002234b8(MtProperty(this, "mScreenAttenuateRate", &mParam.mScreenAttenuateRate));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
}

void uRadialBlurFilter::vf2C(cDraw* draw) {
    if (draw->mState.unkDC) {
        if (mParam.mOld) {
            FUN_0026f698(draw, this, mpHalfScene, mParam, 1.0f);
        } else {
            FUN_0026ecf8(draw, this, mpHalfScene, mParam, 1.0f);
        }
    }
}

void uRadialBlurFilter::FUN_00270cbc() {
    mParam.mBias = MtVector2(0.045f, 0.045f);
    mParam.mBlendRate = 0.5f;
    mParam.mSampleCount = 3;
    mParam.mOld = false;
    mParam.mType2 = false;
}

void uRadialBlurFilter::FUN_00270cf4() {
    mParam.mBias = MtVector2(0.012f, 0.012f);
    mParam.mBlendRate = 0.5f;
    mParam.mSampleCount = 2;
    mParam.mOld = true;
    mParam.mType2 = true;
}
