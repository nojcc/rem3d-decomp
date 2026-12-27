#ifndef ENGINE_U_CNS_IK_H
#define ENGINE_U_CNS_IK_H

#include "engine/MtMatrix.h"
#include "engine/uConstraint.h"

// Inverse kinematics over a chain of up to four joints.
class uCnsIK : public uConstraint {
    MT_CLASS(uCnsIK)

    class JointInfo;

    // The constraint a joint of the chain keeps for its effector.
    class uCnsJoint : public uConstraint {
        MT_CLASS(uCnsJoint)

        uCnsJoint() {
            mIsEffector = false;
            mpJointInfo = 0;
        }
        virtual void vf10(MtPropertyList* list);
        virtual void vf54();
        virtual void vf58() {
        }
        virtual void vf5C() {
        }
        virtual void vf60() {
        } // removed from the vtable in the image
        virtual void vf64() {
        } // removed from the vtable in the image

        u32 unk68;
        JointInfo* mpJointInfo;
        bool mIsEffector;
    };

    class JointInfo : public MtObject {
        MT_CLASS(JointInfo)

        JointInfo();
        virtual void vf10(MtPropertyList* list);
        s32 FUN_0071990c() const { // "mJtNo"
            return mJtNo;
        }
        bool FUN_00634dbc(s32 no); // sets it

        MtMatrix unk08;
        MtMatrix unk48;
        MtMatrix unk88;
        MtMatrix unkC8;
        MtMatrix unk108;
        MtMatrix unk148;
        u32 unk188[3];
        f32 unk194;
        f32 unk198;
        f32 mOffset;
        f32 mScaleOffset;
        s32 mJtNo;
        uCnsJoint mCnsJoint;
        MtObject* mpJoint;
        uCnsIK* mpOwner;
        u32 unk224;
        MtFloat3 unk228;
        f32 unk234;
        u32 unk238;
        f32 mLen;
        bool unk240;
        bool unk241;
        f32 mRotMin;
        f32 mRotMax;
        bool mRreverse;
    };

    uCnsIK();

    // How many joints are in use, counted from the first.
    u32 count() const {
        u32 num = 0;
        for (u32 i = 0; i < 4; i++) {
            if (mJointInfo[i].mJtNo == -1) {
                break;
            }
            num++;
        }
        return num;
    }

    char unk68[0x58];
    u32 unkC0; // the number of joints in use, from the first
    u32 unkC4;
    char unkC8[0xb8];
    JointInfo mJointInfo[4];
    char unkAC0[0x210];
};

#endif
