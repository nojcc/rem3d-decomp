#include "engine/MtPropertyList.h"
#include "engine/Unk008be7a0.h"
#include "engine/cResource.h"
#include "engine/nDrawTexture.h"
#include "engine/sLtShader.h"
#include "engine/sScene.h"
#include "engine/uFilter.h"
#include "engine/uFog.h"
#include "engine/uGas.h"
#include "engine/uGrassWind.h"
#include "engine/uLight.h"
#include "engine/uShadow.h"

#include <stdlib.h>
#include <string.h>

extern const MtVector4 DAT_008eda10;
// The choices of the texture detail and of the number of the mip levels a texture may lose.
const Unk008be7a0Item sDetailItems[] = { { "HIGHEST", 0 }, { "HIGH", 1 },   { "MEDIUM", 2 },
                                         { "LOW", 3 },     { "LOWEST", 4 }, { 0, 0 } };
const Unk008be7a0Item sMipLimitItems[] = { { "1", 0 },  { "2", 1 },  { "4", 2 },   { "8", 3 },   { "16", 4 },
                                           { "32", 5 }, { "64", 6 }, { "128", 7 }, { "256", 8 }, { 0, 0 } };

MT_NEW_INSTANCE_ARGS(sScene, (0x800, 0x800))

#ifdef NON_MATCHING
// 69 of 229 words differ: the null functions of the two calls at the end are copied with other instructions, the
// object they are called on is read later, and everything after that moves.
sScene::sScene(u32 unitNum, u32 entityNum) {
    mpInstance = this;
    mKdEntityPt = 0;
    mUnitNum = 0;
    mUnitMax = unitNum;
    mKdEntityMax = entityNum;
    mShowLightTree = false;
    mShowShadowTree = false;
    mShowWindTree = false;
    memset(mRange, 0, sizeof(mRange));
    mpUnit = static_cast<cUnit**>(DTI.getAllocator()->memAlloc(unitNum * sizeof(cUnit*), 16));
    mpNode = static_cast<Node*>(DTI.getAllocator()->memAlloc(entityNum * sizeof(Node), 16));
    memset(mUseBit, 0, sizeof(mUseBit));
    mDebugView = -1;
    unk528 = 0;
    unk52C = 0;
    unk530 = 0;
    mTestParam = DAT_008eda00;
    mTestType = 0.0f;
    mTestColor = DAT_008eda10;
    mTestPosition = DAT_008edab0;
    mTestDirection = DAT_008edaf0;
    mpTestTexture = 0;
    mTestFlag1 = false;
    mTestFlag2 = false;
    mTestFlag3 = false;
    mTestFlag4 = false;
    unk5C0 = 0;
    unk5C4 = 0;
    unk5C8 = 1;
    unk5D4 = false;
    unk5D0 = 0;
    mTextureMipLimit = 1;
    mTextureDetail = 0;
    for (u32 i = 0; i < 1; i++) {
        unk120[i] = DTI.getAllocator()->memAlloc(0x30000, 16);
    }
    unk564 = 0;
    memset(unk118, 0, sizeof(unk118));
    FUN_0061f974();
    memset(unk568, 0, sizeof(unk568));
    unk568[0] = FUN_0061dc44(2, sLtShader::getInstance()->unk2C[9].unk0);
    unk568[3] = FUN_0061ce78(3, sLtShader::getInstance()->unk2C[9].unk0);
    DAT_008be7a0->FUN_00470b34(2, MtProperty(this, "TextureDetail", &mTextureDetail), sDetailItems, 0, 0, 1);
    DAT_008be7a0->FUN_00470b34(2, MtProperty(this, "TextureMipLimite", &mTextureMipLimit), sMipLimitItems, 0, 0, 1);
}
#endif

sScene::~sScene() {
    vf18();
    DTI.getAllocator()->memFree(mpUnit);
    DTI.getAllocator()->memFree(mpNode);
    for (u32 i = 0; i < 1; i++) {
        DTI.getAllocator()->memFree(unk120[i]);
    }
    if (unk564) {
        static_cast<cResource*>(unk564)->FUN_00697960();
        unk564 = 0;
    }
    if (unk118[0]) {
        Unk008be748::getInstance()->FUN_005f8a54(0, 1, unk118[0]);
        unk118[0] = 0;
    }
    if (unk118[1]) {
        Unk008be748::getInstance()->FUN_005f8a54(1, 1, unk118[1]);
        unk118[1] = 0;
    }
    for (u32 i = 0; i < 4; i++) {
        if (unk568[i]) {
            unk568[i]->FUN_006024dc();
            unk568[i] = 0;
        }
    }
    for (u32 i = 0; i < 10; i++) {
        if (unk534[i]) {
            unk534[i]->FUN_006024dc();
            unk534[i] = 0;
        }
    }
    if (unk55C) {
        static_cast<cResource*>(unk55C)->FUN_00697960();
        unk55C = 0;
    }
    if (unk560) {
        static_cast<cResource*>(unk560)->FUN_00697960();
        unk560 = 0;
    }
    if (mpTestTexture) {
        static_cast<cResource*>(mpTestTexture)->FUN_00697960();
        mpTestTexture = 0;
    }
    mpInstance = 0;
}

#ifdef NON_MATCHING
// 00620178. The original keeps the values in other registers and sets the result to 0 earlier; 21 words differ.
bool sScene::FUN_00620178(cDraw* view, u32 group) {
    u32 bit = 1 << view->mState.unkB4_1;
    const Range* range = &mRange[KIND_SHADOW];
    for (u32 i = 0; i < range->mNum; i++) {
        uShadow* shadow = static_cast<uShadow*>(mpUnit[range->mStart + i]);
        if (shadow->mBeFlag == 2 && (shadow->unk04_10 & 0x12) == 0x12 && (bit & shadow->mDrawView) &&
            shadow->mShadowGroup == group) {
            shadow->vf40(view);
            return true;
        }
    }
    if (view->mState.unk108[cDraw::STATE_172]) {
        view->mState.unk108[cDraw::STATE_172] = 0;
        view->mState.mDirty |= 1;
    }
    if ((view->mState.unk108[cDraw::STATE_0FC] & ~0xf) != view->unk10[cDraw::STATE_0FC].unk0) {
        view->mState.unk108[cDraw::STATE_0FC] = view->unk10[cDraw::STATE_0FC].unk0;
        view->mState.mDirty |= 1;
    }
    return false;
}

// 00621020. The original keeps the number of units and the first one's place in each other's registers.
bool sScene::FUN_00621020(cDraw* view) {
    u32 bit = 1 << view->mState.unkB4_1;
    const Range* range = &mRange[KIND_FILTER];
    for (u32 i = 0; i < range->mNum; i++) {
        uFilter* filter = static_cast<uFilter*>(mpUnit[range->mStart + i]);
        if (filter->mBeFlag == 2 && (filter->unk04_10 & 0x12) == 0x12 && (bit & filter->mDrawView) && filter->unk30) {
            return true;
        }
    }
    return false;
}

// 006210b0. The original keeps the draw mode's mask and the number of units in other registers.
void* sScene::FUN_006210b0(cDraw* view, bool second) {
    u32 bit = 1 << view->mState.unkB4_1;
    const Range* range = &mRange[KIND_GAS];
    for (u32 i = 0; i < range->mNum; i++) {
        uGas* gas = static_cast<uGas*>(mpUnit[range->mStart + i]);
        if (gas->mBeFlag == 2 && (gas->unk04_10 & 0x12) == 0x12 && (gas->mDrawMode & view->mState.unkB4_16) &&
            (bit & gas->mDrawView)) {
            return second ? gas->unk1AC : gas->unk1B0;
        }
    }
    return 0;
}
#endif

void sScene::vf10(MtPropertyList* list) {
    cSystem::vf10(list);
    list->FUN_002234b8(MtProperty(this, "Objects", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mShowLightTree", &mShowLightTree));
    list->FUN_002234b8(MtProperty(this, "mShowShadowTree", &mShowShadowTree));
    list->FUN_002234b8(MtProperty(this, "mShowWindTree", &mShowWindTree));
    list->FUN_002234b8(MtProperty(this, "mUnitNum", &mUnitNum, MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(
        MtProperty(this, "mUnitPoolPt", &mUnitPoolPt, MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(
        MtProperty(this, "mKdEntityPt", &mKdEntityPt, MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(
        MtProperty(this, "mLightSearchNum", &mLightSearchNum, MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(
        MtProperty(this, "mLightSearchAvg", &mLightSearchAvg, MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "Test", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mDebugView", &mDebugView));
    list->FUN_002234b8(MtProperty(this, "mTestParam", &mTestParam));
    list->FUN_002234b8(MtProperty(this, "mTestPosition", &mTestPosition));
    list->FUN_002234b8(MtProperty(this, "mTestDirection", &mTestDirection));
    list->FUN_002234b8(MtProperty(this, "mTestColor", &mTestColor));
    list->FUN_002234b8(MtProperty(this, "mTestType", &mTestType));
    list->FUN_002234b8(MtProperty(this, "mTestFlag1", &mTestFlag1));
    list->FUN_002234b8(MtProperty(this, "mTestFlag2", &mTestFlag2));
    list->FUN_002234b8(MtProperty(this, "mTestFlag3", &mTestFlag3));
    list->FUN_002234b8(MtProperty(this, "mTestFlag4", &mTestFlag4));
    list->FUN_002234b8(MtProperty(this, "mpTestTexture", "resource", &mpTestTexture, 0, 0));
}

#ifdef NON_MATCHING
// 11 words against the original's 31: that also reads settings of the main and the graphics system and every word of
// the used bits and does nothing with what it reads; reads of that kind are dropped here.
void sScene::vf28() {
    if (unk528 == 0) {
        void* buffer = unk120[0];
        unk530 = 0x600;
        unk528 = reinterpret_cast<u32>(buffer);
        memset(unk124, 0, sizeof(unk124));
    }
}
#endif

void sScene::vf2C() {
    if (unk528) {
        unk52C = unk528;
        unk528 = 0;
        unk530 = 0;
    }
}

void sScene::vf18() {
    memset(mUseBit, 0, sizeof(mUseBit));
    memset(unk124, 0, sizeof(unk124));
    mUnitNum = 0;
    mKdEntityPt = 0;
}

int sScene::FUN_00621404(const void* a, const void* b) {
    u32 first = FUN_0062143c(*static_cast<cUnit* const*>(a));
    u32 second = FUN_0062143c(*static_cast<cUnit* const*>(b));
    if (first == second) {
        return 0;
    }
    return first < second ? -1 : 1;
}

#ifdef NON_MATCHING
// 0062116c. The original stores the first node's two words at once: 3 words differ.
void sScene::vf1C() {
    Node first;
    first.unk0 = 0;
    first.unk4 = 0;
    mpNode[0] = first;
    mpNode[0].unk0 |= 1;
    mKdEntityPt = 1;
    mUnitPoolPt = mUnitMax - 1;
    u32 num = mUnitNum;
    qsort(mpUnit, num, sizeof(cUnit*), FUN_00621404);
    memset(mRange, 0, sizeof(mRange));
    u32 kind = 0;
    u32 start = 0;
    for (u32 i = 0; i < num; i++) {
        u32 next = FUN_0062143c(mpUnit[i]) >> 28;
        if (kind != next) {
            start += mRange[kind].mNum;
            kind = next;
            mRange[next].mStart = start;
        }
        mRange[next].mNum++;
    }
}

// 0062143c. The original reads a grass wind's order after it has chosen the kind, through a copy of the pointer:
// one instruction more.
u32 sScene::FUN_0062143c(cUnit* unit) {
    u32 kind = KIND_OTHER;
    u32 order = 0;
    if (unit->mBeFlag == 2 || unit->mBeFlag == 1) {
        if (unit->FUN_0071b9a0(uLight::DTI)) {
            uLight* light = static_cast<uLight*>(unit);
            if (unit->FUN_0071b9a0(uAmbientLight::DTI)) {
                kind = KIND_AMBIENT_LIGHT;
            } else if (light->unk30_14) {
                kind = KIND_LIGHT_FLAGGED;
            } else {
                kind = KIND_LIGHT;
            }
            order = 0xff - light->unk30_16;
        } else if (unit->FUN_0071b9a0(uShadow::DTI)) {
            kind = KIND_SHADOW;
        } else if (unit->FUN_0071b9a0(uFilter::DTI)) {
            kind = KIND_FILTER;
        } else if (unit->FUN_0071b9a0(uFog::DTI)) {
            kind = KIND_FOG;
        } else if (unit->FUN_0071b9a0(uGas::DTI)) {
            kind = KIND_GAS;
        } else if (unit->FUN_0071b9a0(uGrassWind::DTI)) {
            kind = unit->FUN_0071b9a0(uGrassWindDirection::DTI) ? KIND_GRASS_WIND_DIRECTION : KIND_GRASS_WIND;
            order = 0xff - static_cast<uGrassWind*>(unit)->unk30_0;
        }
    }
    return kind << 28 | order << 20 | (reinterpret_cast<u32>(unit) >> 4 & 0xfffff);
}

// 00620258. The original calls the unlock and returns; here it is a tail call.
void sScene::vf30() {
}

void sScene::FUN_00620258(u32 range) {
    if (range != 0xffffffff) {
        FUN_0064eee4();
        mUseBit[range & 0xfff] &= ~(((1 << (range >> 24)) - 1) << (range << 8 >> 20));
        FUN_0064ef7c();
    }
}

// 006212e8. The original calls the unlock and returns; here it is a tail call.
void sScene::FUN_006212e8(cUnit* unit) {
    if (unit) {
        FUN_0064eee4();
        if (mUnitNum < mUnitMax >> 1) {
            mpUnit[mUnitNum++] = unit;
        }
        FUN_0064ef7c();
    }
}
#endif
