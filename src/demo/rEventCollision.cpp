#include "demo/rEventCollision.h"
#include "nex/Unk0039b810.h"

namespace app {

MT_NEW_INSTANCE(rEventCollision::CollisionList)

rEventCollision::MyDTI rEventCollision::DTI("rEventCollision", dtiOf<cResource>(), sizeof(rEventCollision), 0, 0, 0, 2);
rEventCollision::CollisionList::MyDTI rEventCollision::CollisionList::DTI("rEventCollision::CollisionList",
                                                                          dtiOf<MtObject>(),
                                                                          sizeof(rEventCollision::CollisionList), 0, 0,
                                                                          0, 2);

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

u32 rEventCollision::CollisionList::FUN_006eec34() const {
    return mShape;
}

void rEventCollision::CollisionList::FUN_0045db20(u32 shape) {
    mShape = shape;
}

u32 rEventCollision::CollisionList::FUN_0045e1cc() {
    return mPointNum;
}

void rEventCollision::CollisionList::FUN_0045e1d4(u32 num) {
    mPointNum = num;
}

MtVector3 rEventCollision::CollisionList::FUN_006eec88(u32 index) const {
    return mPoint[index];
}

void rEventCollision::CollisionList::FUN_0045e1e0(const MtVector3& point, u32 index) {
    mPoint[index] = point;
}

void rEventCollision::vf10(MtPropertyList* list) {
    cResource::vf10(list);
    list->FUN_002234b8(MtProperty(this, "magic", &magic, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "count", &count, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(
        MtProperty(this, "Mode", MtProperty::TYPE_U32, &rEventCollision::FUN_006eed90, &rEventCollision::FUN_0045eba0));
    list->FUN_002234b8(MtProperty(this, "CollisionData", MtProperty::TYPE_CLASS_REF, &rEventCollision::FUN_0045e53c,
                                  &rEventCollision::FUN_0045e554, 0, &rEventCollision::FUN_0045e588,
                                  &rEventCollision::FUN_0045e590));
}

void rEventCollision::CollisionList::vf10(MtPropertyList* list) {
    list->FUN_002234b8(
        MtProperty(this, "Shape", MtProperty::TYPE_U32, &CollisionList::FUN_006eec34, &CollisionList::FUN_0045db20));
    list->FUN_002234b8(MtProperty(this, "ShapeType", MtProperty::TYPE_U32, &CollisionList::FUN_006eec34,
                                  &CollisionList::FUN_0045db20, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mJointNo", &mJointNo));
    list->FUN_002234b8(MtProperty(this, "mWorldPos", &mWorldPos));
    list->FUN_002234b8(MtProperty(this, "mAngle", &mAngle));
    list->FUN_002234b8(MtProperty(this, "Point", MtProperty::TYPE_VECTOR3, &CollisionList::FUN_006eec88,
                                  &CollisionList::FUN_0045e1e0, 0, &CollisionList::FUN_0045e1cc,
                                  &CollisionList::FUN_0045e1d4));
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

} // namespace app
