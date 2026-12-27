#ifndef DEMO_U_GAME_MODEL_H
#define DEMO_U_GAME_MODEL_H

#include "engine/uModel.h"

namespace app {

class uGameModel : public uModel {
    MT_CLASS(uGameModel)

    virtual void vf6C() {
    } // removed from every vtable in the image
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
};

} // namespace app

#endif
