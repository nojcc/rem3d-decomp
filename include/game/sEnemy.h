#ifndef GAME_S_ENEMY_H
#define GAME_S_ENEMY_H

#include "engine/MtSingleton.h"
#include "game/Unk00899464.h"

class cRemoteProcedure;

namespace mercs {

class uCharaBase;
class uEnemyBase;

// Its constructor stores itself in the instance's pointer, a second vtable at 0x14 and the pointer's index at 0x18, so
// MtSingleton is not its base. The members whose names start with m are named by its property list.
class sEnemy : public cSystem {
    MT_CLASS(sEnemy)
    MT_SINGLETON(sEnemy)

    // Two of these lie in it, and a list holds their links. Probably a time runs out for each. The name is ours.
    struct Unk008919e0 {
        virtual ~Unk008919e0();

        Unk00899590<Unk008919e0> unk04;
        s32 unk18;
        f32 unk1C;
    };

    void FUN_005702b0(u32 serial);                    // probably makes every player forget an enemy, by its serial ID
    bool FUN_00570328(Unk00899590<uEnemyBase>* link); // whether one of the list unk5C is for the same enemy
    void FUN_00570360(u32 player, u32 enemy);         // probably makes an enemy let go of a player, by their serial IDs
    void FUN_00570370(u32 serial);
    void FUN_00570b00(u32 player, u32 enemy);
    // These keep which enemies have noticed players. Their purposes are guesses.
    void FUN_0057086c(Unk00899590<uEnemyBase>* link); // probably adds the link to a list
    void FUN_005709c8(Unk00899590<uEnemyBase>* link); // probably takes it out
    bool FUN_00570f5c(uCharaBase* target, uEnemyBase* enemy, f32 time, f32 time2);
    bool FUN_005712bc(); // whether unk74 has no free place
    bool FUN_005712f8(); // whether unk70 has no free place
    bool FUN_00571334(); // whether mThinkCharaMax enemies are in the list unk5C
    bool FUN_0057149c();
    void FUN_005714f0();
    void FUN_0057153c();
    void FUN_00571e50(Unk00899590<uEnemyBase>* link);

    char unk14[8]; // the second vtable and the index
    Unk00899464<uEnemyBase> unk1C;
    u32 mLodHigMaxNum;
    u32 unk34;
    u32 mLodMidMaxNum;
    u32 unk3C;
    Unk00899464<uEnemyBase> unk40;
    u32 unk54;
    s32 mThinkCharaMax;
    Unk00899464<uEnemyBase> unk5C;
    uEnemyBase** unk70; // probably those a network's host runs
    uEnemyBase** unk74; // and those its guests run
    u32 unk78;
    s32 mThinkNetHostMax;
    u32 unk80;
    s32 mThinkNetGestMax;
    f32 unk88;
    f32 unk8C;
    u32 unk90;
    u32 unk94;
    s32 mPlagaCount;
    u32 unk9C[2]; // for each player, the serial ID of an enemy, or -1
    u32 unkA4[2];
    u32 unkAC;
    Unk00899464<Unk008919e0> unkB0;
    Unk008919e0 unkC4[2];
    cRemoteProcedure* unk104; // of a class of its own
    f32 unk108;
    f32 unk10C;
    u32 unk110;
};

} // namespace mercs

#endif
