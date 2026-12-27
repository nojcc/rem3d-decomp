#ifndef GAME_U_MERCE_ENEMY_H
#define GAME_U_MERCE_ENEMY_H

#include "game/uEnemyBase.h"

namespace mercs {

class uMerceEnemy : public uEnemyBase {
    MT_CLASS(uMerceEnemy)

    void FUN_004f7e14(s8 layer, u16 no, f32 interp, f32 speed, f32 frame, u32 attr); // probably sets a motion
    void setUnk1124(f32 direction) {
        unk1124 = direction;
    }
    void FUN_004f87e0(const MtVector3& pos, u32 arg);

    char unk1110[0x14];
    f32 unk1124;
    MtVector3 unk1128;
    char unk1138[0x18];
    u8 unk1150;
    char unk1151[0x10f];
    MtVector3 unk1260;
    char unk1270[0x118];
};

} // namespace mercs

#endif
