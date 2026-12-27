#include "demo/cEventCollision.h"
#include "nex/Unk0039b810.h"

namespace app {

MT_NEW_INSTANCE(cEventCollision)

cEventCollision::MyDTI cEventCollision::DTI("cEventCollision", dtiOf<MtObject>(), sizeof(cEventCollision), 0, 0, 0, 2);

// Not exact: the original's constant table has four zero bytes before the accessors, and the arguments of "HitResult"
// are loaded in pairs, which makes it two words shorter.
#ifdef NON_MATCHING
void cEventCollision::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mpResource", "resource", &mpResource, 0, 0));
    if (mpResource->mMode == 1) {
        list->FUN_002234b8(
            MtProperty(this, "set resource parent", static_cast<MtProperty::Func>(&cEventCollision::FUN_0045b744), 10));
    }
    list->FUN_002234b8(MtProperty(this, "mIsActive", &mIsActive, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "HitResultGroup", MtProperty::TYPE_GROUP, 4));
    list->FUN_002234b8(MtProperty(this, "HitResult", MtProperty::TYPE_BOOL, &cEventCollision::FUN_006eeb1c,
                                  &cEventCollision::FUN_0045b8f4, MtProperty::ATTR_READ_ONLY,
                                  &cEventCollision::FUN_006eeaa8, &cEventCollision::FUN_0045b788));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "CollisionActiveGroup", MtProperty::TYPE_GROUP, 4));
    list->FUN_002234b8(MtProperty(this, "CollisionActive", MtProperty::TYPE_BOOL, &cEventCollision::FUN_006eeab8,
                                  &cEventCollision::FUN_0045b8f4, MtProperty::ATTR_READ_ONLY,
                                  &cEventCollision::FUN_006eeaa8, &cEventCollision::FUN_0045b788));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
}
#endif

void cEventCollision::FUN_0045b744() {
    if (mpResource) {
        mpResource->unk80 = unk04;
    }
}

// The registers of the original loop differ.
#ifdef NON_MATCHING
void cEventCollision::FUN_0045b75c() {
    s32 num = mHit.mNum;
    for (s32 i = 0; i < num; i++) {
        mHit[i] = false;
    }
}
#endif

void cEventCollision::FUN_0045b788(s32 num) {
}

void cEventCollision::FUN_0045b8f4(bool value, s32 no) {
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
        mpResource->FUN_00697960();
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

u32 cEventCollision::FUN_006eeaa8() const {
    return mpResource ? mpResource->mCollisionData.mLength : 0;
}

bool cEventCollision::FUN_006eeab8(s32 no) const {
    if (no < 0 || no >= mActive.mNum) {
        return false;
    }
    return mActive.mpData[no];
}

bool cEventCollision::FUN_006eeb1c(s32 no) const {
    if (no < 0 || no >= mHit.mNum) {
        return false;
    }
    return mHit.mpData[no];
}

} // namespace app
