#include "game/cKillCount.h"
#include "game/sAchievement.h"
#include "nex/Unk0039b810.h"

namespace mercs {

cKillCount::MyDTI cKillCount::DTI("cKillCount", dtiOf<MtObject>(), sizeof(cKillCount), 0, 0, 0, 1);
cKillCount::cCount::MyDTI cKillCount::cCount::DTI("cKillCount::cCount", dtiOf<MtObject>(), sizeof(cCount), 0, 0, 0, 1);
cKillCount::cDeath::MyDTI cKillCount::cDeath::DTI("cKillCount::cDeath", dtiOf<cCount>(), sizeof(cDeath), 0, 0, 0, 1);
cKillCount::cKill::MyDTI cKillCount::cKill::DTI("cKillCount::cKill", dtiOf<cCount>(), sizeof(cKill), 0, 0, 0, 1);

MT_NEW_INSTANCE(cKillCount::cKill)
MT_NEW_INSTANCE(cKillCount::cCount)
MT_NEW_INSTANCE(cKillCount::cDeath)

// Counts the entry and reports achievement no. The name is ours.
inline void countUp(cKillCount::cCount* count, u32 no) {
    count->mCount++;
    sAchievement::getInstance()->FUN_004975e0(no);
}

cKillCount::~cKillCount() {
    mDeath.deleteAll();
    mKill.deleteAll();
}

void cKillCount::FUN_005c8b14(const MtDTI& dead, const MtDTI& killer) {
    for (u32 i = 0; i < mDeath.mLength; i++) {
        cDeath* count = static_cast<cDeath*>(mDeath.mpArray[i]);
        if (count->FUN_005c8ef8(dead, 0)) {
            count->mCount++;
        }
    }
    for (u32 i = 0; i < mKill.mLength; i++) {
        cKill* count = static_cast<cKill*>(mKill.mpArray[i]);
        if (count->FUN_005c8ef8(dead, 0) && count->FUN_005c8c68(killer, 0)) {
            countUp(count, 0);
        }
    }
}

void cKillCount::FUN_005c8bf8() {
    for (u32 i = 0; i < mDeath.mLength;) {
        static_cast<cDeath*>(mDeath.mpArray[i++])->clear();
    }
    for (u32 i = 0; i < mKill.mLength;) {
        static_cast<cKill*>(mKill.mpArray[i++])->clear();
    }
}

u32 cKillCount::FUN_00712f0c(const MtDTI& dead, const MtDTI& killer, u32 flags) const {
    if ((dead.mID & 0xf0000000) == 0x80000000 && (killer.mID & 0xf0000000) == 0x80000000) {
        for (u32 i = 0; i < mKill.mLength; i++) {
            MtObject* obj = mKill.mpArray[i];
            cKill* count = static_cast<cKill*>(obj);
            if (count->FUN_005c8ef8(dead, flags) && count->FUN_005c8c68(killer, flags)) {
                return count->mCount;
            }
        }
    }
    return 0;
}

u32 cKillCount::FUN_00712fac(const MtDTI& dead, u32 flags) const {
    if ((dead.mID & 0xf0000000) != 0x80000000) {
        for (u32 i = 0; i < mDeath.mLength; i++) {
            MtObject* obj = mDeath.mpArray[i];
            cDeath* count = static_cast<cDeath*>(obj);
            if (count->FUN_005c8ef8(dead, flags)) {
                return count->mCount;
            }
        }
    }
    return 0;
}

#ifdef NON_MATCHING
void cKillCount::cKill::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mDead", MtProperty::TYPE_STRING, &cKill::FUN_00712e10, &cKill::FUN_005c8d9c,
                                  MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mKiller", MtProperty::TYPE_STRING, &cKill::FUN_00712e1c, &cKill::FUN_005c8da8,
                                  MtProperty::ATTR_READ_ONLY));
    cCount::vf10(list);
}
#endif

cKillCount::cKill::~cKill() {
}

#ifdef NON_MATCHING
void cKillCount::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mDeath", mDeath));
    list->FUN_002234b8(MtProperty(this, "mKill", mKill));
}
#endif

const MtDTI* cKillCount::cCount::vf18() {
    return mDead;
}

bool cKillCount::cCount::FUN_005c8c68(const MtDTI& type, u32 flags) {
    if (flags & 2) {
        const MtDTI& dti = *vf1C();
        return dti.isKindOf(type);
    }
    if (mFlag & 2) {
        const MtDTI& dti = *vf1C();
        return type.isKindOf(dti);
    }
    return vf1C()->mID == type.mID;
}

const char* cKillCount::cCount::FUN_00712e10() const {
    return mDead->getName();
}

void cKillCount::cCount::FUN_005c8d9c(const char* name) {
}

const MtDTI* cKillCount::cCount::vf1C() {
    return mKiller;
}

const char* cKillCount::cCount::FUN_00712e1c() const {
    return mKiller->getName();
}

void cKillCount::cCount::FUN_005c8da8(const char* name) {
}

#ifdef NON_MATCHING
void cKillCount::cCount::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mCount", &mCount));
    list->FUN_002234b8(MtProperty(this, "mFlag", &mFlag, MtProperty::ATTR_READ_ONLY));
}
#endif

bool cKillCount::cCount::FUN_005c8ef8(const MtDTI& type, u32 flags) {
    if (flags & 1) {
        const MtDTI& dti = *vf18();
        return dti.isKindOf(type);
    }
    if (mFlag & 1) {
        const MtDTI& dti = *vf18();
        return type.isKindOf(dti);
    }
    return vf18()->mID == type.mID;
}

cKillCount::cCount::~cCount() {
}

#ifdef NON_MATCHING
void cKillCount::cDeath::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mDead", MtProperty::TYPE_STRING, &cDeath::FUN_00712e10, &cDeath::FUN_005c8d9c,
                                  MtProperty::ATTR_READ_ONLY));
    cCount::vf10(list);
}
#endif

cKillCount::cDeath::~cDeath() {
}

} // namespace mercs
