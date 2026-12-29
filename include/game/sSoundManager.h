#ifndef GAME_S_SOUND_MANAGER_H
#define GAME_S_SOUND_MANAGER_H

#include "engine/MtSingleton.h"
#include "types.h"

namespace mercs {

class sSoundManager : public MtSingleton<sSoundManager> {
    MT_CLASS(sSoundManager)

    void FUN_005ab960(f32 value, f32 time);
    void FUN_005ab7fc(s32 no);

    char unk18[0x8c];
};

} // namespace mercs

#endif
