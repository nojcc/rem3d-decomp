#ifndef ENGINE_U_CNS_IK_H
#define ENGINE_U_CNS_IK_H

#include "engine/MtMatrix.h"
#include "engine/Unk0017b300.h"
#include "engine/MtVector.h"
#include "engine/cResource.h"
#include "engine/rCnsIK.h"
#include "engine/sCollision.h"
#include "engine/uConstraint.h"

class cDraw;

// Inverse kinematics over a chain of up to four joints.
class uCnsIK : public uConstraint {
    MT_CLASS(uCnsIK)

    class JointInfo;

    // The constraint a joint of the chain keeps for its effector. The names of the members that no property gives are
    // ours.
    class uCnsJoint : public uConstraint {
        MT_CLASS(uCnsJoint)

        uCnsJoint() {
            mIsEffector = false;
            mpJointInfo = 0;
        }
        virtual void vf10(MtPropertyList* list);
        virtual void vf54(uModel::Joint* joint, uModel* model);
        virtual void vf58() {
        }
        virtual void vf5C() {
        }
        // The original has zero in the slots of vf60 and vf64: nothing is known of their bodies.
        virtual void vf60(cResource* res);
        virtual cResource* vf64();

        uCnsIK* unk68; // the owner of the joint
        JointInfo* mpJointInfo;
        bool mIsEffector;
    };

    class JointInfo : public MtObject {
        MT_CLASS(JointInfo)

        JointInfo();
        virtual void vf10(MtPropertyList* list);
        s32 FUN_0071990c() const { // "mJntNo"
            return mJntNo;
        }
        bool FUN_00634dbc(s32 no);        // sets it
        uModel::Joint* getJoint() const { // of mpJoint; the name is ours
            return static_cast<uModel::Joint*>(mpJoint);
        }

        MtMatrix unk08;
        MtMatrix unk48;
        MtMatrix unk88;
        MtMatrix unkC8;
        MtMatrix unk108;
        MtMatrix unk148;
        MtVector3 unk188; // probably the scale of the joint's matrix
        f32 unk198;
        f32 mOffset;
        f32 mScaleOffset;
        s32 mJntNo;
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
        bool mReverse;
    };

    uCnsIK();
    virtual ~uCnsIK() {
        releaseResource(mpCnsIKRes);
    }

    virtual void vf10(MtPropertyList* list);
    virtual void vf2C(cDraw* context);
    virtual const char* getName();
    virtual u32 vf48();
    virtual uModel::Joint* vf4C(u32 no);
    virtual void vf50(u32 value);
    virtual void vf54(uModel::Joint* joint, uModel* model);
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60(cResource* res);
    virtual cResource* vf64();
    virtual void vf6C(uModel* model);
    // Holds m, the matrix of a joint, within the limits about parent: offset, which it is to reach along its x axis,
    // within the pitch and the distance limits, and its x axis within the rotation limits. pos is moved to the joint's
    // end; up gives the z axis. True when the rotation had to be held.
    virtual bool vf7C(MtMatrix& m, MtVector3& offset, MtVector3& pos, const MtVector3& up, MtVector3* axis,
                      const MtMatrix& parent, f32 pitchMin, f32 pitchMax, f32 rotMin, f32 rotMax, f32 distMin,
                      f32 distMax);
    // The rotation limits, in degrees about parent's z axis. axis, unless 0, keeps the limit nearer to the x axis of
    // m, so that the same one is taken again. True when m was turned.
    virtual bool vf80(MtMatrix& m, const MtMatrix& parent, MtVector3* axis, f32 rotMin, f32 rotMax);
    // Probably puts pos, the effector's, on the ground under it: 0 when there is none near enough, 1 when pos
    // was moved onto it, 2 when the effector stays above it.
    virtual u32 vf84(MtVector3& pos, sCollision::TriangleInfo& info);
    virtual void vf88(MtPropertyList* list); // adds the collision parameters
    // The original has zero in the slot of vf8C: nothing is known of its body.
    virtual void vf8C();

    // Takes the first num joints of info from model: their matrices, in the chain's axes too, and lengths. dir and
    // up choose the axes, as the properties of these names number them. False when a joint is missing or has no
    // length.
    bool FUN_006302c0(uModel* model, JointInfo* info, s32 num, u32 dir, u32 up);

    // Works out each joint of info from the one before it, the first from its joint's parent on model: unk88 as the
    // product of unk148 and unk48, and unkC8 as that taken into the one before.
    void FUN_00631698(uModel* model, JointInfo* info, s32 num);
    // Probably bend the chain's three or four joints so that the last reaches offset from the first.
    void FUN_0062c368(JointInfo* info0, JointInfo* info1, JointInfo* info2, const MtVector3& offset,
                      const MtMatrix& rot, const MtMatrix& parent);
    void FUN_0062ce5c(JointInfo* info0, JointInfo* info1, JointInfo* info2, JointInfo* info3, const MtVector3& offset,
                      const MtMatrix& rot, const MtMatrix& parent);

    // The accessors of the properties of these names.
    JointInfo* FUN_0062ea28(u32 index); // "mJointInfo"
    // Probably the cosine of the angle opposite side a in a triangle with sides a, b and c.
    static f32 FUN_0062ea3c(f32 a, f32 b, f32 c);
    u32 FUN_006324bc();
    void FUN_00634da4(JointInfo* info, u32 index);
    void FUN_006324c4(u32 num);
    u32 FUN_006352f4();      // "IK Status"
    MtMatrix FUN_00630184(); // "mEffectorRot"
    void FUN_00630234(const MtMatrix& m);
    uModel* FUN_006327d8(); // "mpEffectorTargetModel"
    void FUN_006327e0(uModel* model);
    uModel* FUN_0071985c() const; // "mpUpVectorTargetModel"
    void FUN_006327f0(uModel* model);
    u32 FUN_00719864() const; // "mEffectorTargetJointNo"
    void FUN_00632800(u32 no);
    u32 FUN_0071986c() const; // "mUpVectorTargetJointNo"
    void FUN_00632808(u32 no);

    // How many joints are in use, counted from the first.
    u32 count() const {
        u32 num = 0;
        for (u32 i = 0; i < 4; i++) {
            if (mJointInfo[i].mJntNo != -1) {
                num++;
            } else {
                break;
            }
        }
        return num;
    }
    // Counts them and takes the last for the effector. The name is ours.
    void countJoints() {
        u32 num = count();
        mJointNum = num;
        if (num) {
            mEffNo = num - 1;
        }
    }

    MtMatrix unk68; // the effector's rotation
    MtVector3 unkA8;
    rCnsIK* mpCnsIKRes;
    u32 unkBC;     // "IK Status"
    s32 mJointNum; // the number of joints in use, from the first
    s32 mEffNo;    // the last of them
    u32 unkC8;
    sCollision::TriangleInfo unkD0;
    bool unk168; // what vf7C last returned
    u8 unk168Pad[3];
    u8 unk16C; // "Dir"
    u8 unk170Pad[3];
    u8 unk170; // "Up"
    u8 unk174Pad[3];
    s32 mFitUp;
    s32 mFitDir;
    u32 unk17C;
    JointInfo mJointInfo[4];
    bool mEffectorLimitEnable;
    f32 mEffPitchMin;
    f32 mEffPitchMax;
    f32 mEffDistMin;
    f32 mEffDistMax;
    f32 mEffRotMin;
    f32 mEffRotMax;
    bool mJointLimitEnable;
    bool mCollisionEnable;
    f32 mHeelOffset;
    f32 mHeelHeight;
    bool unkAE8; // "Fit Heel"
    bool unkAE9; // "Ground Distance Adapt"
    f32 unkAEC;  // "Check Upper"
    f32 unkAF0;  // "Check Lower"
    u32 unkAF4;
    MtVector3 unkAF8; // "Ground Normal"
    f32 mGroundDistance;
    f32 unkB0C; // "Ground Level"
    u32 unkB10[2];
    u8 unkB18; // "Effector Limit Mode"
    u8 unkB18Pad[3];
    u8 unkB1C; // "Joint Limit Mode"
    u8 unkB1CPad[3];
    u8 unkB20; // "Collision Mode"
    u8 unkB20Pad[3];
    u8 unkB24; // "Effector Behavior"
    u8 unkB24Pad[3];
    s32 unkB28;       // "Limit Coordinate"
    MtVector3 unkB30; // "Limit Coordinate Offset"
    u32 mEffectorControl;
    u32 unkB44;
    MtMatrix mOffsetMat;
    MtVector3 mTransScale;
    MtVector3 mCenterPosOffset;
    s32 mCenterRefJntNo;
    u32 unkBAC;
    Unk0017b300 unkBB0; // the "SCollision Param" group
    f32 unkC78;
    f32 unkC7C;
    f32 unkC80;
    f32 unkC84;
    f32 unkC88;
    bool unkC8C;
    MtVector3 mEffectorPos;
    MtVector3 mUpVectorPos;
    uModel* unkCB0; // "mpEffectorTargetModel"
    u32 unkCB4;     // "mEffectorTargetJointNo"
    uModel* unkCB8; // "mpUpVectorTargetModel"
    u32 unkCBC;     // "mUpVectorTargetJointNo"
    f32 unkCC0;     // probably the height of the ground last found
    bool unkCC4;    // "Manipulate EffectorPos"
    bool unkCC5;    // "Manipulate EffectorRot"
    bool unkCC6;    // "Manipulate Up Vector"
    bool mEffectorTargetModelEnable;
    bool mUpVectorTargetModelEnable;
    bool mUseScale;
};

#endif
