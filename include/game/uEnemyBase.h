#ifndef GAME_U_ENEMY_BASE_H
#define GAME_U_ENEMY_BASE_H

#include "game/Unk005e41f4.h"
#include "game/uCharaBase.h"

namespace mercs {

class uEnemyBase : public uCharaBase {
    MT_CLASS(uEnemyBase)

    void FUN_004fb868(u32 request, const MtVector3& pos);

    char unkD38[0xc8];
    MtObject* mpTarget;
    char unkE04[0x84];
    Unk005e41f4 unkE88;
    char unk10C8[0x44];
    f32 unk110C; // probably a time in seconds
};

} // namespace mercs

#endif
