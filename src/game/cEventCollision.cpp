#include "game/cEventCollision.h"

namespace mercs {

MT_NEW_INSTANCE(cEventCollision)

// Not exact: the original's constant table has four zero bytes before the accessors, and the arguments of "HitResult"
// are loaded in pairs, which makes it two words shorter.
#ifdef NON_MATCHING
void cEventCollision::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mpResource", "resource", &mpResource, 0, 0));
    if (mpResource->mMode == 1) {
        list->FUN_002234b8(
            MtProperty("set resource parent", static_cast<MtProperty::Func>(&cEventCollision::FUN_005eb6b0), this, 10));
    }
    list->FUN_002234b8(MtProperty("mIsActive", &mIsActive, this, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty("HitResultGroup", MtProperty::TYPE_GROUP, this, 4));
    list->FUN_002234b8(MtProperty("HitResult", MtProperty::TYPE_BOOL, this, &cEventCollision::FUN_007157e4,
                                  &cEventCollision::FUN_005eb87c, &cEventCollision::FUN_00715770,
                                  &cEventCollision::FUN_005eb710, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty("", MtProperty::TYPE_GROUP_END, this));
    list->FUN_002234b8(MtProperty("CollisionActiveGroup", MtProperty::TYPE_GROUP, this, 4));
    list->FUN_002234b8(MtProperty("CollisionActive", MtProperty::TYPE_BOOL, this, &cEventCollision::FUN_00715780,
                                  &cEventCollision::FUN_005eb87c, &cEventCollision::FUN_00715770,
                                  &cEventCollision::FUN_005eb710, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty("", MtProperty::TYPE_GROUP_END, this));
}
#endif

void cEventCollision::FUN_005eb6b0() {
    if (mpResource) {
        mpResource->unk80 = unk04;
    }
}

void cEventCollision::FUN_005eb6c4(s32 no, bool active) {
    if (no >= 0 && no < mActive.mNum) {
        mActive.mpData[no] = active;
    }
}

void cEventCollision::FUN_005eb6e0() {
}

// The registers of the original loop differ.
#ifdef NON_MATCHING
void cEventCollision::FUN_005eb6e4() {
    s32 num = mHit.mNum;
    for (s32 i = 0; i < num; i++) {
        mHit[i] = false;
    }
}
#endif

void cEventCollision::FUN_005eb710(s32 num) {
}

void cEventCollision::FUN_005eb87c(bool value, s32 no) {
}

cEventCollision::cEventCollision() {
    unk04 = 0;
    mpResource = 0;
    mIsActive = true;
    mHit.clear();
    unk18.clear();
    mActive.clear();
}

cEventCollision::~cEventCollision() {
    if (mpResource) {
        FUN_00697960(mpResource);
        mpResource = 0;
    }
    mHit.clear();
    s32 num = unk18.mNum;
    for (s32 i = 0; i < num; i++) {
        for (s32 j = 0; j < 4; j++) {
            unk18[i].unk00[j] = 0;
        }
    }
    unk18.clear();
    mActive.clear();
}

u32 cEventCollision::FUN_00715770() const {
    return mpResource ? mpResource->mCollisionData.mLength : 0;
}

bool cEventCollision::FUN_00715780(s32 no) const {
    if (no < 0 || no >= mActive.mNum) {
        return false;
    }
    return mActive.mpData[no];
}

bool cEventCollision::FUN_007157e4(s32 no) const {
    if (no < 0 || no >= mHit.mNum) {
        return false;
    }
    return mHit.mpData[no];
}

} // namespace mercs
