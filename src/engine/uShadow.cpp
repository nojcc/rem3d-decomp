#include "engine/MtMath.h"
#include "engine/MtMatrix.h"
#include "engine/MtPropertyList.h"
#include "engine/nDrawRasterizerState.h"
#include "engine/nDrawSamplerState.h"
#include "engine/nDrawTexture.h"
#include "engine/sScene.h"
#include "engine/uLight.h"
#include "engine/uPointShadow.h"
#include "engine/uSpotShadow.h"
#include "engine/uUniformShadow.h"

#include <float.h>

// What the two states of a shadow map are made from.
const nDraw::RasterizerState::Desc sRasterizerDesc = { 1, 2, 2, { 0, 0, 0 }, 0, 0, 1.0f, 0.0f, 10.0f };
const nDraw::SamplerState::Desc sSamplerDesc = { 0,    2,   2, 0x82, 0, { 0, 0 }, FLT_MAX, { 0.0f, 0.0f, 0.0f, 0.0f },
                                                 1.0f, 0.0f };

// The faces of the cube that a point light's map is made of: where each looks (+x, -x, +y, -y, +z, -z) and which way is
// up (-y, -y, +z, -z, -y, -y). The file's static initialiser builds both.
extern const MtVector3 DAT_009106b8[6];
extern const MtVector3 DAT_00910718[6];

uSpotShadow::uSpotShadow() {
    unk60 = 2;
    unk64 = 2;
    mLightPos = MtVector3(0.0f, 0.0f, 0.0f);
    mLightDir = MtVector3(0.0f, 0.0f, 1.0f);
    mLightCone = 45.0f;
    mLightSpread = 15.0f;
}

// Whether the object is of the type, and the object as that type if it is; the names are ours.
template <class T> inline bool isA(const MtObject* object) {
    return object->getDTI()->isKindOf(T::DTI);
}

template <class T> inline T* toClass(MtObject* object) {
    if (isA<T>(object)) {
        return static_cast<T*>(object);
    }
    return 0;
}

inline void uShadow::checkTargetLight() {
    cUnit* light = static_cast<cUnit*>(mpTargetLight);
    if (light && !(light->mBeFlag == 2 || light->mBeFlag == 1)) {
        mpTargetLight = 0;
    }
}

inline void uShadow::updateRasterizerState() {
    nDraw::RasterizerState::Desc desc = sRasterizerDesc;
    desc.unk10 = 2;
    desc.unk00_24 = 2;
    desc.unk1C = 1.0f / mShadowViewDistance;
    if (mpRasterizerState) {
        mpRasterizerState->FUN_006024dc();
        mpRasterizerState = 0;
    }
    mpRasterizerState = new (16) nDraw::RasterizerState(desc);
}

MtObject* uShadow::MyDTI::newInstance() const {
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
    if ((static_cast<cDraw*>(context)->unk1D4_16 & 1) && !mStandBy) {
        vf44(context);
    }
}

void uShadow::vf40(void* context) {
    nDraw::SamplerState* sampler = mpSamplerState;
    sampler->mRefFrame = DAT_008bfd2c + 1;
    static_cast<cDraw*>(context)->unk614 = sampler;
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
    list->FUN_002234b8(MtProperty(this, "Common", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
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
    list->FUN_002234b8(MtProperty(this, "Textures", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mpDepthMap", reinterpret_cast<MtObject**>(&mpDepthMap),
                                  MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END, 0));
}

void uUniformShadow::vf10(MtPropertyList* list) {
    FUN_0066b430(list);
    list->FUN_002234b8(MtProperty(this, "uUniformShadow", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mLightDir", &mLightDir));
    list->FUN_002234b8(MtProperty(this, "mTargetLightEnable", &mTargetLightEnable));
    list->FUN_002234b8(MtProperty(this, "mpTargetLight", &mpTargetLight, MtProperty::ATTR_10));
    list->FUN_002234b8(MtProperty(this, "mShadowViewSize", &mShadowViewSize));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END, 0));
}

void uSpotShadow::vf10(MtPropertyList* list) {
    FUN_0066b430(list);
    list->FUN_002234b8(MtProperty(this, "uSpotShadow", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mLightPos", &mLightPos));
    list->FUN_002234b8(MtProperty(this, "mLightDir", &mLightDir));
    list->FUN_002234b8(MtProperty(this, "mLightCone", &mLightCone));
    list->FUN_002234b8(MtProperty(this, "mLightSpread", &mLightSpread));
    list->FUN_002234b8(MtProperty(this, "mTargetLightEnable", &mTargetLightEnable));
    list->FUN_002234b8(MtProperty(this, "mpTargetLight", &mpTargetLight, MtProperty::ATTR_10));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END, 0));
}

void uPointShadow::vf10(MtPropertyList* list) {
    FUN_0066b430(list);
    list->FUN_002234b8(MtProperty(this, "uPointShadow", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mLightPos", &mLightPos));
    list->FUN_002234b8(MtProperty(this, "mTargetLightEnable", &mTargetLightEnable));
    list->FUN_002234b8(MtProperty(this, "mpTargetLight", &mpTargetLight, MtProperty::ATTR_10));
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

void uUniformShadow::vf44(void* context) {
    if (mpDepthMap) {
        MtMatrix view;
        MtMatrix proj;
        FUN_0023e3d8(context, &view, &proj);
        FUN_0066b12c(context, view, proj, MtRect(0, 0, mMapSize, mMapSize), 0);
    }
}

#ifdef NON_MATCHING
// 35 words differ: the locals are where the original has them, but it loads the light's members in another order and
// stores the target before the eye.
void uSpotShadow::FUN_001dbefc(void* context, u32 arg1) {
    if (mpDepthMap) {
        const MtVector3& offset = static_cast<cDraw*>(context)->unkE0;
        MtMatrix view;
        MtMatrix proj;
        MtVector3 target;
        MtVector3 eye(mLightPos.x + offset.x, mLightPos.y + offset.y, mLightPos.z + offset.z);
        MtVector3 up;
        up.x = 0.0f;
        target = MtVector3(eye.x + mLightDir.x, eye.y + mLightDir.y, eye.z + mLightDir.z);
        if (fabsf(mLightDir.y) > 0.9999f) {
            up.y = 0.0f;
            up.z = 1.0f;
        } else {
            up.y = 1.0f;
            up.z = 0.0f;
        }
        view.FUN_0066c6f8(eye, target, up);
        proj.FUN_0066d114(16.0f, mShadowViewDistance, mLightCone * MT_DEG_TO_RAD, 1.0f);
        FUN_0066b12c(context, view, proj, MtRect(0, 0, mMapSize, mMapSize), 0);
    }
}

// With the two arrays defined static in this file 7 words differ: the angle and the far distance are loaded the other
// way round, and two additions of addresses are swapped. They are not defined yet, because the initialiser that builds
// them also registers the classes.
void uPointShadow::FUN_001fa9a8(void* context, u32 arg1) {
    if (mpDepthMap) {
        const MtVector3& offset = static_cast<cDraw*>(context)->unkE0;
        MtVector3 eye(mLightPos.x + offset.x, mLightPos.y + offset.y, mLightPos.z + offset.z);
        MtMatrix proj;
        proj.FUN_0066d114(16.0f, mShadowViewDistance, MT_PI * 0.5f, 1.0f);
        for (u32 i = 0; i < 6; i++) {
            MtMatrix view;
            view.FUN_0066c6f8(
                eye, MtVector3(eye.x + DAT_009106b8[i].x, eye.y + DAT_009106b8[i].y, eye.z + DAT_009106b8[i].z),
                DAT_00910718[i]);
            FUN_0066b12c(context, view, proj, MtRect(0, 0, mMapSize, mMapSize), i);
        }
    }
}
#endif

void uUniformShadow::vf24() {
    checkTargetLight();
    if (mTargetLightEnable && mpTargetLight && isA<uInfiniteLight>(mpTargetLight)) {
        uInfiniteLight* light = toClass<uInfiniteLight>(mpTargetLight);
        mLightDir = light->unkE0;
    }
    if (unk7C) {
        unk7C = false;
        f32 nearZ = 100.0f;
        f32 farZ = mBackforwardViewDistance + mShadowViewDistance;
        nDraw::SamplerState::Desc desc = sSamplerDesc;
        desc.unk00_8 = 3;
        desc.unk00_11 = 3;
        desc.unk00_0 = 6;
        desc.unk10[0] = 1.0f;
        desc.unk10[1] = 1.0f;
        desc.unk10[2] = 1.0f;
        desc.unk10[3] = 1.0f;
        desc.unk20 = mShadowDepthScale / mMapSize;
        desc.unk24 = mShadowDepthBias / (farZ - nearZ) + nearZ / (farZ - nearZ);
        desc.unk00_31 = false;
        if (mpSamplerState) {
            mpSamplerState->FUN_006024dc();
            mpSamplerState = 0;
        }
        mpSamplerState = new (16) nDraw::SamplerState(desc);
    }
}

void uSpotShadow::vf24() {
    checkTargetLight();
    if (mTargetLightEnable && mpTargetLight && isA<uSpotLight>(mpTargetLight)) {
        uSpotLight* light = toClass<uSpotLight>(mpTargetLight);
        mLightDir = light->unk120;
        mLightPos = light->unk110;
        mLightCone = light->unk138;
        mLightSpread = light->unk13C;
        mShadowViewDistance = light->unk134;
    }
    if (unk7C) {
        unk7C = false;
        f32 nearZ = 16.0f;
        f32 farZ = mShadowViewDistance;
        nDraw::SamplerState::Desc desc = sSamplerDesc;
        desc.unk00_8 = 3;
        desc.unk00_11 = 3;
        desc.unk00_0 = 6;
        desc.unk10[0] = 1.0f;
        desc.unk10[1] = 1.0f;
        desc.unk10[2] = 1.0f;
        desc.unk10[3] = 1.0f;
        desc.unk20 = mShadowDepthScale / mMapSize;
        desc.unk24 = mShadowDepthBias / (farZ - nearZ) + nearZ / (farZ - nearZ);
        desc.unk00_31 = true;
        if (mpSamplerState) {
            mpSamplerState->FUN_006024dc();
            mpSamplerState = 0;
        }
        mpSamplerState = new (16) nDraw::SamplerState(desc);
    }
    if (unk7D) {
        unk7D = false;
        updateRasterizerState();
    }
}

#ifdef NON_MATCHING
// 8 words differ: in the copy of the light's position two float registers change places.
void uPointShadow::vf24() {
    checkTargetLight();
    if (mTargetLightEnable && mpTargetLight && isA<uPointLight>(mpTargetLight)) {
        uPointLight* light = toClass<uPointLight>(mpTargetLight);
        mLightPos = light->unkF0;
    }
    if (unk7C) {
        unk7C = false;
        f32 nearZ = 16.0f;
        f32 farZ = mShadowViewDistance;
        nDraw::SamplerState::Desc desc = sSamplerDesc;
        desc.unk00_8 = 3;
        desc.unk00_11 = 3;
        desc.unk00_0 = 6;
        desc.unk10[0] = 1.0f;
        desc.unk10[1] = 1.0f;
        desc.unk10[2] = 1.0f;
        desc.unk10[3] = 1.0f;
        desc.unk20 = mShadowDepthScale / mMapSize;
        desc.unk24 = mShadowDepthBias / (farZ - nearZ) + nearZ / (farZ - nearZ);
        desc.unk00_31 = true;
        if (mpSamplerState) {
            mpSamplerState->FUN_006024dc();
            mpSamplerState = 0;
        }
        mpSamplerState = new (16) nDraw::SamplerState(desc);
    }
    if (unk7D) {
        unk7D = false;
        updateRasterizerState();
    }
}
#endif

#ifdef NON_MATCHING
// 149 of 226 words differ, nearly all in which registers hold the values: the size is the original's, and so are the
// calls and the constants. The products are spelled out because the vectors have no operators for them.
void uUniformShadow::FUN_0023e3d8(void* context, MtMatrix* view, MtMatrix* proj) {
    f32 width = (mShadowViewSize.x - mShadowViewSize.y) * 1.4142135f;
    f32 nearSize = mShadowViewSize.x;
    f32 farSize = mShadowViewSize.y;
    MtVector3 dir(static_cast<cDraw*>(context)->FUN_0048dd54());
    MtVector3 pos(static_cast<cDraw*>(context)->FUN_0048dd64());
    MtVector3 nearOffset(dir.x * nearSize, dir.y * nearSize, dir.z * nearSize);
    MtVector3 farOffset(dir.x * farSize, dir.y * farSize, dir.z * farSize);
    MtVector3 nearPos(pos.x + nearOffset.x, pos.y + nearOffset.y, pos.z + nearOffset.z);
    MtVector3 farPos(pos.x + farOffset.x, pos.y + farOffset.y, pos.z + farOffset.z);
    MtVector3 center;
    center.x = (nearPos.x + farPos.x) * 0.5f;
    center.y = (nearPos.y + farPos.y) * 0.5f;
    center.z = (nearPos.z + farPos.z) * 0.5f;
    MtVector3 up;
    if (fabsf(mLightDir.y) > 0.9999f) {
        up = MtVector3(0.0f, 0.0f, 1.0f);
    } else {
        up = MtVector3(0.0f, 1.0f, 0.0f);
    }
    MtVector3 side = MtCross(mLightDir, up).getNormalized();
    MtVector3 top = MtCross(side, mLightDir).getNormalized();
    f32 step = width / mMapSize * 2.0f;
    f32 y = floorf(MtDot(center, top) / step) * step;
    f32 x = floorf(MtDot(center, side) / step) * step;
    MtVector3 alongPart(mLightDir.x * MtDot(center, mLightDir), mLightDir.y * MtDot(center, mLightDir),
                        mLightDir.z * MtDot(center, mLightDir));
    MtVector3 topPart(top.x * y, top.y * y, top.z * y);
    MtVector3 sidePart(side.x * x, side.y * x, side.z * x);
    MtVector3 upper(alongPart.x + topPart.x, alongPart.y + topPart.y, alongPart.z + topPart.z);
    center.x = upper.x + sidePart.x;
    center.y = upper.y + sidePart.y;
    center.z = upper.z + sidePart.z;
    MtVector3 back(mLightDir.x * mBackforwardViewDistance, mLightDir.y * mBackforwardViewDistance,
                   mLightDir.z * mBackforwardViewDistance);
    MtVector3 eye(center.x + back.x, center.y + back.y, center.z + back.z);
    view->FUN_0066c6f8(eye, center, top);
    f32 nearZ = 100.0f;
    f32 farZ = mBackforwardViewDistance + mShadowViewDistance;
    *proj = MtMatrix::identity();
    proj->v[0].x = 2.0f / width;
    proj->v[1].y = 2.0f / width;
    proj->v[2].z = 1.0f / (nearZ - farZ);
    proj->v[3].z = nearZ / (nearZ - farZ);
}
#endif
