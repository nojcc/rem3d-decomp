#include "engine/uModel.h"

#include <string.h>

MT_NEW_INSTANCE(uModel::Joint)

uModel::Joint::Joint() {
    unk98_16 = 0;
    unk9C = 0;
}

void uModel::Joint::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "State", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(
        MtProperty(this, "mAttr", MtProperty::TYPE_U32, &Joint::getAttr, &Joint::setAttr, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "mParent", MtProperty::TYPE_U32, &Joint::FUN_00719d9c, &Joint::FUN_00643948,
                                  MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "mSymmetry", MtProperty::TYPE_U32, &Joint::getSymmetry, &Joint::setSymmetry,
                                  MtProperty::ATTR_GROUP));
    list->FUN_002234b8(
        MtProperty(this, "mType", MtProperty::TYPE_U32, &Joint::getType, &Joint::setType, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "mNo", MtProperty::TYPE_U32, &Joint::getNo, &Joint::setNo,
                                  MtProperty::ATTR_GROUP | MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mChildNum", MtProperty::TYPE_U32, &Joint::getChildNum,
                                  MtProperty::ATTR_GROUP | MtProperty::ATTR_READ_ONLY, MtProperty::Func()));
    list->FUN_002234b8(MtProperty(this, "mLength", &mLength, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "mOffset", &mOffset, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "Constraint", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mpConstraint", reinterpret_cast<MtObject**>(&mpConstraint)));
    list->FUN_002234b8(MtProperty(this, "Coord", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mQuat", &mQuat));
    list->FUN_002234b8(MtProperty(this, "mScale", &mScale));
    list->FUN_002234b8(MtProperty(this, "mTrans", &mTrans));
    list->FUN_002234b8(MtProperty(this, "mDepth", &mDepth));
}

uModel::Joint* uModel::Joint::FUN_00643918() {
    u32 no = mParent;
    return no != 255 ? &unk9C->unk25C[no] : 0;
}

void uModel::Joint::FUN_00643948(u32 parent) {
    mParent = parent;
}

void uModel::Joint::setSymmetry(u32 symmetry) {
    mSymmetry = symmetry;
}

void uModel::Joint::setNo(u32 no) {
    mNo = no;
}

void uModel::Joint::setAttr(u32 attr) {
    mAttr = attr;
}

void uModel::Joint::setType(u32 type) {
    mType = type;
}

void uModel::Joint::FUN_00643974(const MtVector3& scale) {
    mScale = scale;
}

// The operations are right; their order and the registers are not.
#ifdef NON_MATCHING
MtMatrix uModel::Joint::FUN_00719cbc() const {
    const MtVector3& t = mTrans;
    f32 y2 = mQuat.y * 2.0f;
    f32 x2 = mQuat.x * 2.0f;
    f32 z2 = mQuat.z * 2.0f;
    f32 xx = mQuat.x * x2;
    f32 xy = mQuat.x * y2;
    f32 xz = mQuat.x * z2;
    f32 yy = mQuat.y * y2;
    f32 yz = mQuat.y * z2;
    f32 zz = mQuat.z * z2;
    f32 wx = mQuat.w * x2;
    f32 wy = mQuat.w * y2;
    f32 wz = mQuat.w * z2;
    MtMatrix m;
    m.v[0].x = 1.0f - (yy + zz);
    m.v[0].y = xy + wz;
    m.v[0].z = xz - wy;
    m.v[0].w = 0.0f;
    m.v[1].x = xy - wz;
    m.v[1].y = 1.0f - (xx + zz);
    m.v[1].z = yz + wx;
    m.v[1].w = 0.0f;
    m.v[2].x = xz + wy;
    m.v[2].y = yz - wx;
    m.v[2].z = 1.0f - (xx + yy);
    m.v[2].w = 0.0f;
    m.v[3].x = t.x;
    m.v[3].y = t.y;
    m.v[3].z = t.z;
    m.v[3].w = 1.0f;
    return m;
}
#endif

void uModel::Motion::setMotionNo(u32 no) {
    mMotionNo = no;
    mState |= 2;
    mInterCount = mInterFrame;
}

#ifdef NON_MATCHING
u32 uModel::Motion::FUN_00643aac(u32 no, s32 from, s32 to) {
    const Sequence* sequence = mpSequence[no];
    if (!sequence) {
        return 0;
    }
    s32 num = sequence->mKeyNum;
    const SequenceKey* key = sequence->mpKey;
    s32 frame = 0;
    u32 value = 0;
    for (s32 i = 0; i < num; i++) {
        frame += key[i].frames;
        if (frame > from) {
            value |= key[i].value;
        }
        if (frame > to) {
            break;
        }
    }
    return value;
}
#endif

void uModel::Motion::FUN_00644304(f32 frame) {
    mPrevFrame = frame;
    mFrame = frame;
}

uModel::Motion::Motion() {
    mMotionNo = -1;
    mBlend = 1.0f;
    mInterCount = 0.0f;
    mInterFrame = 0.0f;
    unk60 = 0.0f;
    mState = 0;
    unk08 = 0;
    mAttr = 0;
    mPrevFrame = 0.0f;
    mFrame = 0.0f;
    unk14 = 0.0f;
    mSpeed = 1.0f;
    mFrameMax = 0.0f;
    unk10 = 0.0f;
    unk128 = 0;
    unk18 = 1.0f;
    unk20 = DAT_008edca0;
    unk30 = DAT_008edab0;
    memset(mSequence, 0, sizeof(mSequence));
    memset(mPrevSequence, 0, sizeof(mPrevSequence));
    memset(mpSequence, 0, sizeof(mpSequence));
    mInterCurve = DAT_008b6568;
    memset(unkD8, 0, sizeof(unkD8));
}

uModel::Motion::~Motion() {
    DTI.getAllocator()->memFree(unk128);
}

MtObject* uModel::Constraint::MyDTI::newInstance() const {
    return 0;
}

bool uModel::Motion::FUN_00719ea0() const {
    if (mState & 4) {
        return true;
    }
    return false;
}

MT_NEW_INSTANCE(uModel::Motion)
