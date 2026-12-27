#include "demo/rCollisionAdjust.h"

#include <string.h>

namespace app {

MT_NEW_INSTANCE(rCollisionAdjust::CollisionList)

rCollisionAdjust::MyDTI rCollisionAdjust::DTI("rCollisionAdjust", dtiOf<cResource>(), sizeof(rCollisionAdjust), 0, 0, 0,
                                              2);
rCollisionAdjust::CollisionList::MyDTI rCollisionAdjust::CollisionList::DTI("rCollisionAdjust::CollisionList",
                                                                            dtiOf<MtObject>(),
                                                                            sizeof(rCollisionAdjust::CollisionList), 0,
                                                                            0, 0, 2);

rCollisionAdjust::CollisionList::CollisionList() {
    mShape = 0;
    mJointNo = -1;
    mPointNum = 2;
    mPoint[0] = DAT_008edab0;
    mPoint[1] = MtVector3(0.0f, -10.0f, 0.0f);
    mRadius = 10.0f;
    mWidth = 10.0f;
    mHeight = 10.0f;
    mDepth = 10.0f;
    mDamageAttr = 0;
    mSequenceUse = false;
    mSequenceNo = 0;
    mObjType = 0;
    mEyeHit = false;
    unk50 = mPoint[0];
    memset(mUserParamS32, 0, sizeof(mUserParamS32));
    memset(mUserParamF32, 0, sizeof(mUserParamF32));
    unk70 = 0;
}

rCollisionAdjust::CollisionList::~CollisionList() {
}

u32 rCollisionAdjust::CollisionList::FUN_0045ed10() {
    return mShape;
}

void rCollisionAdjust::CollisionList::FUN_0045ed20(u32 shape) {
    mShape = shape;
}

s32 rCollisionAdjust::CollisionList::FUN_006eed98() const {
    return mJointNo;
}

void rCollisionAdjust::CollisionList::FUN_0045ecf8(s32 jointNo) {
    mJointNo = jointNo;
}

MtVector3 rCollisionAdjust::CollisionList::FUN_006eee1c(u32 index) const {
    return mPoint[index];
}

void rCollisionAdjust::CollisionList::FUN_0045f390(const MtVector3& point, u32 index) {
    mPoint[index] = point;
}

u32 rCollisionAdjust::CollisionList::FUN_0045f344() {
    return mPointNum;
}

void rCollisionAdjust::CollisionList::FUN_0045f34c(u32 num) {
    mPointNum = num;
}

f32 rCollisionAdjust::CollisionList::FUN_006eee4c() const {
    return mRadius;
}

void rCollisionAdjust::CollisionList::FUN_0045f3c0(f32 radius) {
    mRadius = radius;
}

f32 rCollisionAdjust::CollisionList::FUN_006eeda8() const {
    return mWidth;
}

void rCollisionAdjust::CollisionList::FUN_0045ed08(f32 width) {
    mWidth = width;
}

f32 rCollisionAdjust::CollisionList::FUN_006eedb0() const {
    return mHeight;
}

void rCollisionAdjust::CollisionList::FUN_0045ed18(f32 height) {
    mHeight = height;
}

f32 rCollisionAdjust::CollisionList::FUN_006eeda0() const {
    return mDepth;
}

void rCollisionAdjust::CollisionList::FUN_0045ed00(f32 depth) {
    mDepth = depth;
}

u32 rCollisionAdjust::CollisionList::FUN_006eedb8() const {
    return mObjType;
}

void rCollisionAdjust::CollisionList::FUN_0045ed28(u32 type) {
    mObjType = type;
}

s32 rCollisionAdjust::CollisionList::FUN_0045f360(u32 index) {
    return mUserParamS32[index];
}

void rCollisionAdjust::CollisionList::FUN_0045f378(s32 value, u32 index) {
    mUserParamS32[index] = value;
}

u32 rCollisionAdjust::CollisionList::FUN_006eedc8() const {
    return 2;
}

void rCollisionAdjust::CollisionList::FUN_0045f388(u32 num) {
}

f32 rCollisionAdjust::CollisionList::FUN_0045f354(u32 index) {
    return mUserParamF32[index];
}

void rCollisionAdjust::CollisionList::FUN_0045f36c(f32 value, u32 index) {
    mUserParamF32[index] = value;
}

u32 rCollisionAdjust::CollisionList::FUN_006eedc0() const {
    return 2;
}

void rCollisionAdjust::CollisionList::FUN_0045f384(u32 num) {
}

void rCollisionAdjust::vf10(MtPropertyList* list) {
    cResource::vf10(list);
    list->FUN_002234b8(MtProperty(this, "magic", &magic, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "count", &count, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "Mode", MtProperty::TYPE_U32, &rCollisionAdjust::FUN_006eef30,
                                  &rCollisionAdjust::FUN_0045fdfc));
    list->FUN_002234b8(MtProperty(this, "CollisionData", MtProperty::TYPE_CLASS_REF, &rCollisionAdjust::FUN_0045f6c4,
                                  &rCollisionAdjust::FUN_0045f6dc, 0, &rCollisionAdjust::FUN_0045f710,
                                  &rCollisionAdjust::FUN_0045f718));
}

void rCollisionAdjust::CollisionList::vf10(MtPropertyList* list) {
    list->FUN_002234b8(
        MtProperty(this, "Shape", MtProperty::TYPE_U32, &CollisionList::FUN_0045ed10, &CollisionList::FUN_0045ed20));
    list->FUN_002234b8(
        MtProperty(this, "JointNo", MtProperty::TYPE_S32, &CollisionList::FUN_006eed98, &CollisionList::FUN_0045ecf8));
    list->FUN_002234b8(MtProperty(this, "Point", MtProperty::TYPE_VECTOR3, &CollisionList::FUN_006eee1c,
                                  &CollisionList::FUN_0045f390, 0, &CollisionList::FUN_0045f344,
                                  &CollisionList::FUN_0045f34c));
    list->FUN_002234b8(
        MtProperty(this, "Radius", MtProperty::TYPE_F32, &CollisionList::FUN_006eee4c, &CollisionList::FUN_0045f3c0));
    list->FUN_002234b8(
        MtProperty(this, "Width", MtProperty::TYPE_F32, &CollisionList::FUN_006eeda8, &CollisionList::FUN_0045ed08));
    list->FUN_002234b8(
        MtProperty(this, "Height", MtProperty::TYPE_F32, &CollisionList::FUN_006eedb0, &CollisionList::FUN_0045ed18));
    list->FUN_002234b8(
        MtProperty(this, "Depth", MtProperty::TYPE_F32, &CollisionList::FUN_006eeda0, &CollisionList::FUN_0045ed00));
    list->FUN_002234b8(MtProperty(this, "DamageAttr", &mDamageAttr));
    list->FUN_002234b8(MtProperty(this, "SequenceUse", &mSequenceUse));
    list->FUN_002234b8(MtProperty(this, "SequenceNo", &mSequenceNo));
    list->FUN_002234b8(
        MtProperty(this, "ObjType", MtProperty::TYPE_U32, &CollisionList::FUN_006eedb8, &CollisionList::FUN_0045ed28));
    list->FUN_002234b8(MtProperty(this, "EyeHit", &mEyeHit));
    list->FUN_002234b8(MtProperty(this, "UserParamS32", MtProperty::TYPE_S32, &CollisionList::FUN_0045f360,
                                  &CollisionList::FUN_0045f378, 0, &CollisionList::FUN_006eedc8,
                                  &CollisionList::FUN_0045f388));
    list->FUN_002234b8(MtProperty(this, "UserParamF32", MtProperty::TYPE_F32, &CollisionList::FUN_0045f354,
                                  &CollisionList::FUN_0045f36c, 0, &CollisionList::FUN_006eedc0,
                                  &CollisionList::FUN_0045f384));
}

} // namespace app
