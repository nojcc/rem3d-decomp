#ifndef GAME_U_CNS_SCALE_H
#define GAME_U_CNS_SCALE_H

#include "engine/uConstraint.h"

class cDraw;

namespace mercs {

class uCnsScale : public uConstraint {
    MT_CLASS(uCnsScale)

    uCnsScale() {
        mJointNo = 0;
        mScale = 1.0f;
    }
    virtual void vf10(MtPropertyList* list);
    virtual void vf18();
    virtual void vf20();
    virtual void vf2C(cDraw*) {
    } // does nothing, instead of cUnit's
    virtual void vf3C();
    virtual void vf54(uModel::Joint* joint, uModel* model);
    virtual void vf58();
    virtual void vf5C();
    // The original has zero in the slot of vf64: nothing is known of its body.
    virtual cResource* vf64();

    u32 mJointNo;
    f32 mScale;
};

} // namespace mercs

#endif
