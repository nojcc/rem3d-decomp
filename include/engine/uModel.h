#ifndef ENGINE_U_MODEL_H
#define ENGINE_U_MODEL_H

#include "engine/MtEaseCurve.h"
#include "engine/MtPropertyList.h"
#include "engine/MtMatrix.h"
#include "engine/MtQuaternion.h"
#include "engine/uBaseModel.h"

// A model in the world. Of its own members only the joints are declared so far.
class uModel : public uBaseModel {
    MT_CLASS(uModel)

    class Constraint : public MtObject {
        MT_CLASS(Constraint)
    };

    // Probably one motion being played on the model.
    class Motion : public MtObject {
        MT_CLASS(Motion)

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
        void* unk128;
    };

    class Joint : public MtObject {
        MT_CLASS(Joint)

        Joint();
        virtual ~Joint() {
            unk9C = 0;
        }
        virtual void vf10(MtPropertyList* list);

        Joint* FUN_00643918();         // the joint numbered mParent
        void FUN_00643948(u32 parent); // sets mParent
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

        char unk04[0x44];
        MtVector3 mOffset;
        MtQuaternion mQuat;
        MtVector3 mScale;
        MtVector3 mTrans;
        void* mpConstraint;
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

    virtual void vf60();
    // Probably starts a motion.
    virtual void vf64(u32 no, u32 mode, f32 interp, f32 frame, f32 speed);
    virtual void vf68();

    char unk238[0x25c - 0x238];
    Joint* unk25C; // the joints
    char unk260[0x27c - 0x260];
    u16 unk27C; // probably the number of the motion
    char unk27E[0xca0 - 0x27e];
};

#endif
