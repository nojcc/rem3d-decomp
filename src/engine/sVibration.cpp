#include "engine/sVibration.h"

#include "engine/MtPropertyList.h"
#include "engine/sMain.h"

MT_NEW_INSTANCE(sVibration)

// Right but for the register that holds the address of the zero vector.
#ifdef NON_MATCHING
sVibration::CameraVibration::CameraVibration() {
    reset();
}
#endif

// The original calls vf2C and vf30 through the table and does not inline vf18.
#ifdef NON_MATCHING
sVibration::sVibration() {
    mpInstance = this;
    mPadViewportNo[0] = 0;
    mVibReqType = 0;
    mVibPad = vf2C();
    mVibCamera = vf30();
    mVibListNo = 0;
    mVibPriority = 0;
    mVibPos = DAT_008edab0;
    mVibUnitParentNo = -1;
    mpVibUnit = 0;
    mVibFinishTime = 1.0f;
    mpVibration.mp = 0;
    unk518 = 0;
    mDeltaTime = 0;
    mDeltaTimeScale = 1.0f;
    vf18();
}
#endif

sVibration::~sVibration() {
    mpInstance = 0;
    mpVibration.release();
}

// Two words short: the constant table holds the function that does not set a count twice, the original once.
#ifdef NON_MATCHING
void sVibration::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "System Parameter", MtProperty::TYPE_GROUP, 4));
    list->FUN_002234b8(MtProperty(this, "mpVibration", "resource",
                                  reinterpret_cast<MtProperty::GetResource>(&sVibration::FUN_0018191c),
                                  static_cast<MtProperty::SetResource>(&sVibration::FUN_00181924)));
    list->FUN_002234b8(MtProperty(this, "mVibrationId", &mVibrationId, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mPadVibrationNum", MtProperty::TYPE_U32, &sVibration::FUN_006bbdfc,
                                  &sVibration::FUN_001818ec, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mCameraVibrationNum", MtProperty::TYPE_U32, &sVibration::FUN_006bbe50,
                                  &sVibration::FUN_001818ec, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mDeltaTime", &mDeltaTime, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mDeltaTimeScale", &mDeltaTimeScale));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "mPadViewportNo", MtProperty::TYPE_U32, &sVibration::FUN_006bbdf0,
                                  &sVibration::FUN_00182354, 0, &sVibration::FUN_006bc674, &sVibration::FUN_001818ec));
    list->FUN_002234b8(MtProperty(this, "Request Parameter", MtProperty::TYPE_GROUP, 4));
    list->FUN_002234b8(MtProperty(this, "mVibReqType", &mVibReqType));
    list->FUN_002234b8(MtProperty(this, "mVibListNo", &mVibListNo));
    list->FUN_002234b8(MtProperty(this, "mVibPriority", &mVibPriority));
    list->FUN_002234b8(MtProperty(this, "mVibPad", &mVibPad));
    list->FUN_002234b8(MtProperty(this, "mVibCamera", &mVibCamera));
    list->FUN_002234b8(MtProperty(this, "mVibPos", &mVibPos));
    list->FUN_002234b8(MtProperty(this, "mpVibUnit", &mpVibUnit, 0x10));
    list->FUN_002234b8(MtProperty(this, "mVibUnitParentNo", &mVibUnitParentNo));
    list->FUN_002234b8(MtProperty(this, "mVibFinishTime", &mVibFinishTime));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "Request", static_cast<MtProperty::Func>(&sVibration::FUN_001829fc),
                                  MtProperty::ATTR_GROUP | MtProperty::ATTR_BUTTON));
    list->FUN_002234b8(MtProperty(this, "Stop", static_cast<MtProperty::Func>(&sVibration::FUN_00181890),
                                  MtProperty::ATTR_GROUP | MtProperty::ATTR_BUTTON));
    list->FUN_002234b8(MtProperty(this, "Finish", static_cast<MtProperty::Func>(&sVibration::FUN_00182970),
                                  MtProperty::ATTR_GROUP | MtProperty::ATTR_BUTTON));
}
#endif

// The original keeps the loop over the one pad and lays out the cameras' loop differently.
#ifdef NON_MATCHING
void sVibration::vf18() {
    mpVibration.release();
    for (u32 i = 0; i < 8; i++) {
        mSlot[i].stop();
    }
    mVibrationId = 0;
    for (u32 i = 0; i < 1; i++) {
        mPad[i].reset();
    }
    for (u32 i = 0; i < 8; i++) {
        mCamera[i].reset();
    }
}
#endif

void sVibration::FUN_00181890() {
    for (u32 i = 0; i < 8; i++) {
        if (mSlot[i].isActive()) {
            mSlot[i].stop();
        }
    }
}

void sVibration::FUN_001818ec(u32 num) {
}

cResource* sVibration::FUN_0018191c() {
    return mpVibration.mp;
}

void sVibration::FUN_00181924(cResource* res) {
    mpVibration.release();
    mpVibration.mp = res;
    if (mpVibration.mp) {
        FUN_00697924(mpVibration.mp);
    }
}

void sVibration::FUN_00182354(u32 viewport, u32 no) {
    if (viewport >= 8) {
        viewport = mPadViewportNo[no] == 0 ? 7 : 0;
    }
    mPadViewportNo[no] = viewport;
}

void sVibration::FUN_00182970() {
    f32 time = mVibFinishTime;
    for (u32 i = 0; i < 8; i++) {
        if (mSlot[i].isActive()) {
            mSlot[i].fadeOut(time);
        }
    }
}

u32 sVibration::FUN_006bbdf0(u32 no) const {
    return mPadViewportNo[no];
}

// The original counts these without unrolling the loop.
#ifdef NON_MATCHING
u32 sVibration::FUN_006bbdfc() const {
    u32 num = 0;
    for (u32 i = 0; i < 8; i++) {
        if (mSlot[i].mFlag & 1) {
            num++;
        }
    }
    return num;
}

u32 sVibration::FUN_006bbe50() const {
    u32 num = 0;
    for (u32 i = 0; i < 8; i++) {
        if (mSlot[i].mFlag & 2) {
            num++;
        }
    }
    return num;
}
#endif

u32 sVibration::FUN_006bc674() const {
    return 1;
}

u32 sVibration::vf2C() const {
    return 1;
}

u32 sVibration::vf30() const {
    return 1;
}

u64 sVibration::vf34() const {
    return sMain::getInstance()->mTimer;
}
