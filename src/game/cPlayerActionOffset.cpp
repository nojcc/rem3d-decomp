#include "game/cPlayerActionOffset.h"
#include "game/uPlayer.h"

namespace mercs {

MT_NEW_INSTANCE(cPlayerActionOffset)
MT_ALIGNED_NEW(cPlayerActionOffset)

cPlayerActionOffset::cPlayerActionOffset() : unk04(0) {
}

void cPlayerActionOffset::vf10(MtPropertyList* list) {
}

const MtVector3& cPlayerActionOffset::FUN_0051d7a4(uPlayer* player, u32 no) {
    return player->unkF64->FUN_0051d7ac(no);
}

} // namespace mercs
