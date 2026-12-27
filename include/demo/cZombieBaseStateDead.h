#ifndef DEMO_C_ZOMBIE_BASE_STATE_DEAD_H
#define DEMO_C_ZOMBIE_BASE_STATE_DEAD_H

#include "demo/cZombieBaseStateBase.h"

namespace app {

class cZombieBaseStateDeadBase : public cZombieBaseStateBase {
    MT_CLASS(cZombieBaseStateDeadBase)

    cZombieBaseStateDeadBase(u8 unk0C, u32 unk08) : cZombieBaseStateBase(unk0C, unk08) {
    }
    virtual void vf18();

    u32 unk10;
    u32 unk14;
};

class cZombieBaseStateDeadHeadB : public cZombieBaseStateDeadBase {
    MT_CLASS(cZombieBaseStateDeadHeadB)

    cZombieBaseStateDeadHeadB() : cZombieBaseStateDeadBase(11, 200) {
    }
    virtual void vf18();
};

} // namespace app

#endif
