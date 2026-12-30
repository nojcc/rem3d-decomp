#ifndef ENGINE_R_GEOMETRY2_H
#define ENGINE_R_GEOMETRY2_H

#include "engine/cCollisionNode.h"
#include "engine/cResource.h"

class rGeometry2Group;
struct MtCylinder;

// A file of collision shapes.
class rGeometry2 : public cResource {
    MT_CLASS(rGeometry2)

    // A shape of the file, which can follow joints. Where a property's label lacks the m, the member's name adds it;
    // the names that no property gives are ours.
    class cGeometry : public nCollision::cGeometry {
        MT_CLASS(cGeometry)

        cGeometry() {
            mpAttachGeometry = 0;
            mAttachMode = 0;
            mJointNo0 = 0xff;
            mJointNo1 = 0xff;
            mbScale = true;
            mpAttachModel = 0;
            mBeforeAttachPos0 = DAT_008edab0;
            mpAddonObject = 0;
        }
        virtual ~cGeometry();
        virtual void vf20();
        virtual void vf10(MtPropertyList* list);
        virtual void vf2C(const MtObject* source);
        virtual bool vf30() const {
            return nCollision::cGeometry::vf30();
        }
        virtual void vf34(bool active);
        virtual void vf38();
        virtual void vf3C(); // makes mpAttachGeometry a copy of the shape
        virtual void vf40(u32 type);

        void FUN_0014640c();

        // The shape in the world as each type, read and written by the property list.
        MtSphere FUN_0014785c() const;
        void FUN_00147a14(const MtSphere& sphere);
        MtCapsule FUN_00147f58() const;
        void FUN_0014836c(const MtCapsule& capsule);
        MtOBB FUN_001466d0() const;
        void FUN_00146f64(const MtOBB& obb);
        MtCylinder FUN_00148db0() const;
        void FUN_001491c4(const MtCylinder& cylinder);
        MtSphere FUN_0014a5bc() const; // of a swept sphere
        void FUN_0014a5e8(const MtSphere& sphere);

        MtGeometry* mpAttachGeometry;
        u8 mAttachMode;
        u8 mJointNo0;
        u8 mJointNo1;
        bool mbScale; // registered as "Scale"
        MtObject* mpAddonObject;
        MtObject* mpAttachModel;
        MtVector3 mBeforeAttachPos0;
    };

    // The shapes of one model, which a motion's sequence can switch.
    class cGeometryArray : public nCollision::cCollisionNode {
        MT_CLASS(cGeometryArray)

        cGeometryArray(const MtDTI* geometryDTI);
        virtual ~cGeometryArray();
        virtual void vf20();
        virtual void vf10(MtPropertyList* list);
        virtual void vf2C(const MtObject* source);
        virtual bool vf30() const;
        virtual void vf34(bool active);
        virtual void vf38(const nCollision::cCollisionNode* source, bool keepDTI, bool copyShapes);

        // Gives the model to the array and to its shapes.
        void FUN_00144ed4(MtObject* model);
        void FUN_00144f18(); // Probably attaches the shapes to the model

        MtObject* mpAddonObject;
        MtObject* unk54; // the model the shapes are attached to
        bool mFlgEnableSequence;
        u8 mMotionListIndex;
        u8 mSequenceIndex;
        u8 mTargetSequenceBitIndex;
        u32 unk5C;
        s32 unk60;
    };

    rGeometry2() {
        mAttr = 22;
        mpGeometry = 0;
        mpParentResource = 0;
    }
    virtual ~rGeometry2();
    virtual void vf10(MtPropertyList* list);
    virtual const char* vf1C() const {
        return "geo2";
    }
    virtual bool vf2C(MtStream& stream);
    virtual void vf3C(); // deletes the shapes

    bool FUN_006b75cc() const; // whether a group loaded it
    // mpGeometry. The original's linker replaced the calls of it with its one load; the name is ours.
    MtObject* getGeometry() const;

    u32 mMagic;
    u32 mVersion;
    MtObject* mpGeometry;
    rGeometry2Group* mpParentResource; // the group that loaded it, else null
};

#endif
