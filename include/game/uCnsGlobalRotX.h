#ifndef GAME_U_CNS_GLOBAL_ROT_X_H
#define GAME_U_CNS_GLOBAL_ROT_X_H

#include "engine/uConstraint.h"

namespace mercs {

class uCnsGlobalRotX : public uConstraint {
    MT_CLASS(uCnsGlobalRotX)

    uCnsGlobalRotX() {
        mRotateX = 0.0f;
        mJointNo = 0;
    }
    virtual void vf10(MtPropertyList* list);
    virtual void vf18();
    virtual void vf20();
    virtual void vf3C();
    virtual void vf54(uModel::Joint* joint, uModel* model); // not written yet
    virtual void vf58();
    virtual void vf5C();
    // The original has zero in the slot of vf64: nothing is known of its body.
    virtual cResource* vf64();

    f32 mRotateX;
    u32 mJointNo;
};

} // namespace mercs

#endif
