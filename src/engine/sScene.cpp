#include "engine/MtColor.h"
#include "engine/MtPropertyList.h"
#include "engine/Unk0066de50.h"
#include "engine/cResource.h"
#include "engine/nDrawTexture.h"
#include "engine/rTexture.h"
#include "engine/sApp.h"
#include "engine/sLtShader.h"
#include "engine/sResource.h"
#include "engine/sScene.h"
#include "engine/uFilter.h"
#include "engine/uFog.h"
#include "engine/uGas.h"
#include "engine/uGrassWind.h"
#include "engine/uLight.h"
#include "engine/uShadow.h"

#include <stdlib.h>
#include <string.h>

// The choices of the texture detail and of the number of the mip levels a texture may lose.
const sApp::Choice sDetailItems[] = { { "HIGHEST", 0 }, { "HIGH", 1 },   { "MEDIUM", 2 },
                                      { "LOW", 3 },     { "LOWEST", 4 }, { 0, 0 } };
const sApp::Choice sMipLimitItems[] = { { "1", 0 },  { "2", 1 },  { "4", 2 },   { "8", 3 },   { "16", 4 },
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
    mpUnit = static_cast<cUnit**>(DTI.FUN_008048e0()->memAlloc(unitNum * sizeof(cUnit*), 16));
    mpNode = static_cast<Node*>(DTI.FUN_008048e0()->memAlloc(entityNum * sizeof(Node), 16));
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
        unk120[i] = DTI.FUN_008048e0()->memAlloc(0x30000, 16);
    }
    unk564 = 0;
    memset(unk118, 0, sizeof(unk118));
    FUN_0061f974();
    memset(unk568, 0, sizeof(unk568));
    unk568[0] = FUN_0061dc44(2, sLtShader::getInstance()->unk2C[9].unk0);
    unk568[3] = FUN_0061ce78(3, sLtShader::getInstance()->unk2C[9].unk0);
    sApp::mpInstance->FUN_00470b34(2, MtProperty(this, "TextureDetail", &mTextureDetail), sDetailItems, 0, 0, 1);
    sApp::mpInstance->FUN_00470b34(2, MtProperty(this, "TextureMipLimite", &mTextureMipLimit), sMipLimitItems, 0, 0, 1);
}
#endif

#ifdef NON_MATCHING
// The last table's code differs in two places: its two constants lie the other way round, and the
// original puts the index of the first step in the register of the count.
void sScene::FUN_0061f974() {
    memset(unk534, 0, sizeof(unk534));
    unk55C =
        static_cast<rTexture*>(sResource::getInstance()->vf30(rTexture::DTI, "system\\texture\\sysfont_BM_NOMIP", 1));
    unk560 =
        static_cast<rTexture*>(sResource::getInstance()->vf30(rTexture::DTI, "system\\texture\\DefaultCube_CM", 1));
    unk564 = static_cast<rTexture*>(
        sResource::getInstance()->vf30(rTexture::DTI, "system\\texture\\HbmIcon_GSM_HQ_NOMIP", 1));
    unk534[3] = unk55C ? unk55C->mpTexture : 0;
    if (unk534[3]) {
        unk534[3]->FUN_006023ec();
    }
    unk534[5] = unk560 ? unk560->mpTexture : 0;
    if (unk534[5]) {
        unk534[5]->FUN_006023ec();
    }
    unk118[0] = Unk008be748::getInstance()->FUN_005f8a6c(0, 1, 2048, 128);
    unk118[1] = Unk008be748::getInstance()->FUN_005f8a6c(1, 1, 2048, 128);
    u32 mode = 3; // Probably how the small textures can be locked.
    {
        nDraw::Texture* texture = new (16) nDraw::Texture(8, 8, 1, 1, 6, 0, 0, mode, 0, 0, 0);
        nDraw::Texture::Unk005ff2a8 map = texture->FUN_005ff2a8(0, 3, 0);
        u32* pixels = static_cast<u32*>(map.unk0);
        for (u32 i = 0; i < 16; i++) {
            pixels[i] = 0xffffffff;
        }
        texture->FUN_005ff620(0);
        unk534[0] = texture;
    }
    {
        nDraw::Texture* texture = new (16) nDraw::Texture(8, 8, 1, 1, 10, 0, 0, mode, 0, 0, 0);
        nDraw::Texture::Unk005ff2a8 map = texture->FUN_005ff2a8(0, 3, 0);
        u32* pixels = static_cast<u32*>(map.unk0);
        for (u32 i = 0; i < 32; i++) {
            pixels[i] = 0x80808080;
        }
        texture->FUN_005ff620(0);
        unk534[1] = texture;
    }
    {
        nDraw::Texture* texture = new (16) nDraw::Texture(8, 8, 1, 1, 6, 0, 0, mode, 0, 0, 0);
        nDraw::Texture::Unk005ff2a8 map = texture->FUN_005ff2a8(0, 3, 0);
        u32* pixels = static_cast<u32*>(map.unk0);
        memset(pixels, 0, 64);
        texture->FUN_005ff620(0);
        unk534[2] = texture;
    }
    // Which of a pixel's four neighbours it is in a block of two by two, probably for a dither.
    u8 pattern[8 * 8];
    for (u32 y = 0; y < 8; y++) {
        for (u32 x = 0; x < 8; x++) {
            u8 value = 0;
            if (x & ~y & 1) {
                value = 2;
            }
            if (y & ~x & 1) {
                value = 3;
            }
            if (x & y & 1) {
                value = 1;
            }
            pattern[y * 8 + x] = value;
        }
    }
    {
        nDraw::Texture* texture = new (16) nDraw::Texture(8, 8, 1, 1, 6, 0, 0, mode, 0, 0, 0);
        nDraw::Texture::Unk005ff2a8 map = texture->FUN_005ff2a8(0, 3, 0);
        u8* pixels = static_cast<u8*>(map.unk0);
        for (s32 i = 0; i < 64; i++) {
            s32 x = (i & 1) | ((static_cast<u32>(i) >> 1) & 2) | (i / 8 * 2 & 4);
            s32 y = ((static_cast<u32>(i) >> 1) & 1) | ((i / 8 & 1) << 1) | (i / 8 & 4);
            *pixels++ = pattern[(7 - y) * 8 + x] << 1;
        }
        texture->FUN_005ff620(0);
        unk534[8] = texture;
    }
    {
        nDraw::Texture* texture = new (16) nDraw::Texture(8, 8, 1, 1, 3, 0, 0, mode, 0, 0, 0);
        nDraw::Texture::Unk005ff2a8 map = texture->FUN_005ff2a8(0, 3, 0);
        u32* pixels = static_cast<u32*>(map.unk0);
        for (s32 i = 0; i < 64; i++) {
            s32 x = (i & 1) | ((static_cast<u32>(i) >> 1) & 2) | (i / 8 * 2 & 4);
            s32 y = ((static_cast<u32>(i) >> 1) & 1) | ((i / 8 & 1) << 1) | (i / 8 & 4);
            u32 value = pattern[(7 - y) * 8 + x];
            *pixels++ = value << 25 | value << 16 | value << 9 | 0xff;
        }
        texture->FUN_005ff620(0);
        unk534[9] = texture;
    }
    {
        Unk0066de50 random(12345);
        nDraw::Texture* texture = new (16) nDraw::Texture(32, 32, 1, 1, 6, 0, 0, mode, 0, 0, 0);
        nDraw::Texture::Unk005ff2a8 map = texture->FUN_005ff2a8(0, 3, 0);
        u32* pixels = static_cast<u32*>(map.unk0);
        for (u32 i = 0; i < 256; i++) {
            pixels[i] = MtColor(random.FUN_0066dd6c() >> 8, random.FUN_0066dd6c() >> 8, random.FUN_0066dd6c() >> 8,
                                random.FUN_0066dd6c() >> 8)
                            .rgba;
        }
        texture->FUN_005ff620(0);
        unk534[4] = texture;
    }
    // A table of the graphics hardware: a falling line, and the step to each next value.
    {
        f32 table[512];
        s16 num = 256;
        f32 step = 1.0f / 256.0f;
        f32 x = 0.0f;
        for (s32 i = 0; i <= num; i++) {
            table[i] = 1.0f - x;
            x += step;
        }
        for (s32 i = num - 1; i >= 0; i--) {
            table[num + i] = table[i + 1] - table[i];
        }
        unk534[6] = new (16) nDraw::Texture(512, 1, 1, 13, 0, 0, 1, 0, 0, table);
    }
}
#endif

sScene::~sScene() {
    vf18();
    DTI.FUN_008048e0()->memFree(mpUnit);
    DTI.FUN_008048e0()->memFree(mpNode);
    for (u32 i = 0; i < 1; i++) {
        DTI.FUN_008048e0()->memFree(unk120[i]);
    }
    releaseResource(unk564);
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
    releaseResource(unk55C);
    releaseResource(unk560);
    releaseResource(mpTestTexture);
    mpInstance = 0;
}

#ifdef NON_MATCHING
// 00620178. The original keeps the values in other registers and sets the result to 0 earlier; 21 words differ.
bool sScene::FUN_00620178(cDraw* view, u32 group) {
    u32 bit = 1 << view->mState.unkB4_1;
    const Range* range = &mRange[KIND_SHADOW];
    for (u32 i = 0; i < range->mNum; i++) {
        uShadow* shadow = static_cast<uShadow*>(mpUnit[range->mStart + i]);
        // cUnit::isDrawOn() written out: calling it gives other code here.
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
#endif

void sScene::FUN_00620258(u32 range) {
    if (range != 0xffffffff) {
        FUN_0064eee4();
        u32 mask = ((1 << (range >> 24)) - 1) << (range << 8 >> 20);
        u32 bits = mUseBit[range & 0xfff];
        mUseBit[range & 0xfff] = bits & ~mask;
        FUN_0064ef7c();
    }
}

#ifdef NON_MATCHING
// 00621020. The original keeps the number of units and the first one's place in each other's registers.
bool sScene::FUN_00621020(cDraw* view) {
    u32 bit = 1 << view->mState.unkB4_1;
    const Range* range = &mRange[KIND_FILTER];
    for (u32 i = 0; i < range->mNum; i++) {
        uFilter* filter = static_cast<uFilter*>(mpUnit[range->mStart + i]);
        if (filter->isDrawOn() && (bit & filter->mDrawView) && filter->unk30) {
            return true;
        }
    }
    return false;
}

// 006210b0. The original keeps the draw mode's mask and the number of units in other registers.
nDraw::RasterizerState* sScene::FUN_006210b0(cDraw* view, bool second) {
    u32 bit = 1 << view->mState.unkB4_1;
    const Range* range = &mRange[KIND_GAS];
    for (u32 i = 0; i < range->mNum; i++) {
        uGas* gas = static_cast<uGas*>(mpUnit[range->mStart + i]);
        // cUnit::isDrawOn() written out: calling it gives other code here.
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

void sScene::vf30() {
}

void sScene::FUN_006212e8(cUnit* unit) {
    if (unit) {
        FUN_0064eee4();
        if (mUnitNum >= mUnitMax >> 1) {
            FUN_0064ef7c();
            return;
        }
        mpUnit[mUnitNum++] = unit;
        FUN_0064ef7c();
    }
}

void sScene::FUN_0062133c(cUnit* unit) {
    FUN_0064eee4();
    for (u32 i = 0; i < mUnitNum; i++) {
        if (mpUnit[i] == unit) {
            --mUnitNum;
            mpUnit[i] = mpUnit[mUnitNum];
            // What FUN_0064ef7c does, in place.
            if (unk10 | DAT_008be744) {
                mCriticalSection.leave();
            }
            return;
        }
    }
    FUN_0064ef7c();
}

int sScene::FUN_00621404(const void* a, const void* b) {
    u32 first = FUN_0062143c(*static_cast<cUnit* const*>(a));
    u32 second = FUN_0062143c(*static_cast<cUnit* const*>(b));
    if (first == second) {
        return 0;
    }
    return first < second ? -1 : 1;
}

void sScene::vf1C() {
    memset(mpNode, 0, sizeof(Node));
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

#ifdef NON_MATCHING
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
            order = 0xff - (static_cast<uGrassWind*>(unit)->mPriority & 0xff);
        }
    }
    return kind << 28 | order << 20 | (reinterpret_cast<u32>(unit) >> 4 & 0xfffff);
}

#endif
