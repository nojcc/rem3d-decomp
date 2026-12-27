#ifndef GAME_U_CNS_WAIST_CONTROL_H
#define GAME_U_CNS_WAIST_CONTROL_H

#include "engine/uConstraint.h"

namespace mercs {

class uCnsBase : public uConstraint {
    MT_CLASS(uCnsBase)

    uCnsBase() : unk68(-1), unk6C(0.0f) {
    }

    s32 unk68;
    f32 unk6C;
};

class uCnsRotateBase : public uCnsBase {
    MT_CLASS(uCnsRotateBase)

    uCnsRotateBase() : unk70(0.0f), unk74(0.0f) {
    }

    f32 unk70;
    f32 unk74;
};

class uCnsRotate : public uCnsRotateBase {
    MT_CLASS(uCnsRotate)

    virtual ~uCnsRotate();
    virtual void vf54(uModel::Joint* joint, uModel* model);
    virtual cResource* vf64() {
        return 0;
    } // removed from the vtable in the image
};

} // namespace mercs

#endif
