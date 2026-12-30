#ifndef ENGINE_U_MODEL_H
#define ENGINE_U_MODEL_H

#include "engine/MtArray.h"
#include "engine/MtEaseCurve.h"
#include "engine/MtPropertyList.h"
#include "engine/MtMatrix.h"
#include "engine/MtQuaternion.h"
#include "engine/Unk0066def8.h"
#include "engine/rMotionList.h"
#include "engine/uBaseModel.h"

#include <string.h>

class cDraw;
class cResource;

extern u8 DAT_0083e2d4[]; // the joint table of a model without joints: all 255

// A model in the world, with joints that motions move. Members declared as properties have the engine's names; the
// others are named after their offsets or have names of ours.
class uModel : public uBaseModel {
    MT_CLASS(uModel)

    class Joint;
    class Constraint;

    // Probably one motion being played on the model.
    class Motion : public MtObject {
        MT_CLASS(Motion)

        // What the motion keeps for each joint; only what is read is declared. The name is ours.
        struct Unk128 {
            char unk00[0x30];
            u32 unk30;
        };

        Motion();
        virtual ~Motion();
        virtual void vf10(MtPropertyList* list);

        u32 getMotionNo() const {
            return mMotionNo;
        }
        void setMotionNo(u32 no);
        f32 FUN_00719eb0() const { // getter of the property mFrame
            return mFrame;
        }
        f32 getPrevFrame() const { // the name is ours
            return mPrevFrame;
        }
        void FUN_00644304(f32 frame); // setter of the property mFrame
        bool FUN_00719ea0() const;    // bit 2 of mState
        // The values of sequence no that are set in the frames after from and up to to.
        u32 FUN_00643aac(u32 no, s32 from, s32 to);

        u16 mMotionNo;
        u16 mState;
        u16 unk08;
        u32 mAttr;
        f32 unk10;
        f32 unk14;
        f32 unk18;
        MtQuaternion unk20;
        MtVector3 unk30;
        f32 mInterFrame;
        f32 mInterCount;
        f32 mBlend;
        f32 mPrevFrame; // probably the frame before mFrame
        f32 mFrame;
        f32 mFrameMax;
        f32 mLoopFrame;
        f32 mSpeed;
        f32 unk60;
        char unk64[8];
        MtEaseCurve mInterCurve;
        MtQuaternion mPrevQuat;
        MtQuaternion mBaseQuat;
        char unk98[0x10];
        MtVector3 mPrevTrans;
        MtVector3 mBaseTrans;
        MtVector3 unkC8;
        u32 unkD8[4];
        char unkE8[0x10];
        const rMotionList::Sequence* mpSequence[4];
        u32 mSequence[4];
        u32 mPrevSequence[4];
        Unk128* unk128; // one for each joint
    };

    class Joint : public MtObject {
        MT_CLASS(Joint)
        static void operator delete[](void* p);
        static void* operator new[](size_t size, u32 align) throw();

        Joint();
        virtual ~Joint() {
            unk9C = 0;
        }
        virtual void vf10(MtPropertyList* list);

        void FUN_006432f4(Constraint* constraint); // sets mpConstraint and tells the model
        Joint* FUN_00643918();                     // the joint numbered mParent
        void FUN_00643948(u32 parent);             // sets mParent
        void setSymmetry(u32 symmetry);
        void setNo(u32 no);
        void setAttr(u32 attr);
        void setType(u32 type);
        void FUN_00643974(const MtVector3& scale);
        u32 getChildNum() const {
            return mChildNum;
        }
        void setWorld(const MtMatrix& m) { // the name is ours
            unk08 = m;
        }
        MtMatrix FUN_00719cbc() const; // the matrix of mQuat and mTrans
        u32 FUN_00719d9c() const {     // mParent
            return mParent;
        }
        u32 getSymmetry() const {
            return mSymmetry;
        }
        u32 getNo() const {
            return mNo;
        }
        u32 getAttr() const {
            return mAttr;
        }
        u32 getType() const {
            return mType;
        }

        u32 unk04;
        MtMatrix unk08; // the joint's world matrix
        MtVector3 mOffset;
        MtQuaternion mQuat;
        MtVector3 mScale;
        MtVector3 mTrans;
        Constraint* mpConstraint;
        f32 mLength;
        u32 mDepth;
        u32 mAttr : 8;
        u32 mParent : 8; // 255 for none
        u32 mType : 8;
        u32 mNo : 8;
        u32 mSymmetry : 8;
        u32 mChildNum : 8;
        u32 unk98_16 : 1;
        uModel* unk9C; // probably the model the joint belongs to
    };

    // What places a joint in place of its motion. Its factory makes nothing.
    class Constraint : public MtObject {
        MT_CLASS(Constraint)

        virtual void vf18(Joint* joint, uModel* model) = 0; // sets the joint's matrix
        virtual u32 vf1C() {                                // probably how many targets it has
            return 0;
        }
        virtual Joint* vf20(u32 no) { // the joint of target no
            return 0;
        }
        // Zero in every vtable in the image: removed.
        // The original has zero in the slots of vf24, vf28 and vf2C: nothing is known of their bodies.
        virtual void vf24();
        virtual void vf28();
        virtual void vf2C();
    };

    // The pose a joint had, which a motion that takes over is blended from.
    struct Unk0063d290 {
        s32 unk00; // the layer that blends from it, an index in mMotion; -1 for none
        MtQuaternion unk08;
        MtVector3 unk18; // as mTrans
        MtVector3 unk28; // as mScale
    };

    // A node of a graph of joints, each as deep as the nodes it leads to make it.
    class JointDAGNode : public MtObject {
        MT_CLASS(JointDAGNode)

        JointDAGNode() : mChildren(4, false), unk18(0), mDepth(0), mVisited(false) {
        }
        virtual ~JointDAGNode() {
            mChildren.release();
        }

        MtArray mChildren; // the nodes it leads to
        Joint* unk18;      // the joint it stands for
        u32 mDepth;
        bool mVisited;
    };

    uModel();
    virtual ~uModel();
    virtual void vf10(MtPropertyList* list);
    virtual void vf20();
    virtual void vf28();
    virtual const char* getName();
    virtual void vf44();
    virtual void vf48();
    virtual const MtMatrix& vf4C(s32 no) const;
    virtual void vf50(rModel* model);
    virtual void vf54();
    virtual void vf58(cDraw* context);
    virtual void vf5C(cDraw* context, rModel* model, nDraw::Resource** materials, const MtVector3& offset, u32 unk1,
                      u32 unk2);
    virtual void vf60(u32 flags); // probably moves the joints
    // Probably starts motion no on the first layer; false if there is no such motion.
    virtual bool vf64(u32 no, u32 attr, f32 interp, f32 frame, f32 speed);
    // The same on a layer, an index in mMotion.
    virtual bool vf68(u32 layer, u32 no, u32 attr, f32 interp, f32 frame, f32 speed);
    // The original has zero in the slot of vf6C: nothing is known of its body.
    virtual void vf6C();

    void FUN_0063b004();                       // probably moves the motions
    void FUN_0063ffa8();                       // the last thing vf44 does
    void FUN_00640304();                       // works out again which joints depend on which
    void FUN_0063c708(Joint* joint, u32 calc); // moves a joint as mMotionCalcFlag asks
    void FUN_006444f0(Joint* joint);           // works out a joint's matrix
    // What vf48 and vf60 end with. The name is ours.
    void putJointsMoved() {
        if (!isDrawOn()) {
            unkBF8 = 2;
        }
        if (mpModel) {
            mModelStatus |= 1;
        }
    }
    // The index in unk25C of the joint numbered no, 255 if the model has none.
    u8 getJointIndex(u32 no) const {
        return unk260[(u8)no];
    }
    u32 FUN_00719ba8() const { // mBlendNum
        return mBlendNum;
    }
    u32 FUN_00719bb0() const { // unk258
        return unk258;
    }
    u32 FUN_00719ca4() const { // mMotionCalcFlag
        return mMotionCalcFlag;
    }
    Motion* getMotion(s8 no) {
        return &mMotion[no];
    }
    // The values the sequence of that number has reached on a motion, and the sequence itself. The names are ours.
    u32 getSequenceValue(s8 motion, u32 no) {
        return getMotion(motion)->mSequence[no];
    }
    const rMotionList::Sequence* getSequence(s8 motion, u32 no) {
        return getMotion(motion)->mpSequence[no];
    }

    Joint& jointAt(u32 index) const { // the name is ours
        return unk25C[index];
    }
    Joint* getJoint(u32 no) const { // the name is ours
        u8 index = getJointIndex(no);
        if (index == 255) {
            return 0;
        }
        return &unk25C[index];
    }
    // Marks the joint and all those above it. Inline: it has no address, and the name is ours.
    void markWithParents(Joint* joint) {
        joint->unk98_16 = 1;
        while (joint->mParent != 255) {
            joint = FUN_006428b8(joint->mParent);
            joint->unk98_16 = 1;
        }
    }
    // Where target is one of this model's joints, marks it and those above it and makes node lead
    // to its node. The name is ours.
    void addTarget(JointDAGNode* node, Joint* target, const MtArray& nodes) {
        if (target && target->unk9C == this) {
            markWithParents(target);
            u8 index = getJointIndex(target->getNo());
            if (index != 255) {
                node->mChildren.push(nodes.mpArray[index]);
            }
        }
    }

    // Sets mChildNum of every joint. Inline: it has no address, and the name is ours.
    void countChildren() {
        u8 childNum[256];
        memset(childNum, 0, sizeof(childNum));
        for (s32 i = unk258 - 1; i >= 0; i--) {
            u32 parent = jointAt(i).mParent;
            if (parent != 255) {
                childNum[parent]++;
            }
        }
        for (u32 i = 0; i < unk258; i++) {
            jointAt(i).mChildNum = childNum[i];
        }
    }

    Unk0066def8 unk238[2];
    u32 unk258;    // how many joints there are
    Joint* unk25C; // the joints
    u8* unk260;    // the index in unk25C of each joint number, 255 for none
    u8* unk264;    // the joints' indices in the order in which they are worked out
    u32 mModelStatus;
    u32 mBlendNum; // how many of mMotion are played
    u32 mMotionCalcFlag;
    char unk274[4];
    Motion mMotion[8];
    u32 unkBF8;
    f32 mMotionBlurDist;
    f32 mMotionBlurLimite;
    u32* unkC04; // handles of the scene's, released when the model changes
    u32 unkC08;  // how many
    uModel* unkC0C;
    MtVector3 mNullTransScale;
    MtVector3 mDeltaPos;
    MtQuaternion mDeltaQuat;
    Unk0063d290* unkC40; // one for each joint
    rMotionList* mpMotionList[16];
    u32 unkC84;
    bool mShowJointNo;
    bool unkC89; // set by "Update Joint Dependency"
    bool mUpdateNormal;
    bool mParentJoint;
    f32 mMorphWeight[4]; // derived classes' members start at 0xc9c

    void FUN_0063b1fc(u32 num);                      // sets mBlendNum
    void FUN_0063b2f4(u32 num);                      // does nothing: the joints' resize
    void FUN_006447ac(Joint* joint, u32 no);         // does nothing: the joints' setter
    void FUN_0063d7a0();                             // works out the joints' depths and order
    void FUN_0063febc();                             // sorts unk264 by the joints' depths
    u32 FUN_0063f6cc();                              // how many motion lists there are
    void FUN_0063f6d4(u32 num);                      // does nothing: the motion lists' resize
    rMotionList* FUN_0063ff84(u32 bank);             // the motion list of a bank
    u32 FUN_00640ea0(JointDAGNode* node);            // the node's depth, working out those below it
    void FUN_00640f40();                             // "Update Joint Dependency"
    Joint* FUN_006428b8(u32 index);                  // one of unk25C
    const rMotionList::Motion* FUN_0063ce68(u32 no); // the motion of that number, or none
    void FUN_0063ceb4(rMotionList* list, u32 bank);  // probably sets the motion list of a bank
};

#endif
