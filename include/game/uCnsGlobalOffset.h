#ifndef GAME_U_CNS_GLOBAL_OFFSET_H
#define GAME_U_CNS_GLOBAL_OFFSET_H

#include "engine/MtVector.h"
#include "engine/uConstraint.h"

namespace mercs {

class uCnsGlobalOffset : public uConstraint {
    MT_CLASS(uCnsGlobalOffset)

    uCnsGlobalOffset() {
        mJointNo = 0;
        mOffset = DAT_008eda00;
    }
    virtual void vf10(MtPropertyList* list);
    virtual void vf18();
    virtual void vf20();
    virtual void vf3C();
    virtual void vf54(uModel::Joint* joint, uModel* model);
    virtual void vf58();
    virtual void vf5C();
    // The original has zero in the slot of vf64: nothing is known of its body.
    virtual cResource* vf64();

    MtVector4 mOffset; // in the model's axes
    u32 mJointNo;
};

} // namespace mercs

#endif
