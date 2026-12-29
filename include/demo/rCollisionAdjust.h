#ifndef DEMO_R_COLLISION_ADJUST_H
#define DEMO_R_COLLISION_ADJUST_H

#include "engine/cResource.h"
#include "engine/MtArray.h"
#include "engine/MtPropertyList.h"

namespace app {

// The members' names are the property labels with m in front.
class rCollisionAdjust : public cResource {
    MT_CLASS(rCollisionAdjust)

    // Where a property's label lacks the m, the member's name adds it; the names that no property gives are ours.
    class CollisionList : public MtObject {
        MT_CLASS(CollisionList)

        CollisionList();
        virtual ~CollisionList();
        virtual void vf10(MtPropertyList* list);

        u32 FUN_0045ed10(); // the shape
        void FUN_0045ed20(u32 shape);
        s32 FUN_006eed98() const; // the joint
        void FUN_0045ecf8(s32 jointNo);
        MtVector3 FUN_006eee1c(u32 index) const; // a point
        void FUN_0045f390(const MtVector3& point, u32 index);
        u32 FUN_0045f344(); // the number of points
        void FUN_0045f34c(u32 num);
        f32 FUN_006eee4c() const; // the radius
        void FUN_0045f3c0(f32 radius);
        f32 FUN_006eeda8() const; // the width
        void FUN_0045ed08(f32 width);
        f32 FUN_006eedb0() const; // the height
        void FUN_0045ed18(f32 height);
        f32 FUN_006eeda0() const; // the depth
        void FUN_0045ed00(f32 depth);
        u32 FUN_006eedb8() const; // the object type
        void FUN_0045ed28(u32 type);
        s32 FUN_0045f360(u32 index);
        void FUN_0045f378(s32 value, u32 index);
        u32 FUN_006eedc8() const; // the number of integer parameters
        void FUN_0045f388(u32 num);
        f32 FUN_0045f354(u32 index);
        void FUN_0045f36c(f32 value, u32 index);
        u32 FUN_006eedc0() const; // the number of float parameters
        void FUN_0045f384(u32 num);

        u8 mShape;
        s32 mJointNo;
        u32 mPointNum;
        MtVector3 mPoint[2];
        f32 mRadius;
        f32 mWidth;
        f32 mHeight;
        f32 mDepth;
        u32 mDamageAttr;
        bool mSequenceUse;
        u32 mSequenceNo;
        u8 mObjType;
        bool mEyeHit;
        MtVector3 unk50;
        s32 mUserParamS32[2];
        f32 mUserParamF32[2];
        u32 unk70;
    };

    rCollisionAdjust();
    virtual ~rCollisionAdjust();
    virtual void vf10(MtPropertyList* list);

    u32 FUN_006eef30() const; // the mode
    void FUN_0045fdfc(u32 mode);
    CollisionList* FUN_0045f6c4(u32 index);
    void FUN_0045f6dc(CollisionList* data, u32 index);
    u32 FUN_0045f710();
    void FUN_0045f718(u32 num);

    u32 magic;
    s32 count;
    MtArray mCollisionData;
    u8 mMode;
    char unk7D[0xb];
};

} // namespace app

#endif
