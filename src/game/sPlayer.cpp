#include "game/sPlayer.h"

extern template class MtSingleton<mercs::sPlayer>;

namespace mercs {

MT_NEW_INSTANCE(sPlayer)

void sPlayer::vf10(MtPropertyList* list) {
    cSystem::vf10(list);
}

} // namespace mercs
