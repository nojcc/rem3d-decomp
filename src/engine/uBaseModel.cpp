#include "engine/uBaseModel.h"
#include <string.h>

// The class's registration is not defined here yet. The original's initialiser for this file (0x7494ac) also fills
// two vectors that follow the DTI object in memory, and defining them here places them ahead of it.
MT_NEW_INSTANCE(uBaseModel)

// NON_MATCHING: the statements are all here, and the stores and the zero registers are scheduled differently.
#ifdef NON_MATCHING
uBaseModel::uBaseModel() {
    mDrawMode = 7;
    mPos = DAT_008edab0;
    mQuat = DAT_008edca0;
    mScale = MtVector3(1.0f, 1.0f, 1.0f);
    unk70 = DAT_008edb80;
    unkB0 = DAT_008edb80;
    mDebugFlags = 0;
    mShaderQuality = -1;
    mpMaterials = 0;
    unkF8 = 0;
    mpModel = 0;
    mTransparency = 1.0f;
    unk1C8 = -1;
    memset(unk1DC, 0, sizeof(unk1DC));
    memset(unk1D0, 0, sizeof(unk1D0));
    memset(unk1EC, 0, sizeof(unk1EC));
    unk22C = 0;
    unk1CC = -1;
    mVFCullLevel = 3;
    mLODType = -1;
    mMaxLightNum = 8;
    mLightGroup = 1;
    mCacheMode = 0;
    mLightAttr = 0;
    mZPrepassDist = 2000;
    mPriorityBias = 0;
    MtSphere sphere;
    sphere.set(DAT_008edab0, 100.0f);
    unk1B8 = sphere;
    unk1E8 = 0;
    FUN_00184104(1);
    mpModel = 0;
}
#endif

uBaseModel::~uBaseModel() {
    for (u32 i = 0; i < unkF8; i++) {
        if (mpMaterials[i]) {
            mpMaterials[i]->FUN_006024dc();
            mpMaterials[i] = 0;
        }
    }
    DTI.getAllocator()->memFree(mpMaterials);
    if (mpModel) {
        mpModel->FUN_00697960();
        mpModel = 0;
    }
    releaseUnk1D0();
}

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
        if (mpMaterials[no]) {
            mpMaterials[no]->FUN_006024dc();
            mpMaterials[no] = 0;
        }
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
    list->FUN_002234b8(MtProperty(this, "ModelData", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mpModel", "resource",
                                  reinterpret_cast<MtProperty::GetResource>(&uBaseModel::FUN_006bc81c),
                                  reinterpret_cast<MtProperty::SetResource>(&uBaseModel::vf50)));
    list->FUN_002234b8(MtProperty(this, "Parts", MtProperty::TYPE_GROUP, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "AllOn", static_cast<MtProperty::Event32>(&uBaseModel::FUN_00184104), 0, 1));
    list->FUN_002234b8(MtProperty(this, "AllOff", static_cast<MtProperty::Event32>(&uBaseModel::FUN_00184104), 0, 0));
    list->FUN_002234b8(MtProperty(this, "PartsDisp", MtProperty::TYPE_BOOL, &uBaseModel::FUN_006bc768,
                                  &uBaseModel::FUN_00183024, 0, &uBaseModel::FUN_00182e44, &uBaseModel::FUN_00182ecc));
    list->FUN_002234b8(
        MtProperty(this, "Lighting", MtProperty::TYPE_GROUP, MtProperty::ATTR_GROUP | MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mLightGroup", &mLightGroup, MtProperty::ATTR_800));
    list->FUN_002234b8(MtProperty(this, "mLightAttr", &mLightAttr));
    list->FUN_002234b8(
        MtProperty(this, "mMaxLightNum", MtProperty::TYPE_U32, &uBaseModel::FUN_00183ae0, &uBaseModel::FUN_00183d70));
    list->FUN_002234b8(MtProperty(this, "LightReciver", &unk1B8.r));
    list->FUN_002234b8(MtProperty(this, "Render", MtProperty::TYPE_GROUP, MtProperty::ATTR_GROUP | MtProperty::ATTR_4));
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
    list->FUN_002234b8(MtProperty(this, "Debug", MtProperty::TYPE_GROUP, MtProperty::ATTR_GROUP | MtProperty::ATTR_4));
    list->FUN_002234b8(
        MtProperty(this, "mDebugFlags", MtProperty::TYPE_U32, &uBaseModel::FUN_006bc788, &uBaseModel::FUN_001830a4));
    list->FUN_002234b8(
        MtProperty(this, "Material", MtProperty::TYPE_GROUP, MtProperty::ATTR_GROUP | MtProperty::ATTR_4));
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

// NON_MATCHING: the loop over the records keeps the pointer and the value in each other's register (4 words).
#ifdef NON_MATCHING
void uBaseModel::vf50(rModel* model) {
    if (mpModel == model) {
        return;
    }
    if (mpModel) {
        mpModel->FUN_00697960();
        mpModel = 0;
    }
    releaseUnk1D0();
    if (model) {
        model->FUN_00697924();
    }
    for (u32 i = 0; i < unkF8; i++) {
        if (mpMaterials[i]) {
            mpMaterials[i]->FUN_006024dc();
            mpMaterials[i] = 0;
        }
    }
    unk1CC = -1;
    nDraw::Resource** materials = 0;
    u32 num = 0;
    unkF8 = 0;
    if (model) {
        num = model->unk84;
        if (num) {
            materials = static_cast<nDraw::Resource**>(DTI.getAllocator()->memAlloc(num * sizeof(*materials), 16));
            for (u32 i = 0; i < num; i++) {
                materials[i] = model->vf40(i)->vf18();
            }
        }
        u32 max = 0;
        for (u32 i = 0; i < model->unk94; i++) {
            u32 v = model->unk98[i].unk0;
            max = v >= max ? v : max;
        }
        unk22C = (max + 31) / 32 * sizeof(u32);
        if (unk22C == 0) {
            unk22C = 4;
        }
        unk22C = unk22C > 64 ? 64 : unk22C;
    } else {
        unk22C = 0;
    }
    DTI.getAllocator()->memFree(mpMaterials);
    mpModel = model;
    mpMaterials = materials;
    unkF8 = num;
}
#endif

void uBaseModel::FUN_00184180() {
    for (u32 i = 0; i < unkF8; i++) {
        if (mpModel) {
            if (mpMaterials[i]) {
                mpMaterials[i]->FUN_006024dc();
                mpMaterials[i] = 0;
            }
            mpMaterials[i] = mpModel->vf40(i)->vf18();
            unk1CC = -1;
            releaseUnk1D0();
        }
    }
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

bool uBaseModel::vf30(MtSphere* sphere) {
    if (mpModel) {
        *sphere = unk158;
        return true;
    }
    return false;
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
