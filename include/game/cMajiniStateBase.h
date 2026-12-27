#ifndef GAME_C_MAJINI_STATE_BASE_H
#define GAME_C_MAJINI_STATE_BASE_H

#include "game/cCharaStateBase.h"

namespace mercs {

class cMajiniStateBase : public cCharaStateBase {
    MT_CLASS(cMajiniStateBase)

    cMajiniStateBase(u8 unk0C, u32 unk08) : cCharaStateBase(unk0C, unk08) {
    }
};

} // namespace mercs

#endif
