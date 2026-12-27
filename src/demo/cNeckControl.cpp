#include "demo/cNeckControl.h"
#include "nex/Unk0039b810.h"
#include "engine/cUnit.h"

#include <math.h>

namespace app {

static const f32 RAD_TO_DEG = 180.0f / 3.14159265f;

MT_NEW_INSTANCE(cNeckControl::NeckControlInfo)
MT_NEW_INSTANCE(cNeckControl)

cNeckControl::MyDTI cNeckControl::DTI("cNeckControl", dtiOf<MtObject>(), sizeof(cNeckControl), 0, 0, 0, 2);
cNeckControl::NeckControlInfo::MyDTI cNeckControl::NeckControlInfo::DTI("cNeckControl::NeckControlInfo",
                                                                        dtiOf<MtObject>(),
                                                                        sizeof(cNeckControl::NeckControlInfo), 0, 0, 0,
                                                                        2);

const MtVector3 cNeckControl::DAT_0091dfd0(10000.0f, 10000.0f, 10000.0f);

// Matches except that the original's constant block starts with one more zero word,
// which nothing left in the image reads.
#ifdef NON_MATCHING
void cNeckControl::NeckControlInfo::vf10(MtPropertyList* list) {
    // Active
    list->FUN_002234b8(MtProperty(this, "\x83\x41\x83N\x83\x65\x83\x42\x83u", &mActive));
    // Bone number
    list->FUN_002234b8(MtProperty(this, "\x83{\x81[\x83\x93\x94\xd4\x8d\x86", &mBoneNo));
    // Angle limit, up
    list->FUN_002234b8(MtProperty(this, "\x8ap\x93x\x90\xa7\x8c\xc0 \x8f\xe3", &mLimitUp));
    // Angle limit, down
    list->FUN_002234b8(MtProperty(this, "\x8ap\x93x\x90\xa7\x8c\xc0 \x89\xba", &mLimitDown));
    // Angle limit, left
    list->FUN_002234b8(MtProperty(this, "\x8ap\x93x\x90\xa7\x8c\xc0 \x8d\xb6", &mLimitLeft));
    // Angle limit, right
    list->FUN_002234b8(MtProperty(this, "\x8ap\x93x\x90\xa7\x8c\xc0 \x89\x45", &mLimitRight));
    // Ratio at which turning starts
    list->FUN_002234b8(MtProperty(this, "\x90\xf9\x89\xf1\x8aJ\x8en\x82\xcc\x8a\x84\x8d\x87", &mStartRate));
}
#endif

cNeckControl::NeckControlInfo::NeckControlInfo(bool active, u32 boneNo, f32 up, f32 down, f32 left, f32 right,
                                               f32 startRate)
    : mActive(active), mBoneNo(boneNo), mLimitUp(up), mLimitDown(down), mLimitLeft(left), mLimitRight(right),
      mStartRate(startRate) {
}

cNeckControl::cNeckControl()
    : mpOwner(0), mMode(0), unk10(), unk50(0), mActive(false), unk60(0.0f), unk64(0.0f), unk68(FUN_00466220), unk6C(0),
      unk70(0.0f), unk74(0.0f), mSpeed(0.0f), mSpeedSmall(0.0f), mStareRate(0.0f), mAngleH(0.0f), mAngleV(0.0f),
      mTotalUp(0.0f), mTotalDown(0.0f), mTotalLeft(0.0f), mTotalRight(0.0f), mSearchUp(0.0f), mSearchDown(0.0f),
      mSearchLeft(0.0f), mSearchRight(0.0f), mEyeOffset(DAT_008edab0), mEyeFrom(DAT_008edab0), mEyeTo(DAT_008edab0) {
    unk10.mpModel = 0;
    unk10.mNo = 0;
    unk10.mOffset = MtVector3(0.0f, 0.0f, 0.0f);
    mTargetPos = DAT_0091dfd0;
}

cNeckControl::~cNeckControl() {
}

// Matches except that the original's constant block starts with one more zero word,
// which nothing left in the image reads.
#ifdef NON_MATCHING
void cNeckControl::vf10(MtPropertyList* list) {
    // Owner
    list->FUN_002234b8(MtProperty(this, "\x83I\x81[\x83i\x81[", &mpOwner, 0x10));
    // Active
    list->FUN_002234b8(MtProperty(this, "\x83\x41\x83N\x83\x65\x83\x42\x83u", &mActive));
    // Neck control bones
    list->FUN_002234b8(MtProperty(this, "\x8e\xf1\x90\xa7\x8c\xe4 \x83{\x81[\x83\x93", MtProperty::TYPE_CLASS_REF,
                                  &cNeckControl::FUN_006e4254, &cNeckControl::FUN_003ef9b8, 0,
                                  &cNeckControl::FUN_006e41b4, &cNeckControl::FUN_003ed31c));
    // Total turn angle, up
    list->FUN_002234b8(MtProperty(this, "\x89\xf1\x93]\x8ap\x93x\x8d\x87\x8cv \x8f\xe3", MtProperty::TYPE_F32,
                                  &cNeckControl::FUN_003ed284, &cNeckControl::FUN_003ed2ac,
                                  MtProperty::ATTR_READ_ONLY));
    // Total turn angle, down
    list->FUN_002234b8(MtProperty(this, "\x89\xf1\x93]\x8ap\x93x\x8d\x87\x8cv \x89\xba", MtProperty::TYPE_F32,
                                  &cNeckControl::FUN_003ed224, &cNeckControl::FUN_003ed384,
                                  MtProperty::ATTR_READ_ONLY));
    // Total turn angle, left
    list->FUN_002234b8(MtProperty(this, "\x89\xf1\x93]\x8ap\x93x\x8d\x87\x8cv \x8d\xb6", MtProperty::TYPE_F32,
                                  &cNeckControl::FUN_003ed244, &cNeckControl::FUN_003ed2a4,
                                  MtProperty::ATTR_READ_ONLY));
    // Total turn angle, right
    list->FUN_002234b8(MtProperty(this, "\x89\xf1\x93]\x8ap\x93x\x8d\x87\x8cv \x89\x45", MtProperty::TYPE_F32,
                                  &cNeckControl::FUN_003ed264, &cNeckControl::FUN_003ed2a8,
                                  MtProperty::ATTR_READ_ONLY));
    // Target
    list->FUN_002234b8(
        MtProperty(this, "\x83^\x81[\x83Q\x83\x62\x83g", MtProperty::TYPE_GROUP, MtProperty::ATTR_GROUP));
    // Mode
    list->FUN_002234b8(MtProperty(this, "\x83\x82\x81[\x83h", MtProperty::TYPE_U32, &cNeckControl::FUN_003ee880,
                                  &cNeckControl::FUN_003ee888));
    // Model
    list->FUN_002234b8(
        MtProperty(this, "\x83\x82\x83\x66\x83\x8b", reinterpret_cast<MtObject**>(&unk10.mpModel), 0x10));
    // Bone number
    list->FUN_002234b8(MtProperty(this, "\x83{\x81[\x83\x93\x94\xd4\x8d\x86", &unk10.mNo));
    // Target position
    list->FUN_002234b8(MtProperty(this, "\x83^\x81[\x83Q\x83\x62\x83g\x8d\xc0\x95W", &mTargetPos));
    // Offset
    list->FUN_002234b8(MtProperty(this, "\x83I\x83t\x83Z\x83\x62\x83g", &unk10.mOffset));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END, MtProperty::ATTR_GROUP));
    // Staring ratio
    list->FUN_002234b8(MtProperty(this, "\x83K\x83\x93\x8c\xa9\x94\xe4\x97\xa6", &mStareRate));
    // Turn speed
    list->FUN_002234b8(MtProperty(this, "\x89\xf1\x93]\x91\xac\x93x", &mSpeed));
    // Turn speed, small
    list->FUN_002234b8(MtProperty(this, "\x89\xf1\x93]\x91\xac\x93x \x8f\xac", &mSpeedSmall));
    // Search angle, up
    list->FUN_002234b8(MtProperty(this, "\x8d\xf5\x93G\x8ap\x93x \x8f\xe3", &mSearchUp));
    // Search angle, down
    list->FUN_002234b8(MtProperty(this, "\x8d\xf5\x93G\x8ap\x93x \x89\xba", &mSearchDown));
    // Search angle, left
    list->FUN_002234b8(MtProperty(this, "\x8d\xf5\x93G\x8ap\x93x \x8d\xb6", &mSearchLeft));
    // Search angle, right
    list->FUN_002234b8(MtProperty(this, "\x8d\xf5\x93G\x8ap\x93x \x89\x45", &mSearchRight));
    // Horizontal actual angle
    list->FUN_002234b8(MtProperty(this, "\x90\x85\x95\xbd\x8e\xc0\x8ap\x93x", &mAngleH, MtProperty::ATTR_READ_ONLY));
    // Horizontal total angle
    list->FUN_002234b8(
        MtProperty(this, "\x90\x85\x95\xbd\x8d\x87\x8cv\x8ap\x93x", &mTotalH, MtProperty::ATTR_READ_ONLY));
    for (u32 i = 0; i < unk50; i++) {
        // Horizontal individual angle
        list->FUN_002234b8(MtProperty(this, "\x90\x85\x95\xbd\x8c\xc2\x95\xca\x8ap\x93x", &unk40.at(i)->h,
                                      MtProperty::ATTR_READ_ONLY));
    }
    // Vertical actual angle
    list->FUN_002234b8(MtProperty(this, "\x90\x82\x92\xbc\x8e\xc0\x8ap\x93x", &mAngleV, MtProperty::ATTR_READ_ONLY));
    // Vertical total angle
    list->FUN_002234b8(
        MtProperty(this, "\x90\x82\x92\xbc\x8d\x87\x8cv\x8ap\x93x", &mTotalV, MtProperty::ATTR_READ_ONLY));
    for (u32 i = 0; i < unk50; i++) {
        // Vertical individual angle
        list->FUN_002234b8(MtProperty(this, "\x90\x82\x92\xbc\x8c\xc2\x95\xca\x8ap\x93x", &unk40.at(i)->v,
                                      MtProperty::ATTR_READ_ONLY));
    }
    // Gaze
    list->FUN_002234b8(MtProperty(this, "\x96\xda\x90\xfc", MtProperty::TYPE_GROUP, MtProperty::ATTR_GROUP));
    // Gaze origin offset
    list->FUN_002234b8(MtProperty(this, "\x96\xda\x90\xfc\x8c\xb3\x83I\x83t\x83Z\x83\x62\x83g", &mEyeOffset));
    // Gaze origin
    list->FUN_002234b8(MtProperty(this, "\x96\xda\x90\xfc\x8c\xb3", &mEyeFrom, MtProperty::ATTR_READ_ONLY));
    // Gaze destination
    list->FUN_002234b8(MtProperty(this, "\x96\xda\x90\xfc\x90\xe6", &mEyeTo, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END, MtProperty::ATTR_GROUP));
}
#endif

void cNeckControl::FUN_003ed320(uModel* model, f32 time) {
    unk10.mpModel = model;
    if (model) {
        mTargetPos = DAT_0091dfd0;
    }
    mMode = 1;
    startBlend(time);
}

void cNeckControl::FUN_003ef9fc(bool active, f32 time) {
    mActive = active;
    startBlend(time);
}

void cNeckControl::FUN_003ef9b8(const NeckControlInfo* info, s32 index) {
    NeckControlInfo& dst = unk38.unk0[index];
    dst = *info;
}

f32 cNeckControl::FUN_003ed2b0(f32 angle) {
    f32 a = fabsf(angle);
    f32 speed = 0.0f;
    if (mSpeed <= a) {
        speed = mSpeed;
    } else if (mSpeedSmall <= a) {
        speed = mSpeedSmall;
    }
    f32 step = static_cast<cUnit*>(mpOwner)->mDeltaTime * speed;
    if (angle >= 0.0f) {
        if (step > angle) {
            step = angle;
        }
    } else if (step < angle) {
        step = angle;
    }
    return step;
}

void cNeckControl::FUN_003ed31c(s32 num) {
}

// Differs in which registers hold the index and the bone.
#ifdef NON_MATCHING
void cNeckControl::FUN_003ed388() {
    mTotalUp = 0.0f;
    mTotalDown = 0.0f;
    mTotalLeft = 0.0f;
    mTotalRight = 0.0f;
    for (u32 i = 0; i < unk50; i++) {
        const NeckControlInfo& info = unk38.unk0[i];
        mTotalUp += info.mLimitUp;
        mTotalDown += info.mLimitDown;
        mTotalLeft += info.mLimitLeft;
        mTotalRight += info.mLimitRight;
    }
}
#endif

f32 cNeckControl::FUN_003ed284() {
    FUN_003ed388();
    return mTotalUp * RAD_TO_DEG;
}

void cNeckControl::FUN_003ed2ac(f32 degrees) {
    FUN_003ed388();
}

f32 cNeckControl::FUN_003ed224() {
    FUN_003ed388();
    return mTotalDown * RAD_TO_DEG;
}

void cNeckControl::FUN_003ed384(f32 degrees) {
    FUN_003ed388();
}

f32 cNeckControl::FUN_003ed244() {
    FUN_003ed388();
    return mTotalLeft * RAD_TO_DEG;
}

void cNeckControl::FUN_003ed2a4(f32 degrees) {
    FUN_003ed388();
}

f32 cNeckControl::FUN_003ed264() {
    FUN_003ed388();
    return mTotalRight * RAD_TO_DEG;
}

void cNeckControl::FUN_003ed2a8(f32 degrees) {
    FUN_003ed388();
}

u8 cNeckControl::FUN_003ee880() {
    return mMode;
}

void cNeckControl::FUN_003ee888(u32 mode) {
    if (static_cast<u8>(mode) < 3) {
        mMode = mode;
    }
}

cNeckControl::NeckControlInfo* cNeckControl::FUN_006e4254(s32 index) const {
    if (index > unk38.unk4) {
        return 0;
    }
    return &unk38.unk0[index];
}

s32 cNeckControl::FUN_006e41b4() const {
    return unk38.unk4;
}

} // namespace app
