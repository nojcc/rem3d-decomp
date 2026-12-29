#include "game/cNeckControl.h"
#include "nex/Unk0039b810.h"

namespace mercs {

static const f32 RAD_TO_DEG = 180.0f / 3.14159265f;

MT_NEW_INSTANCE(cNeckControl::NeckControlInfo)
MT_NEW_INSTANCE(cNeckControl)

cNeckControl::MyDTI cNeckControl::DTI("cNeckControl", dtiOf<MtObject>(), sizeof(cNeckControl), 0, 0, 0, 1);
cNeckControl::NeckControlInfo::MyDTI cNeckControl::NeckControlInfo::DTI("cNeckControl::NeckControlInfo",
                                                                        dtiOf<MtObject>(),
                                                                        sizeof(cNeckControl::NeckControlInfo), 0, 0, 0,
                                                                        1);

const MtVector3 cNeckControl::DAT_008d76d0(10000.0f, 10000.0f, 10000.0f);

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
    : mpOwner(0), mMode(0), unk10(), unk50(0), mActive(false), unk60(0.0f), unk64(0.0f), unk68(FUN_005f2150), unk6C(0),
      unk70(0.0f), unk74(0.0f), mSpeed(0.0f), mSpeedSmall(0.0f), mStareRate(0.0f), mAngleH(0.0f), mAngleV(0.0f),
      mTotalUp(0.0f), mTotalDown(0.0f), mTotalLeft(0.0f), mTotalRight(0.0f), mSearchUp(0.0f), mSearchDown(0.0f),
      mSearchLeft(0.0f), mSearchRight(0.0f), mEyeOffset(DAT_008edab0), mEyeFrom(DAT_008edab0), mEyeTo(DAT_008edab0) {
    unk10.mpModel = 0;
    unk10.mNo = 0;
    unk10.mOffset = MtVector3(0.0f, 0.0f, 0.0f);
    mTargetPos = DAT_008d76d0;
}

cNeckControl::~cNeckControl() {
}

// Matches except that the original's constant block starts with one more zero word,
// which nothing left in the image reads.
#ifdef NON_MATCHING
void cNeckControl::vf10(MtPropertyList* list) {
    // Owner
    list->FUN_002234b8(MtProperty(this, "\x83I\x81[\x83i\x81[", &mpOwner, MtProperty::ATTR_10));
    // Active
    list->FUN_002234b8(MtProperty(this, "\x83\x41\x83N\x83\x65\x83\x42\x83u", &mActive));
    // Neck control bones
    list->FUN_002234b8(MtProperty(this, "\x8e\xf1\x90\xa7\x8c\xe4 \x83{\x81[\x83\x93", MtProperty::TYPE_CLASS_REF,
                                  &cNeckControl::FUN_006fda48, &cNeckControl::FUN_00501730, 0,
                                  &cNeckControl::FUN_006fd9a8, &cNeckControl::FUN_0050013c));
    // Total turn angle, up
    list->FUN_002234b8(MtProperty(this, "\x89\xf1\x93]\x8ap\x93x\x8d\x87\x8cv \x8f\xe3", MtProperty::TYPE_F32,
                                  &cNeckControl::FUN_00500110, &cNeckControl::FUN_00500138,
                                  MtProperty::ATTR_READ_ONLY));
    // Total turn angle, down
    list->FUN_002234b8(MtProperty(this, "\x89\xf1\x93]\x8ap\x93x\x8d\x87\x8cv \x89\xba", MtProperty::TYPE_F32,
                                  &cNeckControl::FUN_005000b0, &cNeckControl::FUN_005001a4,
                                  MtProperty::ATTR_READ_ONLY));
    // Total turn angle, left
    list->FUN_002234b8(MtProperty(this, "\x89\xf1\x93]\x8ap\x93x\x8d\x87\x8cv \x8d\xb6", MtProperty::TYPE_F32,
                                  &cNeckControl::FUN_005000d0, &cNeckControl::FUN_00500130,
                                  MtProperty::ATTR_READ_ONLY));
    // Total turn angle, right
    list->FUN_002234b8(MtProperty(this, "\x89\xf1\x93]\x8ap\x93x\x8d\x87\x8cv \x89\x45", MtProperty::TYPE_F32,
                                  &cNeckControl::FUN_005000f0, &cNeckControl::FUN_00500134,
                                  MtProperty::ATTR_READ_ONLY));
    // Target
    list->FUN_002234b8(
        MtProperty(this, "\x83^\x81[\x83Q\x83\x62\x83g", MtProperty::TYPE_GROUP, MtProperty::ATTR_GROUP));
    // Mode
    list->FUN_002234b8(MtProperty(this, "\x83\x82\x81[\x83h", MtProperty::TYPE_U32, &cNeckControl::FUN_00500f0c,
                                  &cNeckControl::FUN_00500f14));
    // Model
    list->FUN_002234b8(MtProperty(this, "\x83\x82\x83\x66\x83\x8b", reinterpret_cast<MtObject**>(&unk10.mpModel),
                                  MtProperty::ATTR_10));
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

void cNeckControl::FUN_00500140(uModel* model, f32 time) {
    unk10.mpModel = model;
    if (model) {
        mTargetPos = DAT_008d76d0;
    }
    mMode = 1;
    startBlend(time);
}

void cNeckControl::FUN_00501774(bool active, f32 time) {
    mActive = active;
    startBlend(time);
}

void cNeckControl::FUN_00501730(const NeckControlInfo* info, s32 index) {
    NeckControlInfo& dst = unk38.unk0[index];
    dst = *info;
}

void cNeckControl::FUN_0050013c(s32 num) {
}

// Differs in which registers hold the index and the bone.
#ifdef NON_MATCHING
void cNeckControl::FUN_005001a8() {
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

f32 cNeckControl::FUN_00500110() {
    FUN_005001a8();
    return mTotalUp * RAD_TO_DEG;
}

void cNeckControl::FUN_00500138(f32 degrees) {
    FUN_005001a8();
}

f32 cNeckControl::FUN_005000b0() {
    FUN_005001a8();
    return mTotalDown * RAD_TO_DEG;
}

void cNeckControl::FUN_005001a4(f32 degrees) {
    FUN_005001a8();
}

f32 cNeckControl::FUN_005000d0() {
    FUN_005001a8();
    return mTotalLeft * RAD_TO_DEG;
}

void cNeckControl::FUN_00500130(f32 degrees) {
    FUN_005001a8();
}

f32 cNeckControl::FUN_005000f0() {
    FUN_005001a8();
    return mTotalRight * RAD_TO_DEG;
}

void cNeckControl::FUN_00500134(f32 degrees) {
    FUN_005001a8();
}

u8 cNeckControl::FUN_00500f0c() {
    return mMode;
}

void cNeckControl::FUN_00500f14(u32 mode) {
    if (static_cast<u8>(mode) < 3) {
        mMode = mode;
    }
}

cNeckControl::NeckControlInfo* cNeckControl::FUN_006fda48(s32 index) const {
    if (index > unk38.unk4) {
        return 0;
    }
    return &unk38.unk0[index];
}

s32 cNeckControl::FUN_006fd9a8() const {
    return unk38.unk4;
}

} // namespace mercs
