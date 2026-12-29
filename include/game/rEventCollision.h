#ifndef GAME_R_EVENT_COLLISION_H
#define GAME_R_EVENT_COLLISION_H

#include "engine/cResource.h"
#include "engine/MtArray.h"
#include "engine/MtPropertyList.h"

namespace mercs {

// The members' names are the property labels with m in front.
class rEventCollision : public cResource {
    MT_CLASS(rEventCollision)

    // Where a property's label lacks the m, the member's name adds it; the names that no property gives are ours.
    class CollisionList : public MtObject {
        MT_CLASS(CollisionList)

        CollisionList();
        virtual ~CollisionList();
        virtual void vf10(MtPropertyList* list);

        u32 FUN_007158fc() const; // the shape
        void FUN_005edac0(u32 shape);
        u32 FUN_005ee16c(); // the number of points
        void FUN_005ee174(u32 num);
        MtVector3 FUN_00715950(u32 index) const; // a point
        void FUN_005ee180(const MtVector3& point, u32 index);

        s8 mShape;
        s32 mJointNo;
        MtVector3 mWorldPos;
        MtVector3 mAngle;
        u32 mPointNum;
        MtVector3 mPoint[2];
        f32 mRadius;
        f32 mWidth;
        f32 mHeight;
        f32 mDepth;
        bool mSequenceUse;
        u32 mSequenceNo;
        MtVector3 unk70;
        bool mIsHitDeg;
        u32 mHitDegType;
        f32 mHitDegStart;
        f32 mHitDegEnd;
        u32 mHitAbleChara;
        u32 mHitCondition;
        u32 unk98;
    };

    rEventCollision();
    virtual ~rEventCollision();
    virtual void vf10(MtPropertyList* list);

    u32 FUN_00715a58() const; // the mode
    void FUN_005eeb40(u32 mode);
    CollisionList* FUN_005ee4dc(u32 index);
    void FUN_005ee4f4(CollisionList* data, u32 index);
    u32 FUN_005ee528();
    void FUN_005ee530(u32 num);

    u32 magic;
    s32 count;
    MtArray mCollisionData;
    u8 mMode;
    char unk7D[3];
    MtObject* unk80; // cEventCollision puts its parent here
    char unk84[4];
};

} // namespace mercs

#endif
