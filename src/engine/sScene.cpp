#include "engine/cResource.h"
#include "engine/nDrawTexture.h"
#include "engine/sScene.h"
#include "engine/uFilter.h"
#include "engine/uFog.h"
#include "engine/uGas.h"
#include "engine/uGrassWind.h"
#include "engine/uLight.h"
#include "engine/uShadow.h"

#include <stdlib.h>
#include <string.h>

MT_NEW_INSTANCE_ARGS(sScene, (0x800, 0x800))

sScene::~sScene() {
    vf18();
    DTI.getAllocator()->free(mpUnit);
    DTI.getAllocator()->free(mpNode);
    for (u32 i = 0; i < 1; i++) {
        DTI.getAllocator()->free(unk120[i]);
    }
    if (unk564) {
        static_cast<cResource*>(unk564)->FUN_00697960();
        unk564 = 0;
    }
    if (unk118) {
        Unk008be748::getInstance()->FUN_005f8a54(0, 1, unk118);
        unk118 = 0;
    }
    if (unk11C) {
        Unk008be748::getInstance()->FUN_005f8a54(1, 1, unk11C);
        unk11C = 0;
    }
    for (u32 i = 0; i < 4; i++) {
        if (unk568[i]) {
            static_cast<nDraw::Texture*>(unk568[i])->FUN_006024dc();
            unk568[i] = 0;
        }
    }
    for (u32 i = 0; i < 10; i++) {
        if (unk534[i]) {
            static_cast<nDraw::Texture*>(unk534[i])->FUN_006024dc();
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
bool sScene::FUN_00620178(Unk00620178* view, void* target) {
    u32 bit = 1 << view->unk1D4_1;
    const Range* range = &mRange[KIND_SHADOW];
    for (u32 i = 0; i < range->mNum; i++) {
        uShadow* shadow = static_cast<uShadow*>(mpUnit[range->mStart + i]);
        if (shadow->mBeFlag == 2 && (shadow->unk04_10 & 0x12) == 0x12 && (bit & shadow->mDrawView) &&
            shadow->unk34 == target) {
            shadow->vf40(view);
            return true;
        }
    }
    if (view->unk7F0) {
        view->unk7F0 = 0;
        view->unk1A0 |= 1;
    }
    if ((view->unk618 & ~0xf) != view->unk10->unk7E0) {
        view->unk618 = view->unk10->unk7E0;
        view->unk1A0 |= 1;
    }
    return false;
}

// 00621020. The original keeps the number of units and the first one's place in each other's registers.
bool sScene::FUN_00621020(Unk00620178* view) {
    u32 bit = 1 << view->unk1D4_1;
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
void* sScene::FUN_006210b0(Unk00620178* view, bool second) {
    u32 bit = 1 << view->unk1D4_1;
    const Range* range = &mRange[KIND_GAS];
    for (u32 i = 0; i < range->mNum; i++) {
        uGas* gas = static_cast<uGas*>(mpUnit[range->mStart + i]);
        if (gas->mBeFlag == 2 && (gas->unk04_10 & 0x12) == 0x12 && (gas->mDrawMode & view->unk1D4_16) &&
            (bit & gas->mDrawView)) {
            return second ? gas->unk1AC : gas->unk1B0;
        }
    }
    return 0;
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
