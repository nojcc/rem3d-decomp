#ifndef GAME_C_FIGHT_COLLISION_H
#define GAME_C_FIGHT_COLLISION_H

#include "engine/MtGeometry.h"
#include "engine/MtObject.h"
#include "game/rAttackParam.h"

class uCoord;

namespace mercs {

class rCollisionAdjust;
class uCharaBase;
class uPlayer;

// What FUN_005e5688 gives; only the member used is declared. Probably a hit.
struct Unk005e5688 {
    char unk00[0x90];
    uPlayer* unk90; // probably who was hit
};

// One of what a cFightCollision holds; its class is unknown.
struct Unk005ed758 {
    void FUN_005e5a20(const rAttackParam::AttackParam* attack);
    Unk005e5688* FUN_005e5688(s32 no); // probably the no-th of 16 that it holds
    MtVector3 FUN_005e56c0(s32 no);    // probably where that hit is
    void FUN_005e592c();
    void setUnkF8(u32 value) { // the name is ours
        unkF8 = value;
    }

    char unk00[0x90];
    uCharaBase* unk90; // probably who it belongs to
    char unk94[4];
    MtVector3 unk98;
    MtVector3 unkA8;
    char unkB8[8];
    f32 unkC0;
    char unkC4[0x25];
    u8 unkE9;
    u8 unkEA;
    char unkEB[0x1];
    uCharaBase* unkEC;
    char unkF0[8];
    u32 unkF8;
    char unkFC[0x1d0];
    f32 unk2CC;
    char unk2D0[8];
    s8 unk2D8;
    char unk2D9[3];
    f32 unk2DC; // probably the attack's power
    char unk2E0[0xc];
    u32 unk2EC; // flags
    char unk2F0[0x10];
    f32 unk300;
    char unk304[8];
    s32 unk30C; // probably a sound to play, none when negative
    char unk310[0x21];
    u8 unk331;
};

// A part of a character. Only the members used are declared.
class cFightCollision : public MtObject {
    MT_CLASS(cFightCollision)

    virtual void vf18();
    bool FUN_005ec39c(rCollisionAdjust* resource, uCharaBase* owner, u32 arg3, u32 arg4); // probably sets up from it
    void FUN_005ed648();
    void FUN_005ed774(); // probably tests it against others
    void runIfOn() {     // the name is ours
        if (unk14 && unk18) {
            FUN_005ed774();
        }
    }
    void FUN_005ed954(bool on);
    Unk005ed758* FUN_005ed758(u32 id);
    // Probably adds parts of one shape.
    void FUN_005ed3a0(s32 num, u32 arg2, const MtGeometry* shape, u32 arg4, u32 arg5, u32 arg6, uCoord* arg7, u32 arg8,
                      uCharaBase* owner, s32 arg10, u32 arg11, u32 arg12);

    u32 unk04; // probably how many it holds
    char unk08[8];
    s32 unk10; // probably how many parts it has
    u32 unk14;
    u8 unk18; // what FUN_005ed954 was last given
    char unk19[3];
};

} // namespace mercs

#endif
