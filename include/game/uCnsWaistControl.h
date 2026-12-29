#ifndef GAME_U_CNS_WAIST_CONTROL_H
#define GAME_U_CNS_WAIST_CONTROL_H

#include "engine/MtArray.h"
#include "engine/MtVector.h"
#include "engine/cScopedResource.h"
#include "engine/uConstraint.h"
#include "game/rCnsWaistControl.h"

class cDraw;

namespace mercs {

// What one constraint of the waist control is made from. The name is ours.
struct Unk0055ca64 {
    u32 unk00;      // the ID of the constraint's class
    s32 unk04;      // mJointNo
    f32 unk08;      // "+Rotate"
    f32 unk0C;      // "-Rotate"
    MtFloat3 unk10; // "+Offset"
    MtFloat3 unk1C; // "-Offset"
};

class uCnsBase;

// Passes its own state on to the constraints it owns.
class uCnsWaistControl : public uConstraint {
    MT_CLASS(uCnsWaistControl)

    uCnsWaistControl();
    virtual ~uCnsWaistControl();
    virtual void vf10(MtPropertyList* list);
    virtual void vf18();
    virtual void vf20();
    virtual void vf2C(cDraw* context);
    virtual void vf3C();
    virtual void vf54(uModel::Joint* joint, uModel* model);
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60(cResource* res) {
    } // removed from the vtable in the image
    virtual cResource* vf64();
    virtual void vf6C(uModel* model);

    // The accessors of the properties "mBlend" and "mBlendSpeed".
    f32 FUN_00700464() const;
    f32 FUN_0070046c() const;
    void FUN_00510fdc(f32 blend);
    void FUN_005113b4(f32 speed);
    void FUN_00511424(f32 weight);

    uCnsBase* FUN_0051104c(s32 jointNo); // the constraint of the joint
    // How far the constraint of the joint turns it about X.
    f32 FUN_00511984(s32 jointNo);
    void FUN_005117d4(f32 blend, f32 speed);
    void FUN_00510db8(rCnsWaistControl* res); // makes the constraints of the resource

    MtArray mConstraints;
    f32 mRotateX;
    bool unk80; // probably set while the constraints are on their joints
    cScopedResource<rCnsWaistControl> mResource;
};

// A constraint which follows the X rotation that its owner gives it.
class uCnsBase : public uConstraint {
    MT_CLASS(uCnsBase)

    uCnsBase() : mJointNo(-1), mParentRotateX(0.0f) {
    }
    virtual void vf10(MtPropertyList* list);
    virtual void vf2C(cDraw* context);
    virtual cResource* vf64() {
        return 0;
    } // removed from the vtable in the image
    virtual void vf74() {
    } // removed from the vtable in the image
    virtual void vf78() {
    } // removed from the vtable in the image
    virtual void vf7C(const Unk0055ca64& param) {
    } // removed from the vtable in the image

    void FUN_0055ca80(f32 blend);  // sets mBlend
    void FUN_0055cbd0(f32 rotate); // sets mParentRotateX
    void FUN_0055cbd8(f32 speed);  // sets mBlendSpeed
    void FUN_0055cbe0(f32 weight); // sets mBlendWeight

    s32 mJointNo;
    f32 mParentRotateX;
};

class uCnsRotateBase : public uCnsBase {
    MT_CLASS(uCnsRotateBase)

    uCnsRotateBase() : unk70(0.0f), unk74(0.0f) {
    }
    virtual void vf10(MtPropertyList* list);
    virtual void vf18();
    virtual void vf20();
    virtual void vf3C();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf7C(const Unk0055ca64& param);

    f32 unk70; // "+Rotate"
    f32 unk74; // "-Rotate"
};

class uCnsRotate : public uCnsRotateBase {
    MT_CLASS(uCnsRotate)

    virtual void vf54(uModel::Joint* joint, uModel* model); // not written yet
};

class uCnsRotateY : public uCnsRotateBase {
    MT_CLASS(uCnsRotateY)

    virtual void vf54(uModel::Joint* joint, uModel* model); // not written yet
};

class uCnsRotateZ : public uCnsRotateBase {
    MT_CLASS(uCnsRotateZ)

    virtual void vf54(uModel::Joint* joint, uModel* model); // not written yet
};

class uCnsOffset : public uCnsBase {
    MT_CLASS(uCnsOffset)

    uCnsOffset() : unk70(0.0f), unk74(0.0f) {
        unk78 = DAT_008edab0;
        unk88 = DAT_008edab0;
    }
    virtual void vf10(MtPropertyList* list);
    virtual void vf18();
    virtual void vf20();
    virtual void vf3C();
    virtual void vf54(uModel::Joint* joint, uModel* model);
    virtual void vf58();
    virtual void vf5C();
    virtual void vf7C(const Unk0055ca64& param);

    f32 unk70;       // "+Rotate"
    f32 unk74;       // "-Rotate"
    MtVector3 unk78; // "+Offset"
    MtVector3 unk88; // "-Offset"
};

} // namespace mercs

#endif
