#include "game/sPlayer.h"

extern template class MtSingleton<mercs::sPlayer>;

namespace mercs {

void sPlayer::vf10(MtPropertyList* list) {
    cSystem::vf10(list);
}

} // namespace mercs
