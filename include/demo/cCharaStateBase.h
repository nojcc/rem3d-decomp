#ifndef DEMO_C_CHARA_STATE_BASE_H
#define DEMO_C_CHARA_STATE_BASE_H

#include "engine/MtObject.h"

namespace app {

// The base of the states of the characters.
class cCharaStateBase : public MtObject {
    MT_CLASS(cCharaStateBase)

    cCharaStateBase(u8 unk0C, u32 unk08);

    u32 unk04;
    u32 unk08;
    u8 unk0C;
};

} // namespace app

#endif
