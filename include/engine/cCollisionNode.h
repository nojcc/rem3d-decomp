#ifndef ENGINE_C_COLLISION_NODE_H
#define ENGINE_C_COLLISION_NODE_H

#include "engine/MtArray.h"
#include "engine/cUnit.h"
#include "engine/cGeometryJoint.h"

// The array a node holds, named after its destructor: an MtArray with two members more.
class Unk00241360 : public MtArray {
  public:
    Unk00241360() : MtArray(false), unk14(0), unk18(false) {
    }
    virtual ~Unk00241360();

    MtObject* unk14;
    bool unk18;
};

// What a joint group's "mpMotionSequenceSupport" answers to; the class is not declared yet.
class Unk0013b3ac : public MtObject {
  public:
    bool FUN_0013b3ac(); // Probably whether the group is to be active
};

namespace nCollision {

// An array of shapes of one class, with the box around them.
class cCollisionNode : public cObjectBase {
    MT_CLASS(cCollisionNode)

    // geometryDTI: the class of the shapes, which must be a cGeometry.
    cCollisionNode(const MtDTI* geometryDTI);
    virtual ~cCollisionNode();
    virtual void vf20();
    virtual void vf10(MtPropertyList* list);
    // Copies source: the class of its shapes unless keepDTI, and its shapes too if asked for.
    virtual void vf38(const cCollisionNode* source, bool keepDTI, bool copyShapes);
    virtual void vf3C() {
    }
    virtual void vf40() {
    }
    // Adds a shape that takes geometry; returns its index, else -1.
    virtual u32 vf44(MtGeometry* geometry, bool localAllocate);
    // Gives the shape at index geometry, adding one if there is none there.
    virtual u32 vf48(MtGeometry* geometry, u32 index, bool localAllocate);
    virtual void vf4C() {
    }
    virtual MtGeometry* vf50(u32 index);
    virtual void vf54() {
    }
    virtual void vf58() {
    }
    virtual void vf5C(); // deletes the shapes
    virtual void vf60() {
    }
    virtual void vf64() {
    }
    virtual void vf68() {
    }
    virtual void vf6C() {
    }

    cGeometry* FUN_00131a04(u32 index);
    void FUN_00131a28();              // sets the box from the shapes' boxes
    const char* FUN_006b6464() const; // "EditDTI"
    // The number of shapes. The original's linker replaced the calls of it with its one load.
    u32 FUN_006b648c() const;
    const cGeometry* FUN_006b6494(u32 index) const; // the shape at index, else null
    void FUN_00131404(const char* name);            // sets "EditDTI"

    const MtDTI* mpEditDTI;
    Unk00241360 mGeometryArray;
    MtAABB mBoundingAABB;
    u32 unk48;
    u8 unk4C;
};

// Shapes that follow joints, with an ID for each.
class cGeometryJointGroup : public cCollisionNode {
    MT_CLASS(cGeometryJointGroup)

    cGeometryJointGroup(const MtDTI* geometryDTI);
    virtual ~cGeometryJointGroup();
    virtual void vf20();
    virtual void vf10(MtPropertyList* list);
    virtual bool vf30() const;
    virtual void vf34(bool active);
    // Copies source, the joints' "Free" values and objects only if asked for.
    virtual void vf70(const cGeometryJointGroup* source, bool copyShapes, bool copyFree, bool copyFreeObject);

    u32 getUniqueID(u32 index);
    void setUniqueID(u32 id, u32 index);
    u32 FUN_00139a2c();            // the number of IDs
    void FUN_00139a34(u32 number); // sets it
    void FUN_00139878(u32 unk);    // Probably sets "mpParentUnit"

    cGeometryJoint::Free mFree;
    MtObject* mpFreeObject;
    cUnit* unk64;
    u32 mID;
    u32 mUniqueIDNum;
    u32* mpUniqueID;
    MtObject* mpMotionSequenceSupport;
};

} // namespace nCollision

extern const u32 DAT_008b6488;

#endif
