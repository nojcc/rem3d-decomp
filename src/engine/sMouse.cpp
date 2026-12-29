#include "engine/sMouse.h"
#include "engine/MtPropertyList.h"
#include "engine/sMain.h"

#include <string.h>

void sMouse::vf10(MtPropertyList* list) {
    cSystem::vf10(list);
    list->FUN_002234b8(MtProperty(this, "Repeat", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mRepeatStartTime", &mRepeatStartTime, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "mRepeatTime", &mRepeatTime, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "mActive", &mActive, MtProperty::ATTR_GROUP));
}

// 0061c558. Six words differ: the registers of the held buttons' test, and the order of the two loads before the new
// time.
#ifdef NON_MATCHING
void sMouse::vf1C() {
    unk18[0].unk1C = unk18[0].unk18;
    unk18[0].unk18 = 0;
    unk18[0].unkC = 0;
    unk18[0].unk10 = 0;
    unk18[0].unk14 = 0;
    for (u32 i = 0; i < 1; i++) {
        Unk0061c69c& mouse = unk18[i];
        mouse.unk28 = mouse.unk18 ^ mouse.unk1C;
        mouse.unk20 = mouse.unk28 & mouse.unk18;
        mouse.unk24 = mouse.unk28 & mouse.unk1C;
        mouse.unk2C = 0;
        for (u32 j = 0; j < 8; j++) {
            if (!(mouse.unk18 & (1 << j))) {
                mouse.unk30[j] = 0;
            } else if (mouse.unk30[j] != 0) {
                u64 now = sMain::mpInstance->mTimer;
                if (now - mouse.unk30[j] >= mRepeatStartTime) {
                    mouse.unk30[j] = mRepeatTime + sMain::mpInstance->mTimer - mRepeatStartTime;
                    mouse.unk2C |= 1 << j;
                }
            } else {
                mouse.unk30[j] = sMain::mpInstance->mTimer;
                mouse.unk2C |= 1 << j;
            }
        }
    }
}
#endif

sMouse::sMouse() {
    mpInstance = this;
    unk88 = true;
    unk89 = false;
    mActive = true;
    memset(unk18, 0, sizeof(unk18));
    unk18[0].unk8 = true;
    mRepeatStartTime = 500;
    mRepeatTime = 100;
    unk94 = 2.0f;
}

sMouse::~sMouse() {
    mpInstance = 0;
}

MT_NEW_INSTANCE(sMouse)

sMouse::Unk0061c69c::Unk0061c69c() {
}
