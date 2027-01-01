#include "game/Unk005f205c.h"
#include "game/sPlayer.h"

extern template class MtSingleton<mercs::sPlayer>;

extern const char DAT_00815878[]; // the path of this source file

namespace mercs {

MT_NEW_INSTANCE(sPlayer)

MT_ALIGNED_NEW(sPlayer)

sPlayer::sPlayer() {
}

void sPlayer::vf10(MtPropertyList* list) {
    cSystem::vf10(list);
}

void sPlayer::FUN_0057303c(Unk00899590<uPlayer>* link) {
    if (!link) {
        FUN_005f205c(DAT_00815878, 66, "node != nullptr");
    }
    unk18.pushBack(link);
}

} // namespace mercs
