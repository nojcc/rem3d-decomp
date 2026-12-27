#include "engine/uBaseModel.h"
#include <string.h>

// The class's registration is not defined here yet. The original's initialiser for this file (0x7494ac) also fills
// two vectors that follow the DTI object in memory, and defining them here places them ahead of it.
MT_NEW_INSTANCE(uBaseModel)

void uBaseModel::FUN_00182de4(s32 type) {
    mLODType = type;
}

nDraw::Resource* uBaseModel::FUN_00182e38(u32 no) {
    return mpMaterials[no];
}

u32 uBaseModel::FUN_00182e44() {
    return 128;
}

void uBaseModel::FUN_00182e4c(nDraw::Resource* material, u32 no) {
    if (mpMaterials[no] != material) {
        releaseMaterial(no);
        mpMaterials[no] = material;
        if (material) {
            material->FUN_006023ec();
        }
        unk1CC = -1;
        releaseUnk1D0();
    }
}

void uBaseModel::FUN_00182ecc(u32 num) {
}

u32 uBaseModel::FUN_00182fac() {
    return mCacheMode;
}

void uBaseModel::FUN_00182fd4(u32 mode) {
    if (mode != mCacheMode) {
        mCacheMode = mode;
        releaseUnk1D0();
    }
}

// NON_MATCHING: the original shifts the mask in a register of its own before clearing with it; this is one
// instruction short.
#ifdef NON_MATCHING
void uBaseModel::FUN_00183024(bool disp, u32 no) {
    unk108[no >> 5] = (unk108[no >> 5] & ~(1 << (no & 31))) | (disp << (no & 31));
}
#endif

void uBaseModel::FUN_001830a4(u32 flags) {
    mDebugFlags = flags;
}

void uBaseModel::vf10(MtPropertyList* list) {
    uCoord::vf10(list);
    list->FUN_002234b8(MtProperty(this, "ModelData", MtProperty::TYPE_GROUP, 4));
    list->FUN_002234b8(MtProperty(this, "mpModel", "resource",
                                  reinterpret_cast<MtProperty::GetResource>(&uBaseModel::FUN_006bc81c),
                                  reinterpret_cast<MtProperty::SetResource>(&uBaseModel::vf50)));
    list->FUN_002234b8(MtProperty(this, "Parts", MtProperty::TYPE_GROUP, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "AllOn", static_cast<MtProperty::Event32>(&uBaseModel::FUN_00184104), 1));
    list->FUN_002234b8(MtProperty(this, "AllOff", static_cast<MtProperty::Event32>(&uBaseModel::FUN_00184104), 0));
    list->FUN_002234b8(MtProperty(this, "PartsDisp", MtProperty::TYPE_BOOL, &uBaseModel::FUN_006bc768,
                                  &uBaseModel::FUN_00183024, 0, &uBaseModel::FUN_00182e44, &uBaseModel::FUN_00182ecc));
    list->FUN_002234b8(MtProperty(this, "Lighting", MtProperty::TYPE_GROUP, MtProperty::ATTR_GROUP | 4));
    list->FUN_002234b8(MtProperty(this, "mLightGroup", &mLightGroup, 0x800));
    list->FUN_002234b8(MtProperty(this, "mLightAttr", &mLightAttr));
    list->FUN_002234b8(
        MtProperty(this, "mMaxLightNum", MtProperty::TYPE_U32, &uBaseModel::FUN_00183ae0, &uBaseModel::FUN_00183d70));
    list->FUN_002234b8(MtProperty(this, "LightReciver", &unk1C4));
    list->FUN_002234b8(MtProperty(this, "Render", MtProperty::TYPE_GROUP, MtProperty::ATTR_GROUP | 4));
    list->FUN_002234b8(
        MtProperty(this, "mVFCullLevel", MtProperty::TYPE_S32, &uBaseModel::FUN_006bc7a0, &uBaseModel::FUN_00183d8c));
    list->FUN_002234b8(
        MtProperty(this, "mLODType", MtProperty::TYPE_S32, &uBaseModel::FUN_006bc758, &uBaseModel::FUN_00182de4));
    list->FUN_002234b8(
        MtProperty(this, "mZPrepassDist", MtProperty::TYPE_S32, &uBaseModel::FUN_006bc7b8, &uBaseModel::FUN_00184178));
    list->FUN_002234b8(
        MtProperty(this, "mPriorityBias", MtProperty::TYPE_S32, &uBaseModel::FUN_006bc7b0, &uBaseModel::FUN_00184144));
    list->FUN_002234b8(
        MtProperty(this, "mShaderQuality", MtProperty::TYPE_S32, &uBaseModel::FUN_006bc7c0, &uBaseModel::FUN_00184230));
    list->FUN_002234b8(
        MtProperty(this, "mCacheMode", MtProperty::TYPE_U32, &uBaseModel::FUN_00182fac, &uBaseModel::FUN_00182fd4));
    list->FUN_002234b8(MtProperty(this, "mTransparency", &mTransparency));
    list->FUN_002234b8(MtProperty(this, "Debug", MtProperty::TYPE_GROUP, MtProperty::ATTR_GROUP | 4));
    list->FUN_002234b8(
        MtProperty(this, "mDebugFlags", MtProperty::TYPE_U32, &uBaseModel::FUN_006bc788, &uBaseModel::FUN_001830a4));
    list->FUN_002234b8(MtProperty(this, "Material", MtProperty::TYPE_GROUP, MtProperty::ATTR_GROUP | 4));
    list->FUN_002234b8(MtProperty(this, "mpMaterials", MtProperty::TYPE_CLASS_REF, &uBaseModel::FUN_00182e38,
                                  &uBaseModel::FUN_00182e4c, MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP,
                                  &uBaseModel::FUN_006bc798, &uBaseModel::FUN_00183d6c));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "Reset All Material", static_cast<MtProperty::Func>(&uBaseModel::FUN_00184180),
                                  MtProperty::ATTR_GROUP | MtProperty::ATTR_BUTTON));
}

s32 uBaseModel::FUN_00183ae0() {
    return mMaxLightNum;
}

void uBaseModel::FUN_00183d6c(u32 num) {
}

void uBaseModel::FUN_00183d70(s32 num) {
    mMaxLightNum = num;
}

void uBaseModel::FUN_00183d8c(s32 level) {
    mVFCullLevel = level;
}

void uBaseModel::FUN_00184104(u32 disp) {
    if (disp) {
        memset(unk108, 0xff, sizeof(unk108));
    } else {
        memset(unk108, 0, sizeof(unk108));
    }
}

void uBaseModel::FUN_00184144(s32 bias) {
    mPriorityBias = bias;
    if (mPriorityBias > 0x7fff0000) {
        mPriorityBias = 0x7fff0000;
        return;
    }
    mPriorityBias = bias > -0x7fff0000 ? bias : -0x7fff0000;
}

void uBaseModel::FUN_00184178(s32 distance) {
    mZPrepassDist = distance;
}

void uBaseModel::FUN_00184230(s32 quality) {
    mShaderQuality = quality;
}

void uBaseModel::vf20() {
    vf44();
    vf48();
}

void uBaseModel::vf28() {
}

const char* uBaseModel::getName() {
    if (mpModel == 0) {
        return cUnit::getName();
    }
    const char* path = mpModel->mPath;
    u32 i = 0;
    u32 pos = 0;
    for (; path[i]; i++) {
        if (path[i] == '\\') {
            pos = i + 1;
        }
    }
    return path + pos;
}
