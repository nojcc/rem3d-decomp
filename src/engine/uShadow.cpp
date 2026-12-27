#include "engine/MtPropertyList.h"
#include "engine/nDrawRasterizerState.h"
#include "engine/nDrawSamplerState.h"
#include "engine/nDrawTexture.h"
#include "engine/sScene.h"
#include "engine/uPointShadow.h"
#include "engine/uSpotShadow.h"
#include "engine/uUniformShadow.h"

#include <float.h>

// What the two states of a shadow map are made from.
const nDraw::RasterizerState::Desc sRasterizerDesc = { 1, 2, 2, { 0, 0, 0 }, 0, 0, 1.0f, 0.0f, 10.0f };
const nDraw::SamplerState::Desc sSamplerDesc = { 0x209200, { 0, 0 }, FLT_MAX, { 0, 0, 0, 0 }, 1.0f, 0 };

MtObject* uShadow::Dti::newInstance() const {
    return 0;
}

#ifdef NON_MATCHING
// The constructors differ in the registers the constants are loaded into: 14 of 41 words and 7 of 44.
MT_NEW_INSTANCE(uUniformShadow)
MT_NEW_INSTANCE(uSpotShadow)
#endif

MT_NEW_INSTANCE(uPointShadow)

#ifdef NON_MATCHING
// Two words differ: the original loads the address of the scene's pointer before it copies the argument.
uShadow::uShadow() {
    sScene::mpInstance->FUN_006212e8(this);
    mpDepthMap = 0;
    mShadowViewDistance = 8192.0f;
    mShadowViewSize = MtVector4(1000.0f, 1000.0f, 0.0f, 0.0f);
    mShadowDepthBias = 0.0f;
    mShadowDepthScale = 1.0f;
    mShadowGroup = 0;
    mAlphaThreshold = 0.125f;
    mBackforwardViewDistance = 4000.0f;
    mTargetLightEnable = false;
    mpTargetLight = 0;
    mMapSize = 0x200;
    mStandBy = false;
    unk72 = false;
    mDrawMode = 1;
    nDraw::RasterizerState::Desc desc = sRasterizerDesc;
    desc.unk10 = 2;
    desc.unk00_24 = 2;
    desc.unk1C = 0.0f;
    mpRasterizerState = new (16) nDraw::RasterizerState(desc);
    mpSamplerState = new (16) nDraw::SamplerState(sSamplerDesc);
    unk7C = true;
    unk7D = true;
}
#endif

uShadow::~uShadow() {
    sScene::mpInstance->FUN_0062133c(this);
    if (mpRasterizerState) {
        mpRasterizerState->FUN_006024dc();
        mpRasterizerState = 0;
    }
    if (mpSamplerState) {
        mpSamplerState->FUN_006024dc();
        mpSamplerState = 0;
    }
    if (mpDepthMap) {
        mpDepthMap->FUN_006024dc();
        mpDepthMap = 0;
    }
}

void uShadow::vf18() {
    unk72 = true;
    if (!mStandBy && !mpDepthMap) {
        vf48();
    }
}

void uShadow::vf2C(void* context) {
    if ((static_cast<Unk00620178*>(context)->unk1D4_16 & 1) && !mStandBy) {
        vf44(context);
    }
}

void uShadow::vf40(void* context) {
    nDraw::SamplerState* sampler = mpSamplerState;
    sampler->mRefFrame = DAT_008bfd2c + 1;
    static_cast<Unk00620178*>(context)->unk614 = sampler;
}

void uShadow::vf48() {
    if (unk72 && !mStandBy) {
        mpDepthMap = new (16) nDraw::Texture(mMapSize, mMapSize, 1, 1, 8, 2, 0, 2, 0, 0, 0);
        if (!mpDepthMap->unk18 || mpDepthMap->FUN_00716930()) {
            if (mpDepthMap) {
                mpDepthMap->FUN_006024dc();
                mpDepthMap = 0;
            }
        }
    }
}

void uShadow::setMapSize(u32 size) {
    if (size > 0x200) {
        size = 0x200;
    }
    u32 mapSize = 1;
    while (mapSize < size) {
        mapSize <<= 1;
    }
    if (mMapSize != mapSize) {
        mMapSize = mapSize;
        if (mpDepthMap) {
            mpDepthMap->FUN_006024dc();
            mpDepthMap = 0;
        }
        vf48();
        unk7C = true;
    }
}

void uShadow::setStandBy(bool standBy) {
    if (mStandBy != standBy) {
        mStandBy = standBy;
        if (standBy) {
            if (mpDepthMap) {
                mpDepthMap->FUN_006024dc();
                mpDepthMap = 0;
            }
        } else {
            vf48();
        }
    }
}

void uShadow::setShadowDepthBias(f32 value) {
    if (mShadowDepthBias != value) {
        mShadowDepthBias = value;
        unk7C = true;
    }
}

void uShadow::setShadowDepthScale(f32 value) {
    if (mShadowDepthScale != value) {
        mShadowDepthScale = value;
        unk7C = true;
    }
}

void uShadow::setShadowViewDistance(f32 value) {
    if (mShadowViewDistance != value) {
        mShadowViewDistance = value;
        unk7C = true;
        unk7D = true;
    }
}

void uShadow::setBackforwardViewDistance(f32 value) {
    if (mBackforwardViewDistance != value) {
        mBackforwardViewDistance = value;
        unk7C = true;
    }
}

void uShadow::FUN_0066b430(MtPropertyList* list) {
    cUnit::vf10(list);
    list->FUN_002234b8(MtProperty(this, "Common", MtProperty::TYPE_GROUP, 4));
    list->FUN_002234b8(MtProperty(this, "mShadowGroup", &mShadowGroup));
    list->FUN_002234b8(MtProperty(this, "mMapSize", MtProperty::TYPE_U32, &uShadow::getMapSize, &uShadow::setMapSize));
    list->FUN_002234b8(MtProperty(this, "mShadowViewDistance", MtProperty::TYPE_F32, &uShadow::getShadowViewDistance,
                                  &uShadow::setShadowViewDistance));
    list->FUN_002234b8(MtProperty(this, "mShadowDepthBias", MtProperty::TYPE_F32, &uShadow::getShadowDepthBias,
                                  &uShadow::setShadowDepthBias));
    list->FUN_002234b8(MtProperty(this, "mShadowDepthScale", MtProperty::TYPE_F32, &uShadow::getShadowDepthScale,
                                  &uShadow::setShadowDepthScale));
    list->FUN_002234b8(MtProperty(this, "mAlphaThreshold", &mAlphaThreshold));
    list->FUN_002234b8(MtProperty(this, "mBackforwardViewDistance", MtProperty::TYPE_F32,
                                  &uShadow::getBackforwardViewDistance, &uShadow::setBackforwardViewDistance));
    list->FUN_002234b8(MtProperty(this, "mStandBy", MtProperty::TYPE_BOOL, &uShadow::isStandBy, &uShadow::setStandBy));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END, 0));
    list->FUN_002234b8(MtProperty(this, "Textures", MtProperty::TYPE_GROUP, 4));
    list->FUN_002234b8(MtProperty(this, "mpDepthMap", reinterpret_cast<MtObject**>(&mpDepthMap),
                                  MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END, 0));
}

void uUniformShadow::vf10(MtPropertyList* list) {
    FUN_0066b430(list);
    list->FUN_002234b8(MtProperty(this, "uUniformShadow", MtProperty::TYPE_GROUP, 4));
    list->FUN_002234b8(MtProperty(this, "mLightDir", &mLightDir));
    list->FUN_002234b8(MtProperty(this, "mTargetLightEnable", &mTargetLightEnable));
    list->FUN_002234b8(MtProperty(this, "mpTargetLight", &mpTargetLight, 16));
    list->FUN_002234b8(MtProperty(this, "mShadowViewSize", &mShadowViewSize));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END, 0));
}

void uSpotShadow::vf10(MtPropertyList* list) {
    FUN_0066b430(list);
    list->FUN_002234b8(MtProperty(this, "uSpotShadow", MtProperty::TYPE_GROUP, 4));
    list->FUN_002234b8(MtProperty(this, "mLightPos", &mLightPos));
    list->FUN_002234b8(MtProperty(this, "mLightDir", &mLightDir));
    list->FUN_002234b8(MtProperty(this, "mLightCone", &mLightCone));
    list->FUN_002234b8(MtProperty(this, "mLightSpread", &mLightSpread));
    list->FUN_002234b8(MtProperty(this, "mTargetLightEnable", &mTargetLightEnable));
    list->FUN_002234b8(MtProperty(this, "mpTargetLight", &mpTargetLight, 16));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END, 0));
}

void uPointShadow::vf10(MtPropertyList* list) {
    FUN_0066b430(list);
    list->FUN_002234b8(MtProperty(this, "uPointShadow", MtProperty::TYPE_GROUP, 4));
    list->FUN_002234b8(MtProperty(this, "mLightPos", &mLightPos));
    list->FUN_002234b8(MtProperty(this, "mTargetLightEnable", &mTargetLightEnable));
    list->FUN_002234b8(MtProperty(this, "mpTargetLight", &mpTargetLight, 16));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END, 0));
}

void uSpotShadow::vf44(void* context) {
    FUN_001dbefc(context, (unk04_10 & 4) != 0);
}

void uPointShadow::vf44(void* context) {
    FUN_001fa9a8(context, (unk04_10 & 4) != 0);
}

void uPointShadow::vf48() {
    if (unk72 && !mStandBy) {
        mpDepthMap = new (16) nDraw::Texture(mMapSize, mMapSize, 1, 6, 8, 2, 8, 2, 0, 0, 0);
        if (!mpDepthMap->unk18 || mpDepthMap->FUN_00716930()) {
            if (mpDepthMap) {
                mpDepthMap->FUN_006024dc();
                mpDepthMap = 0;
            }
        }
    }
}
