#ifndef GAME_S_MISSION_H
#define GAME_S_MISSION_H

#include "engine/MtArray.h"
#include "engine/MtSingleton.h"
#include "engine/cRemoteProcedure.h"
#include "engine/cScopedResource.h"
#include "game/Owned.h"
#include "game/rMission.h"
#include "game/rStartPosition.h"

class rAIFSM;

namespace mercs {

// The high byte and the low byte of a mission's ID, -1 for no mission. Probably its group and its place in it.
s32 FUN_005d9ccc(s32 id);
s32 FUN_005d9cd8(s32 id);
// Probably a random number from 0 to max.
u32 FUN_005e4ae8(u32 max);

// The mission being played: its characters and weapons, the time and the score.
class sMission : public MtSingleton<sMission> {
    MT_CLASS(sMission)

    // What the players of a session tell each other about the mission.
    class cNetSyncData : public cRemoteProcedure {
      public:
        // The time left and the combo's two times, as the host has them.
        class cLimitSecSyncData : public cRemoteCallWithAttribute<2> {
            MT_CLASS(cLimitSecSyncData)

            cLimitSecSyncData() : unk08(0.0f), unk0C(0.0f), unk10(0.0f) {
            }

            f32 unk08; // mLimitSec
            f32 unk0C; // mComboSec
            f32 unk10; // mComboBonusSec
        };

        cNetSyncData() {
            FUN_0025eb64(0x27f0, MtString(""));
        }
        virtual ~cNetSyncData();
        virtual bool vf28(cRemoteCall* call, u32 arg1, u32 arg2);
    };

    sMission();
    virtual ~sMission();
    virtual void vf10(MtPropertyList* list);
    virtual void vf18(); // clears everything
    virtual void vf1C(); // runs the mission

    void FUN_005dc61c();
    void FUN_005dd864();                   // probably frees the state machines
    void FUN_005de9c8(cResource* mission); // takes the mission's resource and what it says
    void FUN_005dea60();                   // probably starts the music of the last seconds
    void FUN_005dea9c();                   // probably starts the music of the result
    // Takes a start position of the stage and returns its number; a set mark keeps others from taking it.
    u32 FUN_005deadc(u32 mark);
    void FUN_005df42c(rAIFSM* fsm);              // starts a state machine of the mission
    void FUN_005df694();                         // probably changes the music as the time runs
    void FUN_005df3e4();                         // probably frees what the mission loaded
    void FUN_005df7b4(s32 score);                // adds to the score
    void FUN_005df7d8();                         // sets up the time, the music and the counts for a start
    s32 FUN_00714768(u32 score, bool duo) const; // probably the rank a score earns, the best 0

    u32 getScore() const { // the name is ours
        return mScore;
    }
    f32 getTime() const { // probably the time left; the name is ours
        return mLimitSec;
    }

    s16 mMissionID;
    u32 mCharaID[2]; // the registrations' IDs of the players' classes
    u32 mWeaponSetNo[2];
    u32 unk2C[5]; // the mission's mClearScoreSolo
    u32 unk40[5]; // the mission's mClearScoreDuo
    cScopedResource<rMission> unk54;
    cScopedResource<rStartPosition> unk5C;
    f32 mElaps;
    f32 mLimitSec;
    f32 unk6C;
    f32 unk70;
    s32 mStageBgmNo;
    s32 unk78; // the music that was asked for
    u32 mScore;
    u32 mComboScore;
    u32 unk84;
    u32 mComboCount;
    u32 unk8C;
    u32 unk90; // probably the longest combo
    f32 mComboSec;
    f32 unk98;
    f32 mComboBonusSec;
    f32 unkA0;
    u32 unkA4;
    u32 unkA8;
    u32 unkAC;
    u32 unkB0;
    bool unkB4;
    bool unkB5;
    f32 unkB8; // the mission's unk98
    bool unkBC;
    MtArray mFsm;
    MtArray unkD4; // probably the resources of the state machines
    s32 mStpIndex[2];
    OwnedPtr<cNetSyncData> unkF0;
    bool unkF4;
    bool unkF5;
    f32 unkF8;
    f32 unkFC;
    s8 unk100;
    bool unk101;
    bool unk102;
    bool unk103;
    bool unk104;
    char unk105[9];
    bool unk10E;
    u8 unk10F; // the step of the mission's start
    f32 unk110;
    u32 unk114;
    f32 unk118;
    u32 unk11C;
    f32 unk120;
    u32 unk124;
    u32 unk128;
    u32 unk12C;
};

} // namespace mercs

#endif
