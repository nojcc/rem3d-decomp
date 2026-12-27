#include "demo/cKillCount.h"

namespace app {

MT_NEW_INSTANCE(cKillCount::cKill)
MT_NEW_INSTANCE(cKillCount::cCount)
MT_NEW_INSTANCE(cKillCount::cDeath)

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
