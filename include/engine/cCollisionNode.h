#ifndef ENGINE_C_COLLISION_NODE_H
#define ENGINE_C_COLLISION_NODE_H

#include "engine/MtArrayCustom.h"
#include "engine/cUnit.h"
#include "engine/cGeometryJoint.h"

// What a joint group's "mpMotionSequenceSupport" answers to; the class is not declared yet.
class Unk0013b3ac : public MtObject {
  public:
    bool FUN_0013b3ac(); // Probably whether the group is to be active
};

namespace nCollision {

// An array of shapes of one class, with the box around them. The members' names are the property labels with m or mp in
// front.
class cCollisionNode : public cObjectBase {
    MT_CLASS(cCollisionNode)

    // geometryDTI: the class of the shapes, which must be a cGeometry.
    cCollisionNode(const MtDTI* geometryDTI);
    virtual ~cCollisionNode();
    virtual void vf20();
    virtual void vf10(MtPropertyList* list);
    // Copies source: the class of its shapes unless keepDTI, and its shapes too if asked for.
    virtual void vf38(const cCollisionNode* source, bool keepDTI, bool copyShapes);
    // The original has zero in the slots of vf3C, vf40, vf4C, vf54, vf58, vf60, vf64, vf68 and vf6C: nothing is known
    // of their bodies.
    virtual void vf3C();
    virtual void vf40();
    // Adds a shape that takes geometry; returns its index, else -1.
    virtual u32 vf44(MtGeometry* geometry, bool localAllocate);
    // Gives the shape at index geometry, adding one if there is none there.
    virtual u32 vf48(MtGeometry* geometry, u32 index, bool localAllocate);
    virtual void vf4C();
    virtual MtGeometry* vf50(u32 index);
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C(); // deletes the shapes
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();

    cGeometry* FUN_00131a04(u32 index);
    void FUN_00131a28(); // sets the box from the shapes' boxes
    // Tells whether unk4C is clear, setting it if asked to.
    bool FUN_001315f8(u32 set);
    const char* FUN_006b6464() const; // "EditDTI"
    // The number of shapes. The original's linker replaced the calls of it with its one load.
    u32 FUN_006b648c() const;
    const cGeometry* FUN_006b6494(u32 index) const; // the shape at index, else null
    // What "Disp" reads and writes. Nothing is stored.
    void FUN_00131414(bool disp);
    bool FUN_006b63f4() const;
    void FUN_00131404(const char* name); // sets "EditDTI"

    const MtDTI* mpEditDTI;
    MtCollisionUtil::MtArrayCustom mGeometryArray;
    MtAABB mBoundingAABB;
    u32 unk48;
    u8 unk4C;
};

// Shapes that follow joints, with an ID for each. Where a property's label lacks the m, the member's name adds it; the
// names that no property gives are ours.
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
    u32 FUN_00139a2c();             // the number of IDs
    void FUN_00139a34(u32 number);  // sets it
    void FUN_00139878(cUnit* unit); // Probably sets "mpParentUnit"
    cUnit* FUN_006b6bac() const;
    // The geometry and the "mpFreeObject" of the shape at index, else null.
    MtGeometry* FUN_006b6bb4(u32 index) const;
    MtObject* FUN_001399e0(u32 index);
    // mpFreeObject. The original's linker replaced the calls of it with its one load; the name is ours.
    MtObject* getFreeObject() const;

    cGeometryJoint::Free mFree;
    MtObject* mpFreeObject;
    cUnit* unk64;
    u32 mID;
    u32 mUniqueIDNum;
    u32* mpUniqueID;
    MtObject* mpMotionSequenceSupport;
};

// Probably the base of what sCollision holds for a node. Only what is used is declared.
class cCollisionNodeObject : public cCollisionNode {
    MT_CLASS(cCollisionNodeObject)

    virtual ~cCollisionNodeObject();

    void setUnk60(u32 value); // sets the filter; the name is ours
    // Hands the node an object, deleting the one it has if it owns that one.
    void FUN_0013a618(MtObject* object);

    // Probably adds a shape.
    void FUN_00139ffc(MtGeometry* geometry, s32 a, s32 b, u32 c, u32 d, u32 e);

    char unk4D[0xf];
    u32 unk5C; // probably the group
    u32 unk60; // the filter
    char unk64[0x18];
    MtObject* unk7C; // what the node is for
    bool unk80;      // whether unk7C is deleted with the node
};

} // namespace nCollision

extern const u32 DAT_008b6488;

#endif
