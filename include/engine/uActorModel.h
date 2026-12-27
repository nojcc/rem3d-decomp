#ifndef ENGINE_U_ACTOR_MODEL_H
#define ENGINE_U_ACTOR_MODEL_H

#include "engine/uModel.h"

class rMontage;

// A model with joints that can follow those of its parent, and a montage.
class uActorModel : public uModel {
    MT_CLASS(uActorModel)

    // Places a joint at a joint of the model's parent.
    class Constraint : public uModel::Constraint {
        MT_CLASS(Constraint)

        Constraint() : mParentJntNo(255), mJntNo(255) {
        }
        virtual ~Constraint() {
        }
        virtual void vf10(MtPropertyList* list);
        virtual void vf18(uModel::Joint* joint, uModel* model);

        // The accessors of the property mJntNo. Their names are not known: the getter is not const, and both
        // sort before the MyDTI destructor that follows them in the image.
        u32 FUN_001d0508() {
            return mJntNo;
        }
        void FUN_001d0510(u32 no); // moves the constraint from joint mJntNo to joint no

        uModel* mpModel; // the actor model, which stores itself here
        u32 mParentJntNo;
        u32 mJntNo;
    };

    uActorModel();
    virtual ~uActorModel();
    virtual void vf10(MtPropertyList* list);
    virtual void vf20(); // probably the move: the model's, at the offset position and angles
    virtual void vf3C(); // the same code as cUnit's vf3C

    Constraint mConstraint[64];
    rMontage* mpMontage;
    u32 mMontageNo;
    MtVector3 mOffsetPos;
    MtVector3 mOffsetAngle;
};

#endif
