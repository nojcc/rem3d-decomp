#ifndef ENGINE_U_CAMERA_H
#define ENGINE_U_CAMERA_H

#include "engine/MtMatrix.h"
#include "engine/MtVector.h"
#include "engine/cUnit.h"

class uCamera : public cUnit {
    MT_CLASS(uCamera)

    uCamera();
    virtual ~uCamera() {
    }
    virtual void vf10(MtPropertyList* list);
    virtual void vf20();
    virtual MtMatrix vf40() = 0; // probably the view matrix; uMotionCamera overrides these two
    virtual MtMatrix vf44() = 0; // probably the projection matrix

    // These getters have no address in the executable; their names are ours.
    f32 getFarPlane() const {
        return mFarPlane;
    }
    f32 getNearPlane() const {
        return mNearPlane;
    }
    f32 getAspect() const {
        return mAspect;
    }
    f32 getFov() const {
        return mFov;
    }
    const MtVector3& getCameraPos() const {
        return mCameraPos;
    }
    const MtVector3& getCameraUp() const {
        return mCameraUp;
    }
    const MtVector3& getTargetPos() const {
        return mTargetPos;
    }

    f32 mFarPlane;
    f32 mNearPlane;
    f32 mAspect;
    f32 mFov; // in degrees
    MtVector3 mCameraPos;
    MtVector3 mCameraUp;
    MtVector3 mTargetPos;
    char unk70[0x60];
};

class uOrthoCamera : public uCamera {
    MT_CLASS(uOrthoCamera)

    virtual ~uOrthoCamera();
    virtual void vf10(MtPropertyList* list);
    virtual void vf20();
    virtual MtMatrix vf40();
    virtual MtMatrix vf44();

    char unkD0[8];
};

#endif
