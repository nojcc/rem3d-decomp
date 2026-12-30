#ifndef ENGINE_U_SCROLL_COLLISION_SBC_H
#define ENGINE_U_SCROLL_COLLISION_SBC_H

#include "engine/MtMatrix.h"
#include "engine/MtPropertyList.h"
#include "engine/MtQuaternion.h"
#include "engine/MtVector.h"
#include "engine/rCollision.h"
#include "engine/uModel.h"
#include "engine/uScrollCollision.h"

// Puts a mesh into the scene's collision and keeps it where a model or one of its joints is. The members that are
// declared as properties have the engine's names; the others are named after their offsets.
class uScrollCollisionSbc : public uScrollCollision {
    MT_CLASS(uScrollCollisionSbc)

    uScrollCollisionSbc();
    virtual ~uScrollCollisionSbc();
    virtual void vf10(MtPropertyList* list);
    virtual void vf18();
    virtual void vf20(); // moves the mesh with the owner
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C(cDraw* context);

    // The functions of the properties are named by their addresses.
    u32 FUN_002fb1d4();                      // "SbcType"
    void FUN_002fb1ec(u32 type);             // its setter
    void FUN_002fb208(uModel* owner);        // "Owner"
    void FUN_002fb324(bool enable);          // "ConnectEnable": does nothing
    MtVector3 FUN_002fb328();                // where the owner or its joint is, moved by the offset
    void FUN_002fb558();                     // lets the owner go
    uModel* FUN_002fc1c4();                  // "Owner"
    uModel::Joint* FUN_002fc1cc();           // the joint it is connected to, or 0
    u32 FUN_002fc244();                      // "SbcGroup"
    void FUN_002fc25c(u32 group);            // its setter
    rCollision* FUN_002fc274();              // "Resource(rCollision)"
    void FUN_002fc27c(bool use);             // "UseJointWorldMatrix"
    void FUN_002fc284();                     // probably moves the mesh by position and rotation
    void FUN_002fc708(rCollision* resource); // "Resource(rCollision)"
    bool FUN_002fc830();                     // "ConnectEnable"
    void FUN_002fc838();                     // "Connect OFF"
    void FUN_002fcd14();                     // probably moves the mesh by the joint's matrix
    void FUN_002fd324(u32 no);               // connects it to the joint numbered no
    void FUN_002fd344(u32 handle);           // takes an sbc that is another's
    void FUN_002fd3a4();                     // "Connect ON"
    bool FUN_002fd3c4();                     // "UseJointNo(Flag)"
    bool FUN_002fd3cc();                     // "UseJointIndex(Flag)"
    void FUN_002fd3d4(bool use);             // "UseJointNo(Flag)"
    void FUN_002fd410(bool use);             // "UseJointIndex(Flag)"
    bool FUN_006d34c8() const;               // "UseJointWorldMatrix"

    // Connects it to nothing. The name is ours.
    void disconnect() {
        mConnectModelJoint = false;
        mConnectModelJointIndex = false;
        mJointIndex = 0;
        mUseJointNoFlag = false;
        mUseJointNo = 0;
    }
    // Gives up the sbc and the mesh. The name is ours.
    void release();

    uModel* mpOwner;
    rCollision* mpResource;
    u32 mSbcHandle; // the index of its sbc in sCollision, -1 for none
    char unk3C[4];
    MtVector3 mOffset;
    MtVector3 mPos; // where it was at the last step
    MtQuaternion mQt;
    MtMatrix mWMat;
    bool unkB0; // whether the sbc is another's
    bool unkB1; // set once it has had an owner
    bool mMove;
    bool unkB3;
    bool unkB4;
    bool unkB5;
    bool mConnectModelJoint;
    bool mConnectModelJointIndex;
    u32 mJointIndex;
    u32 mUseJointNo;
    bool mUseJointNoFlag;
    u32 mOffsetMode;
    bool mUseJointWorldMatrix;
    bool mEraseWorldMatrixScale;
    u32 mLimitMode;
    u32 mTargetPartsIndex;
    u32 mTargetPartsID;
};

#endif
