#ifndef ENGINE_U_EFFECT_EMITTER_H
#define ENGINE_U_EFFECT_EMITTER_H

#include "engine/MtQuaternion.h"
#include "engine/MtVector.h"
#include "engine/cUnit.h"

class rEffectList;
class uEffect;

// A unit that starts the effects of a list, again and again if set to. The members' names are the
// property labels; mGroup and mMaterial put m in front of theirs.
class uEffectEmitter : public cUnit {
    MT_CLASS(uEffectEmitter)

    uEffectEmitter();
    virtual ~uEffectEmitter();
    virtual void vf10(MtPropertyList* list);
    virtual void vf18();
    virtual void vf20(); // not written yet
    virtual void vf3C();

    u32 getEndType() const {
        return mEndType;
    }
    void setEndType(u32 type) {
        mEndType = type;
    }
    u32 getAxisType() const {
        return mAxisType;
    }
    void setAxisType(u32 type) {
        mAxisType = type;
    }
    u32 getRelationType() const {
        return mRelationType;
    }
    void setRelationType(u32 type);
    u32 getOrder() const {
        return mOrder;
    }
    void setOrder(u32 order);
    u32 getLifeFrame() const {
        return mLifeFrame;
    }
    void setLifeFrame(u32 frame) {
        mLifeFrame = frame;
    }
    u32 getLoopFrame() const {
        return mLoopFrame;
    }
    void setLoopFrame(u32 frame) {
        mLoopFrame = frame;
    }
    u32 getWaitFrame() const {
        return mWaitFrame;
    }
    void setWaitFrame(u32 frame) {
        mWaitFrame = frame;
    }
    u32 getChildLifeFrame() const {
        return mChildLifeFrame;
    }
    void setChildLifeFrame(u32 frame);
    u32 getChildLoopFrame() const {
        return mChildLoopFrame;
    }
    void setChildLoopFrame(u32 frame);
    u32 getChildWaitFrame() const {
        return mChildWaitFrame;
    }
    void setChildWaitFrame(u32 frame);
    u32 getEffectDrawMode() const {
        return mEffectDrawMode;
    }
    void setEffectDrawMode(u32 mode);
    u32 getEffectMoveLine() const {
        return mEffectMoveLine;
    }
    void setEffectMoveLine(u32 line);
    u32 getCameraConstType() const {
        return mCameraConstType;
    }
    void setCameraConstType(u32 type);
    u32 getParentConstType() const {
        return mParentConstType;
    }
    void setParentConstType(u32 type);
    u32 getKillNo() const {
        return mKillNo;
    }
    void setKillNo(u32 no);

    MtVector3 getAngle() const;            // not written yet
    void setAngle(const MtVector3& angle); // not written yet

    rEffectList* getEffectList() {
        return mpEffectList;
    }
    void setEffectList(rEffectList* list);

    // The Group and Material properties, 32 flags each.
    u32 FUN_006c5b44() const { // how many
        return 32;
    }
    bool FUN_006c5b4c(u32 no) const {
        return (mGroup & (1 << (no & 31))) != 0;
    }
    bool FUN_006c5bc4(u32 no) const {
        return (mMaterial & (1 << (no & 31))) != 0;
    }
    void FUN_00236b20(bool on, u32 no);
    void FUN_002377c4(bool on, u32 no);
    void FUN_002356e4() { // the number of flags cannot be set
    }

    // Lets go of the running effect, ending it as mEndType says.
    void FUN_002383b4();
    // Ends the running effect's unit and lets go of it. The inline functions here have no address: their
    // names are ours.
    void killEffect();
    bool mEmitFlag;
    bool mEventMode;
    bool mSyncUpdateMode;
    bool mTimerControlMode;
    bool mUGInvalidMode;
    bool mEffectTrans;
    bool mChainResetFlag;
    bool mShowMatrix;
    u32 mControlFlag;
    u32 mKillNo : 16;
    u32 mEffectMoveLine : 16;
    rEffectList* mpEffectList;
    u32 mGroup;
    u32 mMaterial;
    MtObject* mpParent;
    MtObject* mpCamera;
    u32 mParentConstType : 8;
    u32 mCameraConstType : 8;
    u32 mEffectDrawMode : 8;
    uEffect* unk58; // the running effect
    f32 mShowSize;
    s32 mParentNo;
    u32 mOrder : 8;
    u32 mAxisType : 8;
    u32 mRelationType : 8;
    u32 mEndType : 8;
    u32 mLoopFrame : 16;
    u32 mLifeFrame : 16;
    u32 mWaitFrame : 16;
    u32 mChildLoopFrame : 16;
    u32 mChildLifeFrame : 16;
    u32 mChildWaitFrame : 16;
    f32 mPlaySpeed;
    u32 mTimer;
    f32 mParticleScale;
    MtVector3 mParticle3DScale;
    MtVector3 mGeneratorScale;
    MtVector3 mPos;
    MtVector3 mOfs;
    MtQuaternion mQuat;
    MtVector3 mDir;
};

#endif
