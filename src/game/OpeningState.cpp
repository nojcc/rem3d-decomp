#include "game/OpeningState.h"
#include "game/sPlayer.h"
#include "game/uPlayer.h"

extern template class MtSingleton<mercs::sPlayer>;

namespace mercs {

void OpeningState::vf30(uCharaBase* chara) {
    if (chara->unkCC0 != 2) {
        return;
    }
    if (unk18) {
        if (unk14) {
            unk18->unkD4 = unk14;
        }
        unk18->FUN_005bd1e8(unk18->unk148);
        unk18->FUN_005be9a4(0, 1);
    }
    for (sPlayer::Iterator it = sPlayer::getInstance()->unk18.begin(); it != sPlayer::getInstance()->unk18.end();
         it.mpNode = it.mpNode->mpNext) {
        if ((it.mpNode->mpObject->getDTI()->mID & 0xf00f0000) == 0x80010000) {
            uPlayer* player = static_cast<uPlayer*>(static_cast<MtObject*>(it.mpNode->mpObject));
            player->unk04_10 |= 2; // Draw
            player->unkDDC->FUN_004fed24(1);
        }
    }
}

} // namespace mercs
