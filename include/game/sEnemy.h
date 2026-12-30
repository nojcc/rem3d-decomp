#ifndef GAME_S_ENEMY_H
#define GAME_S_ENEMY_H

#include "engine/MtNullptr.h"
#include "game/Owned.h"
#include "game/Unk00899464.h"
#include "game/Unk00899720.h"
#include "game/cNetEnemySync.h"

namespace mercs {

class uCharaBase;
class uEnemyBase;

// The members whose names start with m are named by its property list.
class sEnemy : public cSystem, public Unk00899720<sEnemy> {
    MT_CLASS(sEnemy)

    // Two of these lie in it, and a list holds their links. Probably a time runs out for each. The name is ours.
    struct Unk008919e0 {
        Unk008919e0() : unk18(-1), unk1C(0.0f) {
            unk04.mpObject = this;
        }
        virtual ~Unk008919e0();

        Unk00899590<Unk008919e0> unk04;
        s32 unk18;
        f32 unk1C;
    };

    sEnemy();
    virtual ~sEnemy();
    virtual void vf10(MtPropertyList* list);
    virtual void vf18();
    virtual void vf1C();

    // Forgets which enemies think for a network's host and its guests, and empties the list unk5C. The name is ours.
    void clearThink() {
        for (s32 i = 0; i < mThinkNetHostMax; i++) {
            unk70[i] = nullptr;
        }
        for (s32 i = 0; i < mThinkNetGestMax; i++) {
            unk74[i] = nullptr;
        }
        unk5C.clear();
    }
    // These are what vf1C calls every frame. Their purposes are guesses.
    void FUN_0057109c();
    void FUN_00570c30();
    void FUN_00571fd4();
    void FUN_00571224(Unk00899590<Unk008919e0>* link); // probably takes it out of unkB0
    void FUN_005702b0(u32 serial);                     // probably makes every player forget an enemy, by its serial ID
    void FUN_005702d0(Unk00899590<uEnemyBase>* link);  // probably adds the link to unk40 unless it is there
    bool FUN_00570328(Unk00899590<uEnemyBase>* link);  // whether one of the list unk5C is for the same enemy
    void FUN_00570360(u32 player, u32 enemy); // probably makes an enemy let go of a player, by their serial IDs
    void FUN_00570370(u32 serial);
    void FUN_00570b00(u32 player, u32 enemy);
    void FUN_00570b10(); // probably makes unk74 anew, of mThinkNetGestMax places
    void FUN_00570b50(); // the same for unk70 and mThinkNetHostMax
    // Probably whether the enemy may take the player for its target, by their serial IDs.
    bool FUN_00570b90(u32 player, u32 enemy, bool flag);
    bool FUN_00570ed8(u32 player, u32 enemy);
    // These keep which enemies have noticed players. Their purposes are guesses.
    void FUN_0057086c(Unk00899590<uEnemyBase>* link); // probably adds the link to a list
    void FUN_005709c8(Unk00899590<uEnemyBase>* link); // probably takes it out
    bool FUN_00570f5c(uCharaBase* target, uEnemyBase* enemy, f32 time, f32 time2);
    // Probably these make room for one more enemy to notice the target: when there is none, the farthest of those
    // that may stops noticing. The second takes no account of their times.
    bool FUN_0057154c(uCharaBase* target);
    bool FUN_00571794(uCharaBase* target);
    void FUN_00571370(uEnemyBase* enemy); // probably passes the enemy's turn to another of its kind that is nearer
    bool FUN_005712bc();                  // whether unk74 has no free place
    bool FUN_005712f8();                  // whether unk70 has no free place
    bool FUN_00571334();                  // whether mThinkCharaMax enemies are in the list unk5C
    bool FUN_0057149c();
    void FUN_005714f0();
    void FUN_0057153c();
    void FUN_00571e50(Unk00899590<uEnemyBase>* link);
    void FUN_00571e74(Unk00899590<uEnemyBase>* link); // probably takes it out of unk1C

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
    OwnedPtr<cNetEnemySync> unk104;
    f32 unk108;
    f32 unk10C;
    u32 unk110;
};

} // namespace mercs

#endif
