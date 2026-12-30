#include "game/OpeningState.h"
#include "game/classId.h"
#include "game/sPlayer.h"
#include "game/uCameraManage.h"
#include "game/uPlayer.h"

extern template class MtSingleton<mercs::sPlayer>;

namespace mercs {

void OpeningState::vf30(uCharaBase* chara) {
    if (chara->unkCC0 != 2) {
        return;
    }
    if (unk18) {
        if (unk14) {
            unk18->mpParent = unk14;
        }
        unk18->FUN_005bd1e8(unk18->unk148);
        unk18->FUN_005be9a4(0, true);
    }
    for (sPlayer::Iterator it = sPlayer::getInstance()->unk18.begin(); it != sPlayer::getInstance()->unk18.end();
         it.mpNode = it.mpNode->mpNext) {
        if (isPlayerId(it.mpNode->mpObject->getDTI()->mID)) {
            uPlayer* player = it.mpNode->mpObject;
            player->unk04_10 |= 2; // Draw
            player->mItemPack->FUN_004fed24(true);
        }
    }
}

} // namespace mercs
