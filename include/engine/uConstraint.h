#ifndef ENGINE_U_CONSTRAINT_H
#define ENGINE_U_CONSTRAINT_H

#include "engine/cUnit.h"
#include "engine/uModel.h"

class cResource;

// Makes a joint follow something else. The constraints on one joint form a list, in the order of mPri.
class uConstraint : public cUnit {
    MT_CLASS(uConstraint)

    // The list's head, as the joint sees it.
    class cConstraint : public uModel::Constraint {
        MT_CLASS(cConstraint)

        virtual void vf10(MtPropertyList* list);
        virtual void vf18(uModel::Joint* joint, uModel* model);
        virtual u32 vf1C();
        virtual uModel::Joint* vf20(u32 no);

        uConstraint* mpParent;
    };

    uConstraint() {
        FUN_001d419c();
    }
    virtual ~uConstraint() {
    }

    virtual void vf10(MtPropertyList* list);
    virtual void vf18();
    virtual void vf20();
    virtual void vf3C();
    // The original has zero in the slots of vf40, vf44, vf74 and vf78: nothing is known of their bodies.
    virtual void vf40();
    virtual void vf44();
    virtual u32 vf48();                  // probably how many targets it has
    virtual uModel::Joint* vf4C(u32 no); // probably the joint of target no
    virtual void vf50(u32 value);        // sets mPri
    virtual void vf54(uModel::Joint* joint, uModel* model) = 0;
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60(cResource* res); // takes mPri and mID from a constraint resource
    virtual cResource* vf64() = 0;
    virtual uModel* vf68();           // the getter of the mpModel property
    virtual void vf6C(uModel* model); // its setter
    virtual void vf70(uModel* model);
    virtual void vf74();
    virtual void vf78();

    u32 FUN_006bebac() const { // "Pri"
        return mPri;
    }
    void FUN_001d419c();
    // Takes the constraint off its joint; false if it was on none.
    bool FUN_001d4bb4();
    // Puts the constraint on the joint's list.
    bool FUN_001d4498(uModel::Joint* joint);
    // The same for joint no of model; false if the model has no such joint.
    bool FUN_001d442c(uModel* model, u32 no);
    void FUN_001d5c9c(f32 blend, f32 speed);
    void FUN_001d5ce0(); // sorts the joint's list by mPri
    // Probably the matrix that joint no of model hangs from; the identity without a model.
    MtMatrix FUN_001d5594(uModel* model, s32 no);

    // The matrix at pos with x as its x axis and z as near its z axis as that allows; only the position is set when
    // x and z are parallel.
    static void FUN_001d4d8c(MtMatrix& m, const MtVector3& x, const MtVector3& z, const MtVector4& pos);
    // The same from the x axis and one near the y axis.
    static void FUN_001d4c4c(MtMatrix& m, const MtVector3& x, const MtVector3& y, const MtVector4& pos);

    cConstraint mConstraint;
    uConstraint* mpPrevCns;
    uConstraint* mpNextCns;
    uModel::Joint* mpParentJnt;
    f32 mBlendWeight; // moves towards mBlend
    u32 mID;
    s32 unk4C; // the place in the joint's list, -1 when on none
    u32 mPri;
    uModel* mpModel;
    f32 mBlendSpeed;
    f32 mBlend;
    f32 unk60;  // probably the time step
    bool unk64; // probably ignores unk60
    bool mEnable;
};

#endif
