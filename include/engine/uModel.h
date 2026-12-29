#ifndef ENGINE_U_MODEL_H
#define ENGINE_U_MODEL_H

#include "engine/MtEaseCurve.h"
#include "engine/MtPropertyList.h"
#include "engine/MtMatrix.h"
#include "engine/MtQuaternion.h"
#include "engine/uBaseModel.h"

class rMotionList;

// A model in the world. Of its own members only the joints are declared so far.
class uModel : public uBaseModel {
    MT_CLASS(uModel)

    class Joint;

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
        virtual void vf24() {
        }
        virtual void vf28() {
        }
        virtual void vf2C() {
        }
    };

    // Probably one motion being played on the model.
    class Motion : public MtObject {
        MT_CLASS(Motion)

        // What the motion keeps for each joint; only what is read is declared. The name is ours.
        struct Unk128 {
            char unk00[0x30];
            u32 unk30;
        };

        // Probably what a sequence says for a number of frames.
        struct SequenceKey {
            u32 value;
            s32 frames;
        };
        struct Sequence {
            char unk00[0x40];
            s32 mKeyNum;
            SequenceKey* mpKey;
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
        const Sequence* mpSequence[4];
        u32 mSequence[4];
        u32 mPrevSequence[4];
        Unk128* unk128; // one for each joint
    };

    class Joint : public MtObject {
        MT_CLASS(Joint)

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
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    // Probably starts a motion.
    virtual void vf64(u32 no, u32 mode, f32 interp, f32 frame, f32 speed);
    virtual void vf68();
    virtual void vf6C() {
    } // removed from every vtable in the image

    void FUN_0063b004(); // probably moves the motions
    // The index in unk25C of the joint numbered no, 255 if the model has none.
    u8 getJointIndex(u32 no) const {
        return unk260[(u8)no];
    }
    Motion* getMotion(s8 no) {
        return &mMotion[no];
    }

    Joint* getJoint(u32 no) const { // the name is ours
        Joint* joint = 0;
        u8 index = unk260[no & 0xff];
        if (index != 255) {
            joint = &unk25C[index];
        }
        return joint;
    }

    char unk238[0x258 - 0x238];
    u32 unk258;    // how many joints there are
    Joint* unk25C; // the joints
    u8* unk260;    // the index in unk25C of each joint number, 255 for none
    char unk264[0x278 - 0x264];
    Motion mMotion[8];
    char unkBF8[0xc10 - 0xbf8];
    MtVector3 unkC10; // probably the scale of the movement
    char unkC20[0xc44 - 0xc20];
    rMotionList* unkC44[3];     // probably the motion lists by bank
    char unkC50[0xc9c - 0xc50]; // derived classes' members start at 0xc9c

    void FUN_0063ceb4(rMotionList* list, u32 bank); // probably sets the motion list of a bank
};

#endif
