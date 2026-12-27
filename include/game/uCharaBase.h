#ifndef GAME_U_CHARA_BASE_H
#define GAME_U_CHARA_BASE_H

#include "game/cCharaStateManager.h"
#include "game/uGameModel.h"

namespace mercs {

// The base of the characters.
class uCharaBase : public uGameModel {
    MT_CLASS(uCharaBase)

    void FUN_004fafc8(const MtVector3& pos);
    void FUN_005a99a0();

    // Probably the ID in the registration of the object's class. The class is inferred from
    // the neighbours in the image, which are members of uCharaBase.
    u32 FUN_006fc83c() const;

    char unkCA0[0x20];
    u8 unkCC0;
    u8 mArmor;
    char unkCC2[2];
    f32 mVitality;
    u32 unkCC8;
    f32 mMaxVitality;
    char unkCD0[0x20];
    cCharaStateManager* mStateManager;
    char unkCF4[0x44];
};

} // namespace mercs

#endif
