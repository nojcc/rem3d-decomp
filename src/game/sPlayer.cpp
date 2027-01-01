#include "game/Unk005f205c.h"
#include "game/sPlayer.h"
#include "game/uPlayer.h"
#include <float.h>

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

uPlayer* sPlayer::FUN_00572f68(const MtVector3& pos) {
    uPlayer* nearest = 0;
    f32 min = FLT_MAX;
    for (Unk00899464<uPlayer>::Iterator it = unk18.begin(); it != unk18.end(); ++it) {
        uPlayer* player = *it;
        f32 distance = (player->getPos() - pos).lengthSq();
        if (distance < min) {
            min = distance;
            nearest = player;
        }
    }
    return nearest;
}

bool sPlayer::FUN_00572fec(MtObject* object) {
    if (object) {
        for (Unk00899464<uPlayer>::Iterator it = unk18.begin(), last = unk18.end(); it != last; ++it) {
            if (object == *it) {
                return static_cast<cUnit*>(object)->cUnit::vf0C();
            }
        }
    }
    return false;
}

} // namespace mercs
