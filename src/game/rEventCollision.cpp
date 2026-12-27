#include "game/rEventCollision.h"

namespace mercs {

MT_NEW_INSTANCE(rEventCollision::CollisionList)

rEventCollision::CollisionList::CollisionList() {
    mShape = 0;
    mJointNo = -1;
    mWorldPos = DAT_008edab0;
    mAngle = DAT_008edab0;
    mPointNum = 2;
    mPoint[0] = DAT_008edab0;
    mPoint[1] = MtVector3(0.0f, 170.0f, 0.0f);
    mRadius = 40.0f;
    mWidth = 40.0f;
    mHeight = 40.0f;
    mDepth = 40.0f;
    mSequenceUse = false;
    mSequenceNo = 0;
    unk70 = mPoint[0];
    mIsHitDeg = false;
    mHitDegType = 0;
    mHitDegStart = 0.0f;
    mHitDegEnd = 0.0f;
    mHitAbleChara = 0;
    mHitCondition = 0;
    unk98 = 0;
}

rEventCollision::CollisionList::~CollisionList() {
}

u32 rEventCollision::CollisionList::FUN_007158fc() const {
    return mShape;
}

void rEventCollision::CollisionList::FUN_005edac0(u32 shape) {
    mShape = shape;
}

u32 rEventCollision::CollisionList::FUN_005ee16c() {
    return mPointNum;
}

void rEventCollision::CollisionList::FUN_005ee174(u32 num) {
    mPointNum = num;
}

MtVector3 rEventCollision::CollisionList::FUN_00715950(u32 index) const {
    return mPoint[index];
}

void rEventCollision::CollisionList::FUN_005ee180(const MtVector3& point, u32 index) {
    mPoint[index] = point;
}

void rEventCollision::vf10(MtPropertyList* list) {
    cResource::vf10(list);
    list->FUN_002234b8(MtProperty("magic", &magic, this, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty("count", &count, this, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(
        MtProperty("Mode", MtProperty::TYPE_U32, this, &rEventCollision::FUN_00715a58, &rEventCollision::FUN_005eeb40));
    list->FUN_002234b8(MtProperty("CollisionData", MtProperty::TYPE_CLASS_REF, this, &rEventCollision::FUN_005ee4dc,
                                  &rEventCollision::FUN_005ee4f4, &rEventCollision::FUN_005ee528,
                                  &rEventCollision::FUN_005ee530));
}

void rEventCollision::CollisionList::vf10(MtPropertyList* list) {
    list->FUN_002234b8(
        MtProperty("Shape", MtProperty::TYPE_U32, this, &CollisionList::FUN_007158fc, &CollisionList::FUN_005edac0));
    list->FUN_002234b8(MtProperty("ShapeType", MtProperty::TYPE_U32, this, &CollisionList::FUN_007158fc,
                                  &CollisionList::FUN_005edac0, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty("mJointNo", &mJointNo, this));
    list->FUN_002234b8(MtProperty("mWorldPos", &mWorldPos, this));
    list->FUN_002234b8(MtProperty("mAngle", &mAngle, this));
    list->FUN_002234b8(MtProperty("Point", MtProperty::TYPE_VECTOR3, this, &CollisionList::FUN_00715950,
                                  &CollisionList::FUN_005ee180, &CollisionList::FUN_005ee16c,
                                  &CollisionList::FUN_005ee174));
    list->FUN_002234b8(MtProperty("mRadius", &mRadius, this));
    list->FUN_002234b8(MtProperty("mWidth", &mWidth, this));
    list->FUN_002234b8(MtProperty("mHeight", &mHeight, this));
    list->FUN_002234b8(MtProperty("mDepth", &mDepth, this));
    list->FUN_002234b8(MtProperty("mSequenceUse", &mSequenceUse, this));
    list->FUN_002234b8(MtProperty("mSequenceNo", &mSequenceNo, this));
    list->FUN_002234b8(MtProperty("mIsHitDeg", &mIsHitDeg, this));
    list->FUN_002234b8(MtProperty("mHitDegType", &mHitDegType, this));
    list->FUN_002234b8(MtProperty("mHitDegStart", &mHitDegStart, this));
    list->FUN_002234b8(MtProperty("mHitDegEnd", &mHitDegEnd, this));
    list->FUN_002234b8(MtProperty("mHitAbleChara", &mHitAbleChara, this));
    list->FUN_002234b8(MtProperty("mHitCondition", &mHitCondition, this));
}

} // namespace mercs
