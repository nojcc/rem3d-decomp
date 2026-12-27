#ifndef ENGINE_R_GEOMETRY2_H
#define ENGINE_R_GEOMETRY2_H

#include "engine/cCollisionNode.h"
#include "engine/cResource.h"

class rGeometry2Group;

// A file of collision shapes.
class rGeometry2 : public cResource {
    MT_CLASS(rGeometry2)

    // A shape of the file, which can follow joints.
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
        virtual bool vf30() const {
            return nCollision::cCollisionNode::vf30();
        }
        virtual void vf34(bool active);
        virtual void vf38(const nCollision::cCollisionNode* source, bool keepDTI, bool copyShapes);

        // Gives the model to the array and to its shapes.
        void FUN_00144ed4(MtObject* model);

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
    virtual const char* getExt() const {
        return "geo2";
    }
    virtual bool vf2C(MtStream& stream);
    virtual void vf3C(); // deletes the shapes

    u32 mMagic;
    u32 mVersion;
    MtObject* mpGeometry;
    rGeometry2Group* mpParentResource; // the group that loaded it, else null
};

#endif
