#include "demo/cKillCount.h"
#include "nex/Unk0039b810.h"

namespace app {

cKillCount::MyDTI cKillCount::DTI("cKillCount", dtiOf<MtObject>(), sizeof(cKillCount), 0, 0, 0, 2);
cKillCount::cCount::MyDTI cKillCount::cCount::DTI("cKillCount::cCount", dtiOf<MtObject>(), sizeof(cCount), 0, 0, 0, 2);
cKillCount::cDeath::MyDTI cKillCount::cDeath::DTI("cKillCount::cDeath", dtiOf<cCount>(), sizeof(cDeath), 0, 0, 0, 2);
cKillCount::cKill::MyDTI cKillCount::cKill::DTI("cKillCount::cKill", dtiOf<cCount>(), sizeof(cKill), 0, 0, 0, 2);

MT_NEW_INSTANCE(cKillCount)
MT_NEW_INSTANCE(cKillCount::cKill)
MT_NEW_INSTANCE(cKillCount::cCount)
MT_NEW_INSTANCE(cKillCount::cDeath)

cKillCount::cKillCount() : mDeath(false), mKill(false) {
}

cKillCount::~cKillCount() {
    mDeath.deleteAll();
    mKill.deleteAll();
}

void cKillCount::FUN_0044777c(const MtDTI& dead, const MtDTI& killer) {
    for (u32 i = 0; i < mDeath.mLength; i++) {
        cDeath* count = static_cast<cDeath*>(mDeath.mpArray[i]);
        if (count->FUN_00447b44(dead, 0)) {
            count->mCount++;
        }
    }
    for (u32 i = 0; i < mKill.mLength; i++) {
        cKill* count = static_cast<cKill*>(mKill.mpArray[i]);
        if (count->FUN_00447b44(dead, 0) && count->FUN_004478b4(killer, 0)) {
            count->mCount++;
        }
    }
}

void cKillCount::FUN_00447844() {
    for (u32 i = 0; i < mDeath.mLength;) {
        static_cast<cDeath*>(mDeath.mpArray[i++])->clear();
    }
    for (u32 i = 0; i < mKill.mLength;) {
        static_cast<cKill*>(mKill.mpArray[i++])->clear();
    }
}

u32 cKillCount::FUN_006ed080(const MtDTI& dead, const MtDTI& killer, u32 flags) const {
    if ((dead.mID & 0xf0000000) == 0x80000000 && (killer.mID & 0xf0000000) == 0x80000000) {
        for (u32 i = 0; i < mKill.mLength; i++) {
            MtObject* obj = mKill.mpArray[i];
            cKill* count = static_cast<cKill*>(obj);
            if (count->FUN_00447b44(dead, flags) && count->FUN_004478b4(killer, flags)) {
                return count->mCount;
            }
        }
    }
    return 0;
}

u32 cKillCount::FUN_006ed120(const MtDTI& dead, u32 flags) const {
    if ((dead.mID & 0xf0000000) != 0x80000000) {
        for (u32 i = 0; i < mDeath.mLength; i++) {
            MtObject* obj = mDeath.mpArray[i];
            cDeath* count = static_cast<cDeath*>(obj);
            if (count->FUN_00447b44(dead, flags)) {
                return count->mCount;
            }
        }
    }
    return 0;
}

void cKillCount::cKill::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mDead", MtProperty::TYPE_STRING, &cKill::FUN_006ecf84, &cKill::FUN_004479e8,
                                  MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mKiller", MtProperty::TYPE_STRING, &cKill::FUN_006ecf90, &cKill::FUN_004479f4,
                                  MtProperty::ATTR_READ_ONLY));
    cCount::vf10(list);
}

cKillCount::cKill::~cKill() {
}

void cKillCount::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mDeath", mDeath));
    list->FUN_002234b8(MtProperty(this, "mKill", mKill));
}

const MtDTI* cKillCount::cCount::vf18() {
    return mDead;
}

bool cKillCount::cCount::FUN_004478b4(const MtDTI& type, u32 flags) {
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

const char* cKillCount::cCount::FUN_006ecf84() const {
    return mDead->getName();
}

void cKillCount::cCount::FUN_004479e8(const char* name) {
}

const MtDTI* cKillCount::cCount::vf1C() {
    return mKiller;
}

const char* cKillCount::cCount::FUN_006ecf90() const {
    return mKiller->getName();
}

void cKillCount::cCount::FUN_004479f4(const char* name) {
}

void cKillCount::cCount::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mCount", &mCount));
    list->FUN_002234b8(MtProperty(this, "mFlag", &mFlag, MtProperty::ATTR_READ_ONLY));
}

bool cKillCount::cCount::FUN_00447b44(const MtDTI& type, u32 flags) {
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

void cKillCount::cDeath::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mDead", MtProperty::TYPE_STRING, &cDeath::FUN_006ecf84, &cDeath::FUN_004479e8,
                                  MtProperty::ATTR_READ_ONLY));
    cCount::vf10(list);
}

cKillCount::cDeath::~cDeath() {
}

} // namespace app
