#ifndef DEMO_C_ZOMBIE_BASE_STATE_TEST_H
#define DEMO_C_ZOMBIE_BASE_STATE_TEST_H

#include "demo/cZombieBaseStateBase.h"

namespace app {

class cZombieBaseStateTest : public cZombieBaseStateBase {
    MT_CLASS(cZombieBaseStateTest)

    cZombieBaseStateTest() : cZombieBaseStateBase(0, 0) {
    }
    virtual void vf18();
};

} // namespace app

#endif
