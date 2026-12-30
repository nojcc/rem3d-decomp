#include "game/aStageBase.h"

#include "engine/MtColor.h"
#include "engine/sArea.h"
#include "engine/sNetwork.h"
#include "engine/sResource.h"
#include "engine/sUnit.h"
#include "game/Unk004b3048.h"
#include "game/aGame.h"
#include "game/sGameArea.h"
#include "game/sGameCamera.h"
#include "game/sIDCockpit.h"
#include "game/sMission.h"
#include "game/sNetworkManage.h"
#include "sdk/FUN_00100e7c.h"

#include <string.h>

extern template class MtSingleton<mercs::Unk004b3048>;
extern template class MtSingleton<mercs::sIDCockpit>;
extern template class MtSingleton<mercs::sMission>;

namespace mercs {

#ifdef NON_MATCHING
// 14 words off: the compiler unrolls the loop over unk64 and unk84 by two, and the original stores one of each
// a round.
aStageBase::aStageBase() : unk4C(0), unkA8(0), unkAC(0), unkB2(false), unkB4(0.0f), unkC4(0), unkC8(1), unkC9(1) {
    for (u32 i = 0; i < 2; i++) {
        unk50[i] = 0;
        unk58[i] = 0;
    }
    unk60 = 0;
    for (u32 i = 0; i < 8; i++) {
        unk64[i] = 0;
        unk84[i] = 0;
    }
    unkA4 = 0;
    mStateManager.FUN_004e43fc(DAT_008ab5a0, 4);
    unkB0 = false;
    unkB1 = false;
    unkB8.reset();
}
#endif

aStageBase::~aStageBase() {
}

aStageBase::cNetSyncData::~cNetSyncData() {
}

const MtDTI* aStageBase::vf28() {
    return dtiOf<aGame>();
}

bool aStageBase::vf30() {
    return true;
}

void aStageBase::vf34() {
}

void aStageBase::vf38() {
}

void aStageBase::vf3C() {
}

const char* aStageBase::vf40() const {
    return 0;
}

void aStageBase::vf1C() {
    cFlowManageArea::vf1C();
    FUN_004d8564();
    vf34();
}

void aStageBase::vf20() {
    cFlowManageArea::vf20();
    if (unkC9 != unkC8) {
        if (unkC4) {
            if (unkC8) {
                unkC4->unk04_10 |= 1;
                unkC4->unk04_10 |= 2;
            } else {
                unkC4->unk04_10 &= ~1;
                unkC4->unk04_10 &= ~2;
            }
        }
        unkC9 = unkC8;
    }
    vf38();
    if (unkBC.get()) {
        unkBC.get()->vf1C();
    }
    if (unkC0.get()) {
        unkC0.get()->vf1C();
    }
}

// Ends a scheduler, if there is one, and clears the pointer to it. The name is ours.
static inline void unkEnd(uScheduler*& unit) {
    if (unit) {
        unit->unk04_10 &= ~8;
        unit->vf3C();
        unit = 0;
    }
}

#ifdef NON_MATCHING
// Two words differ, at +0x90 and +0x94: the original loads sUnit's pointer and then unk84[i] for the call of
// FUN_0060abd4; here the argument is loaded first, the same two instructions in the other order.
void aStageBase::FUN_004d7f4c() {
    for (u32 i = 0; i < 8; i++) {
        if (unk64[i]) {
            unkEnd(unk84[i]);
            unk84[i] = new (16) uScheduler;
            if (unk84[i]) {
                unk84[i]->unk04_10 |= 8;
                unk84[i]->FUN_0018b2bc(unk64[i]);
                sUnit::mpInstance->FUN_0060abd4(2, unk84[i], 0);
                unk84[i]->vf20();
                unk84[i]->unk04_10 &= ~1;
            }
        }
    }
}
#endif

#ifdef NON_MATCHING
// The original loads and clears each pointer at its offset from the entry's address; here each pointer's own address is
// put in a register and cleared through it, which makes the function 136 bytes instead of 128.
void aStageBase::FUN_004d7490() {
    for (u32 i = 0; i < 2; i++) {
        for (u32 j = 0; j < 9; j++) {
            Resources& entry = mResources[i][j];
            releaseResource(entry.unk0);
            releaseResource(entry.unk4);
            releaseResource(entry.unk8);
        }
    }
}
#endif

#ifdef NON_MATCHING
// 44 words off (87 words for 90): the original puts the result of each of the two tests of the archives into a
// register and then tests that, where the compiler here branches straight on them; registers differ around it.
bool aStageBase::FUN_004d8b70() {
    bool failed = false;
    if (!unk4C) {
        const char* path = vf40();
        if (!path || !(unk4C = static_cast<rArchive*>(sResource::mpInstance->vf30(rArchive::DTI, path, 2)))) {
            failed = true;
        }
        sIDCockpit::getInstance()->vf28();
    }
    if (!(((unk4C && unk4C->isLoaded()) || failed) && sIDCockpit::getInstance()->vf28())) {
        return false;
    }
    if (!FUN_004d6b40() || !FUN_004d7334()) {
        return false;
    }
    if (!unk60) {
        unk60 = static_cast<rArchive*>(sResource::mpInstance->vf30(rArchive::DTI, "archive\\sound\\em_mrc", 2));
    }
    return !unk60 || unk60->isLoaded();
}
#endif

#ifdef NON_MATCHING
// Copies a class's name with round brackets for its angle ones, which a file's name cannot have.
static inline void toFileName(char* buffer, const char* name) {
    u32 length = strlen(name);
    for (u32 i = 0; i < length; i++) {
        if (name[i] == '>') {
            buffer[i] = ')';
        } else if (name[i] == '<') {
            buffer[i] = '(';
        } else {
            buffer[i] = name[i];
        }
    }
    buffer[length] = '\0';
}
#endif

#ifdef NON_MATCHING
// 81 words off (148 words for 155): the original reads each character of the second name again after the
// comparisons and keeps the brackets and the zero in other registers, and the two return paths are laid out
// differently. failed is in the original: a word of the stack set to zero at the start and tested at the end.
bool aStageBase::FUN_004d6b40() {
    bool failed = false;
    if (sNetworkManage::getInstance()->FUN_005e37fc()) {
        u32 count = 0;
        if (!sNetwork::getInstance()->FUN_0071d9a0()) {
            return false;
        }
        u32 mode = sNetworkManage::getInstance()->FUN_005e2e24();
        for (u32 i = 0; i < 2; i++) {
            if (!unk50[i]) {
                const char* name = FUN_00478c4c(sMission::getInstance()->mCharaID[mode != i])->getName();
                char fileName[32];
                toFileName(fileName, name);
                char path[128];
                FUN_00100e7c(path, sizeof(path), "archive\\%s", fileName);
                unk50[i] = static_cast<rArchive*>(sResource::mpInstance->vf30(rArchive::DTI, path, 2));
            }
            if (!unk50[i] || unk50[i]->isLoaded()) {
                count++;
            }
        }
        return count == 2 || failed;
    }
    if (!unk50[0]) {
        const char* name = FUN_00478c4c(sMission::getInstance()->mCharaID[0])->getName();
        char fileName[32];
        toFileName(fileName, name);
        char path[128];
        FUN_00100e7c(path, sizeof(path), "archive\\%s", fileName);
        unk50[0] = static_cast<rArchive*>(sResource::mpInstance->vf30(rArchive::DTI, path, 2));
    }
    return !unk50[0] || unk50[0]->isLoaded() || failed;
}
#endif

#ifdef NON_MATCHING
// 43 words off (92 words for 87): the original keeps failed, zero in a register from the start and tested at
// the end, where the compiler here drops it; it loads the two format strings' addresses from the constant table,
// so they are kept apart from the code, where the compiler here puts them next to it.
bool aStageBase::FUN_004d7334() {
    bool failed = false;
    if (sNetworkManage::getInstance()->FUN_005e37fc()) {
        u32 count = 0;
        if (!sNetwork::getInstance()->FUN_0071d9a0()) {
            return false;
        }
        sNetworkManage::getInstance()->FUN_005e2e24();
        for (u32 i = 0; i < 2; i++) {
            if (!unk58[i]) {
                char path[128];
                FUN_00100e7c(path, sizeof(path), "archive\\weaponset\\weaponset%02x",
                             sMission::getInstance()->mWeaponSetNo[i]);
                unk58[i] = static_cast<rArchive*>(sResource::mpInstance->vf30(rArchive::DTI, path, 2));
            }
            if (unk58[i] && unk58[i]->isLoaded()) {
                count++;
            }
        }
        if (count != 2 && !failed) {
            return false;
        }
        return true;
    }
    if (!unk58[0]) {
        char path[128];
        FUN_00100e7c(path, sizeof(path), "archive\\weaponset\\weaponset%02x", sMission::getInstance()->mWeaponSetNo[0]);
        unk58[0] = static_cast<rArchive*>(sResource::mpInstance->vf30(rArchive::DTI, path, 2));
    }
    if (unk58[0] && !unk58[0]->isLoaded()) {
        return false;
    }
    return true;
}
#endif

#ifdef NON_MATCHING
// 28 words off (54 words for 58): the original puts the result of isKindOf into a register, makes stage from
// it and tests the area's flag and stage in turn; the compiler here ors the two and saves two registers fewer.
// Whether a class is asked for and is a stage's.
static inline bool isStageClass(const MtDTI* dti) {
    return dti && dti->isKindOf(aStageBase::DTI);
}

void aStageBase::vf24() {
    vf3C();
    FUN_004d8750();
    cFlowManageArea::vf24();
    sArea* area = sArea::mpInstance;
    bool stage = isStageClass(area->mpRequest);
    if ((static_cast<sGameArea*>(area)->unk3840 & 1) || stage) {
        unkBC.release();
    }
}
#endif

#ifdef NON_MATCHING
// 9 words off: the archive's place and the new object's string trade r5 and r6, and the original loads the
// address of the empty string from the constant table, where the compiler here computes it from pc.
bool aStageBase::FUN_004d8a38() {
    unkB0 = false;
    unkB1 = false;
    unkB8.reset(new (16) cNetSyncData(this));
    static_cast<sGameCamera*>(DAT_008be7a8)->FUN_005b9a1c();
    static_cast<sGameCamera*>(DAT_008be7a8)->unkD0C = DAT_008b6494;
    Unk004b3048::getInstance()->FUN_004b3048();
    return true;
}
#endif

} // namespace mercs
