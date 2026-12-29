#ifndef GAME_C_CAMERA_BASE_H
#define GAME_C_CAMERA_BASE_H

#include "engine/MtMatrix.h"
#include "engine/MtObject.h"

namespace mercs {

class rCameraBase;
class uCameraManage;

// Probably a camera: a position, a target and an up direction, and a matrix it follows.
class cCameraBase : public MtObject {
    MT_CLASS(cCameraBase)

    cCameraBase();
    cCameraBase(s32 cameraID, uCameraManage* manage);
    virtual ~cCameraBase();
    virtual void vf10(MtPropertyList* list);
    virtual void vf18() {
    }
    virtual void vf1C() {
    }
    virtual void vf20() {
    }
    virtual void vf24() {
    }
    virtual void vf28(); // takes unk50 from the unit at unk48->mpParent
    virtual bool vf2C(f32 time) {
        return false;
    }
    virtual void vf30() {
    }
    virtual void vf34() {
    }
    virtual rCameraBase* vf38() = 0;
    virtual void vf3C(s32 cameraNo);
    virtual s32 vf40() const;
    virtual MtObject* vf44();
    // The original has zero in the slot of vf48: nothing is known of its body.
    virtual void vf48();
    virtual void vf4C(MtMatrix* out); // the view matrix
    virtual void vf50(MtMatrix* out); // the projection matrix

    // The accessors of the property mCameraNo.
    s32 FUN_00711f24() const {
        return vf40();
    }
    void FUN_005b5bc0(s32 cameraNo);

    static rCameraBase* FUN_005b5bb8(); // null
    // Probably the up direction of a camera at from looking at to, rolled by angle, in radians.
    static bool FUN_005b5480(const MtVector3& from, const MtVector3& to, MtVector3& up, f32 angle);
    // Probably the roll of up about the line from from to to.
    static f32 FUN_005b5da0(const MtVector3& from, const MtVector3& to, const MtVector3& up);

    s32 mCameraID;
    f32 mFarPlane;
    f32 mNearPlane;
    f32 mFov; // in degrees
    MtVector3 mCameraPos;
    MtVector3 mCameraUp;
    MtVector3 mTargetPos;
    uCameraManage* unk48;
    MtMatrix unk50;
    s32 unk90; // Probably the camera number
    s32 unk94;
    f32 mDepthRange;
    f32 mDepthLevel;
    f32 mDepthBias;
};

} // namespace mercs

#endif
