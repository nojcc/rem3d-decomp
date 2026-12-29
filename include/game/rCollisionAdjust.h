#ifndef GAME_R_COLLISION_ADJUST_H
#define GAME_R_COLLISION_ADJUST_H

#include "engine/cResource.h"
#include "engine/MtArray.h"
#include "engine/MtPropertyList.h"

namespace mercs {

// The members' names are the property labels with m in front.
class rCollisionAdjust : public cResource {
    MT_CLASS(rCollisionAdjust)

    // Where a property's label lacks the m, the member's name adds it; the names that no property gives are ours.
    class CollisionList : public MtObject {
        MT_CLASS(CollisionList)

        CollisionList();
        virtual ~CollisionList();
        virtual void vf10(MtPropertyList* list);

        u32 FUN_005eecb0(); // the shape
        void FUN_005eecc0(u32 shape);
        s32 FUN_00715a60() const; // the joint
        void FUN_005eec98(s32 jointNo);
        MtVector3 FUN_00715ae4(u32 index) const; // a point
        void FUN_005ef330(const MtVector3& point, u32 index);
        u32 FUN_005ef2e4(); // the number of points
        void FUN_005ef2ec(u32 num);
        f32 FUN_00715b14() const; // the radius
        void FUN_005ef360(f32 radius);
        f32 FUN_00715a70() const; // the width
        void FUN_005eeca8(f32 width);
        f32 FUN_00715a78() const; // the height
        void FUN_005eecb8(f32 height);
        f32 FUN_00715a68() const; // the depth
        void FUN_005eeca0(f32 depth);
        u32 FUN_00715a80() const; // the object type
        void FUN_005eecc8(u32 type);
        s32 FUN_005ef300(u32 index);
        void FUN_005ef318(s32 value, u32 index);
        u32 FUN_00715a90() const; // the number of integer parameters
        void FUN_005ef328(u32 num);
        f32 FUN_005ef2f4(u32 index);
        void FUN_005ef30c(f32 value, u32 index);
        u32 FUN_00715a88() const; // the number of float parameters
        void FUN_005ef324(u32 num);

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

    u32 FUN_00715bf8() const; // the mode
    void FUN_005efd9c(u32 mode);
    CollisionList* FUN_005ef664(u32 index);
    void FUN_005ef67c(CollisionList* data, u32 index);
    u32 FUN_005ef6b0();
    void FUN_005ef6b8(u32 num);

    u32 magic;
    s32 count;
    MtArray mCollisionData;
    u8 mMode;
    char unk7D[0xb];
};

} // namespace mercs

#endif
