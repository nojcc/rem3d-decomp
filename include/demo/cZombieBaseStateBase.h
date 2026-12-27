#ifndef DEMO_C_ZOMBIE_BASE_STATE_BASE_H
#define DEMO_C_ZOMBIE_BASE_STATE_BASE_H

#include "demo/cCharaStateBase.h"

namespace app {

class cZombieBaseStateBase : public cCharaStateBase {
    MT_CLASS(cZombieBaseStateBase)

    cZombieBaseStateBase(u8 unk0C, u32 unk08) : cCharaStateBase(unk0C, unk08) {
    }
};

} // namespace app

#endif
