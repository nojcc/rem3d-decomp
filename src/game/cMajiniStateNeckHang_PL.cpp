#include "game/cMajiniStateNeckHang_PL.h"

#include "game/cSwitchParts.h"
#include "game/uPlayer.h"

namespace mercs {

void cMajiniStateNeckHang_PL::vf30(uCharaBase* chara) {
    uPlayer* player = static_cast<uPlayer*>(chara);
    GrappledStateBase::vf30(chara);
    if (player->isFlag(1)) {
        player->mSwitchParts->unk08 = 0;
    } else {
        player->mItemPack->FUN_004fed24(true);
    }
    s32 num = player->mObjectAdj->unk3C;
    for (s32 i = 0; i < num; ++i) {
        Unk005e9260* part = player->mObjectAdj->FUN_005e9260(i);
        if (part) {
            part->unkEA = 8;
        }
    }
    player->mArmor = 0;
    player->FUN_005839d4(this);
}

void cMajiniStateNeckHang_PL::vf18(uCharaBase* chara, u32 arg, const void* param) {
    uPlayer* player = static_cast<uPlayer*>(chara);
    GrappledStateBase::vf18(chara, arg, param);
    player->mItemPack->FUN_004fed24(false);
    player->FUN_00583460(0x2000);
    player->FUN_0058428c(false);
    s32 num = player->mObjectAdj->unk3C;
    for (s32 i = 0; i < num; ++i) {
        Unk005e9260* part = player->mObjectAdj->FUN_005e9260(i);
        if (part) {
            part->unkEA = 1;
        }
    }
    player->mArmor = 1;
    player->FUN_00583a80(this);
}

} // namespace mercs
