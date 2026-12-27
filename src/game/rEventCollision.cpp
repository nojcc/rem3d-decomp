#include "game/rEventCollision.h"
#include "nex/Unk0039b810.h"

namespace mercs {

MT_NEW_INSTANCE(rEventCollision::CollisionList)

rEventCollision::MyDTI rEventCollision::DTI("rEventCollision", dtiOf<cResource>(), sizeof(rEventCollision), 0, 0, 0, 1);
rEventCollision::CollisionList::MyDTI rEventCollision::CollisionList::DTI("rEventCollision::CollisionList",
                                                                          dtiOf<MtObject>(),
                                                                          sizeof(rEventCollision::CollisionList), 0, 0,
                                                                          0, 1);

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
    list->FUN_002234b8(MtProperty(this, "magic", &magic, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "count", &count, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(
        MtProperty(this, "Mode", MtProperty::TYPE_U32, &rEventCollision::FUN_00715a58, &rEventCollision::FUN_005eeb40));
    list->FUN_002234b8(MtProperty(this, "CollisionData", MtProperty::TYPE_CLASS_REF, &rEventCollision::FUN_005ee4dc,
                                  &rEventCollision::FUN_005ee4f4, 0, &rEventCollision::FUN_005ee528,
                                  &rEventCollision::FUN_005ee530));
}

void rEventCollision::CollisionList::vf10(MtPropertyList* list) {
    list->FUN_002234b8(
        MtProperty(this, "Shape", MtProperty::TYPE_U32, &CollisionList::FUN_007158fc, &CollisionList::FUN_005edac0));
    list->FUN_002234b8(MtProperty(this, "ShapeType", MtProperty::TYPE_U32, &CollisionList::FUN_007158fc,
                                  &CollisionList::FUN_005edac0, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mJointNo", &mJointNo));
    list->FUN_002234b8(MtProperty(this, "mWorldPos", &mWorldPos));
    list->FUN_002234b8(MtProperty(this, "mAngle", &mAngle));
    list->FUN_002234b8(MtProperty(this, "Point", MtProperty::TYPE_VECTOR3, &CollisionList::FUN_00715950,
                                  &CollisionList::FUN_005ee180, 0, &CollisionList::FUN_005ee16c,
                                  &CollisionList::FUN_005ee174));
    list->FUN_002234b8(MtProperty(this, "mRadius", &mRadius));
    list->FUN_002234b8(MtProperty(this, "mWidth", &mWidth));
    list->FUN_002234b8(MtProperty(this, "mHeight", &mHeight));
    list->FUN_002234b8(MtProperty(this, "mDepth", &mDepth));
    list->FUN_002234b8(MtProperty(this, "mSequenceUse", &mSequenceUse));
    list->FUN_002234b8(MtProperty(this, "mSequenceNo", &mSequenceNo));
    list->FUN_002234b8(MtProperty(this, "mIsHitDeg", &mIsHitDeg));
    list->FUN_002234b8(MtProperty(this, "mHitDegType", &mHitDegType));
    list->FUN_002234b8(MtProperty(this, "mHitDegStart", &mHitDegStart));
    list->FUN_002234b8(MtProperty(this, "mHitDegEnd", &mHitDegEnd));
    list->FUN_002234b8(MtProperty(this, "mHitAbleChara", &mHitAbleChara));
    list->FUN_002234b8(MtProperty(this, "mHitCondition", &mHitCondition));
}

} // namespace mercs
