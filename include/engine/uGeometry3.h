#ifndef ENGINE_U_GEOMETRY3_H
#define ENGINE_U_GEOMETRY3_H

#include "engine/cCollisionNode.h"
#include "engine/cUnit.h"

class rGeometry3;

// A unit that holds one group of collision shapes that follow joints.
class uGeometry3 : public cUnit {
    MT_CLASS(uGeometry3)

    uGeometry3() : mGeometryGroup(&nCollision::cGeometryJoint::DTI) {
        mpRGeometry = 0;
        mpColliderNode = 0;
        mFlgUseGroupID = true;
        mUseGroupID = 0xffffffff;
        mUseGroupIndex = 0xffffffff;
        mUserPtrUseMode = 0;
    }
    virtual ~uGeometry3();
    virtual void vf10(MtPropertyList* list);
    virtual void vf18() {
        cUnit::vf18();
    }
    virtual void vf20();
    virtual void vf24() {
    }
    virtual void vf28();
    virtual void vf2C(cDraw* context);
    virtual const char* getName() {
        return "uGeometry3";
    }

    // "AttachModel"
    cUnit* FUN_006b6ba4() const;
    void FUN_00139870(cUnit* model);
    // "mpRGeometry"
    rGeometry3* FUN_00188ff4();
    void FUN_00188ffc(rGeometry3* resource);
    // "mUseGroupID" and "mUseGroupIndex": setting the one in use takes its group again.
    u32 FUN_006bc964() const;
    void FUN_00188be0(u32 id);
    u32 FUN_006bc96c() const;
    void FUN_00189048(u32 index);
    void FUN_001891e8(); // "RestoreGeometry"
    // Gives node the shapes of the group.
    void FUN_001890c0(nCollision::cCollisionNodeObject* node);

    rGeometry3* mpRGeometry;
    nCollision::cGeometryJointGroup mGeometryGroup;
    nCollision::cCollisionNodeObject* mpColliderNode;
    u32 mUseGroupID;
    u32 mUseGroupIndex;
    bool mFlgUseGroupID;
    u32 mUserPtrUseMode; // what a node's shapes keep of the group's
};

#endif
