#include "game/Unk004fca88.h"
#include "game/classId.h"
#include "game/sPlayer.h"
#include "game/uCharaBase.h"

extern template class MtSingleton<mercs::sPlayer>;

namespace mercs {

MtObject* FUN_004fca88(MtObject* object) {
    if (!object || !isPlayerId(static_cast<const uCharaBase*>(object)->FUN_006fc83c()) ||
        !sPlayer::getInstance()->FUN_00572fec(object)) {
        return 0;
    }
    return object;
}

} // namespace mercs
