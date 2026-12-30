#ifndef GAME_S_MISSION_H
#define GAME_S_MISSION_H

#include "engine/MtSingleton.h"

namespace mercs {

// The high byte and the low byte of a mission's ID, -1 for no mission. Probably its group and its place in it.
s32 FUN_005d9ccc(s32 id);
s32 FUN_005d9cd8(s32 id);

// The mission being played: its characters and weapons, the time and the score.
class sMission : public MtSingleton<sMission> {
    MT_CLASS(sMission)

    // Takes a start position of the stage and returns its number; a set mark keeps others from taking it.
    u32 FUN_005deadc(u32 mark);
    void FUN_005df3e4();
    s32 FUN_00714768(u32 score, bool duo) const; // probably the rank a score earns, the best 0

    u32 getScore() const { // the name is ours
        return unk7C;
    }
    f32 getTime() const { // probably the time left; the name is ours
        return unk68;
    }

    s16 mMissionID;
    u32 mCharaID[2]; // the registrations' IDs of the players' classes
    u32 mWeaponSetNo[2];
    char unk2C[0x3c];
    f32 unk68;
    char unk6C[0x10];
    u32 unk7C; // probably the score
    char unk80[0x10];
    u32 unk90;
    char unk94[8];
    f32 unk9C; // probably the time a combo's bonus adds
    char unkA0[0x48];
    s32 mStpIndex[2];
    char unkF0[0x24];
    u32 unk114;
    char unk118[0x18];
};

} // namespace mercs

#endif
