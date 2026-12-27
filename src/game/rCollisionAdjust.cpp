#include "game/rCollisionAdjust.h"

#include <string.h>

namespace mercs {

MT_NEW_INSTANCE(rCollisionAdjust::CollisionList)

rCollisionAdjust::MyDTI rCollisionAdjust::DTI("rCollisionAdjust", dtiOf<cResource>(), sizeof(rCollisionAdjust), 0, 0, 0,
                                              1);
rCollisionAdjust::CollisionList::MyDTI rCollisionAdjust::CollisionList::DTI("rCollisionAdjust::CollisionList",
                                                                            dtiOf<MtObject>(),
                                                                            sizeof(rCollisionAdjust::CollisionList), 0,
                                                                            0, 0, 1);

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

u32 rCollisionAdjust::CollisionList::FUN_005eecb0() {
    return mShape;
}

void rCollisionAdjust::CollisionList::FUN_005eecc0(u32 shape) {
    mShape = shape;
}

s32 rCollisionAdjust::CollisionList::FUN_00715a60() const {
    return mJointNo;
}

void rCollisionAdjust::CollisionList::FUN_005eec98(s32 jointNo) {
    mJointNo = jointNo;
}

MtVector3 rCollisionAdjust::CollisionList::FUN_00715ae4(u32 index) const {
    return mPoint[index];
}

void rCollisionAdjust::CollisionList::FUN_005ef330(const MtVector3& point, u32 index) {
    mPoint[index] = point;
}

u32 rCollisionAdjust::CollisionList::FUN_005ef2e4() {
    return mPointNum;
}

void rCollisionAdjust::CollisionList::FUN_005ef2ec(u32 num) {
    mPointNum = num;
}

f32 rCollisionAdjust::CollisionList::FUN_00715b14() const {
    return mRadius;
}

void rCollisionAdjust::CollisionList::FUN_005ef360(f32 radius) {
    mRadius = radius;
}

f32 rCollisionAdjust::CollisionList::FUN_00715a70() const {
    return mWidth;
}

void rCollisionAdjust::CollisionList::FUN_005eeca8(f32 width) {
    mWidth = width;
}

f32 rCollisionAdjust::CollisionList::FUN_00715a78() const {
    return mHeight;
}

void rCollisionAdjust::CollisionList::FUN_005eecb8(f32 height) {
    mHeight = height;
}

f32 rCollisionAdjust::CollisionList::FUN_00715a68() const {
    return mDepth;
}

void rCollisionAdjust::CollisionList::FUN_005eeca0(f32 depth) {
    mDepth = depth;
}

u32 rCollisionAdjust::CollisionList::FUN_00715a80() const {
    return mObjType;
}

void rCollisionAdjust::CollisionList::FUN_005eecc8(u32 type) {
    mObjType = type;
}

s32 rCollisionAdjust::CollisionList::FUN_005ef300(u32 index) {
    return mUserParamS32[index];
}

void rCollisionAdjust::CollisionList::FUN_005ef318(s32 value, u32 index) {
    mUserParamS32[index] = value;
}

u32 rCollisionAdjust::CollisionList::FUN_00715a90() const {
    return 2;
}

void rCollisionAdjust::CollisionList::FUN_005ef328(u32 num) {
}

f32 rCollisionAdjust::CollisionList::FUN_005ef2f4(u32 index) {
    return mUserParamF32[index];
}

void rCollisionAdjust::CollisionList::FUN_005ef30c(f32 value, u32 index) {
    mUserParamF32[index] = value;
}

u32 rCollisionAdjust::CollisionList::FUN_00715a88() const {
    return 2;
}

void rCollisionAdjust::CollisionList::FUN_005ef324(u32 num) {
}

void rCollisionAdjust::vf10(MtPropertyList* list) {
    cResource::vf10(list);
    list->FUN_002234b8(MtProperty(this, "magic", &magic, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "count", &count, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "Mode", MtProperty::TYPE_U32, &rCollisionAdjust::FUN_00715bf8,
                                  &rCollisionAdjust::FUN_005efd9c));
    list->FUN_002234b8(MtProperty(this, "CollisionData", MtProperty::TYPE_CLASS_REF, &rCollisionAdjust::FUN_005ef664,
                                  &rCollisionAdjust::FUN_005ef67c, 0, &rCollisionAdjust::FUN_005ef6b0,
                                  &rCollisionAdjust::FUN_005ef6b8));
}

void rCollisionAdjust::CollisionList::vf10(MtPropertyList* list) {
    list->FUN_002234b8(
        MtProperty(this, "Shape", MtProperty::TYPE_U32, &CollisionList::FUN_005eecb0, &CollisionList::FUN_005eecc0));
    list->FUN_002234b8(
        MtProperty(this, "JointNo", MtProperty::TYPE_S32, &CollisionList::FUN_00715a60, &CollisionList::FUN_005eec98));
    list->FUN_002234b8(MtProperty(this, "Point", MtProperty::TYPE_VECTOR3, &CollisionList::FUN_00715ae4,
                                  &CollisionList::FUN_005ef330, 0, &CollisionList::FUN_005ef2e4,
                                  &CollisionList::FUN_005ef2ec));
    list->FUN_002234b8(
        MtProperty(this, "Radius", MtProperty::TYPE_F32, &CollisionList::FUN_00715b14, &CollisionList::FUN_005ef360));
    list->FUN_002234b8(
        MtProperty(this, "Width", MtProperty::TYPE_F32, &CollisionList::FUN_00715a70, &CollisionList::FUN_005eeca8));
    list->FUN_002234b8(
        MtProperty(this, "Height", MtProperty::TYPE_F32, &CollisionList::FUN_00715a78, &CollisionList::FUN_005eecb8));
    list->FUN_002234b8(
        MtProperty(this, "Depth", MtProperty::TYPE_F32, &CollisionList::FUN_00715a68, &CollisionList::FUN_005eeca0));
    list->FUN_002234b8(MtProperty(this, "DamageAttr", &mDamageAttr));
    list->FUN_002234b8(MtProperty(this, "SequenceUse", &mSequenceUse));
    list->FUN_002234b8(MtProperty(this, "SequenceNo", &mSequenceNo));
    list->FUN_002234b8(
        MtProperty(this, "ObjType", MtProperty::TYPE_U32, &CollisionList::FUN_00715a80, &CollisionList::FUN_005eecc8));
    list->FUN_002234b8(MtProperty(this, "EyeHit", &mEyeHit));
    list->FUN_002234b8(MtProperty(this, "UserParamS32", MtProperty::TYPE_S32, &CollisionList::FUN_005ef300,
                                  &CollisionList::FUN_005ef318, 0, &CollisionList::FUN_00715a90,
                                  &CollisionList::FUN_005ef328));
    list->FUN_002234b8(MtProperty(this, "UserParamF32", MtProperty::TYPE_F32, &CollisionList::FUN_005ef2f4,
                                  &CollisionList::FUN_005ef30c, 0, &CollisionList::FUN_00715a88,
                                  &CollisionList::FUN_005ef324));
}

} // namespace mercs
