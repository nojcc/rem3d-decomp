#ifndef GAME_S_MISSION_H
#define GAME_S_MISSION_H

#include "engine/MtSingleton.h"

namespace mercs {

// The mission being played: its characters and weapons, the time and the score.
class sMission : public MtSingleton<sMission> {
    MT_CLASS(sMission)

    // Takes a start position of the stage and returns its number; a set mark keeps others from taking it.
    u32 FUN_005deadc(u32 mark);
    void FUN_005df3e4();

    s16 mMissionID;
    u32 mCharaID[2]; // the registrations' IDs of the players' classes
    u32 mWeaponSetNo[2];
    char unk2C[0x70];
    f32 unk9C; // probably the time a combo's bonus adds
    char unkA0[0x48];
    s32 mStpIndex[2];
    char unkF0[0x40];
};

} // namespace mercs

#endif
