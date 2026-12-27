#include "game/cKillCount.h"

namespace mercs {

MT_NEW_INSTANCE(cKillCount::cKill)
MT_NEW_INSTANCE(cKillCount::cCount)
MT_NEW_INSTANCE(cKillCount::cDeath)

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
