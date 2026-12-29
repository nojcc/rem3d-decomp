#include "engine/MtNetObject.h"
#include "engine/MtPropertyList.h"

#ifdef NON_MATCHING
MT_NEW_INSTANCE(MtNetObject)

// 001c7480.
MtNetObject::MtNetObject() : mIsThreadSafe(true), mLockCount(0) {
    MtMemclr(&mFatal, sizeof(mFatal));
}
#endif

MtNetObject::~MtNetObject() {
}

void MtNetObject::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "NetObject-Common-Instance", MtProperty::TYPE_GROUP));
    list->FUN_002234b8(MtProperty(this, "mIsThreadSafe", &mIsThreadSafe, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mLockCount", &mLockCount, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mFatal.mNo", &mFatal.mNo));
    list->FUN_002234b8(MtProperty(this, "mFatal.mCause", &mFatal.mCause));
    list->FUN_002234b8(MtProperty(this, "mFatal.mNative", &mFatal.mNative));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
}

bool MtNetObject::vf18() const {
    return mFatal.mNo != 0;
}

#ifdef NON_MATCHING
void MtNetObject::vf1C(Fatal* out) {
    if (out) {
        FUN_001c7180();
        MtMemcpy(out, &mFatal, sizeof(mFatal));
        FUN_001c7214();
    }
}

void MtNetObject::vf20() {
    FUN_001c7180();
    MtMemclr(&mFatal, sizeof(mFatal));
    FUN_001c7214();
}

void MtNetObject::vf24(const Fatal* fatal) {
    if (fatal) {
        FUN_001c7180();
        if (!vf18()) {
            MtMemcpy(&mFatal, fatal, sizeof(mFatal));
        }
        FUN_001c7214();
    }
}

void MtNetObject::vf28(s32 no, s32 cause, s32 native) {
    FUN_001c7180();
    if (!vf18()) {
        mFatal.mNo = no;
        mFatal.mCause = cause;
        mFatal.mNative = native;
    }
    FUN_001c7214();
}
#endif
