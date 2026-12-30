#ifndef GAME_U_MERCE_THINK_H
#define GAME_U_MERCE_THINK_H

#include "engine/MtVector.h"
#include "game/uEnemyThink.h"

namespace mercs {

class uCharaBase;
class uMerceEnemy;
struct Unk00498bf0;

// Probably a value for each level and above: the first pair whose level is not below the one asked for counts.
// The names are ours.
struct UnkLevelValue {
    s32 level;
    f32 value;
};

class uMerceThink : public uEnemyThink {
    MT_CLASS(uMerceThink)

    uMerceThink();
    virtual ~uMerceThink();
    virtual void vf10(MtPropertyList* list);
    virtual void vf18();
    virtual void vf20();
    virtual void vf40(u32 no); // probably enters the action of a number
    virtual void vf44(uCharaBase* target);
    virtual void vf48();
    virtual void vf4C(u32 no, u32 arg, const void* param); // probably enters the action of a number
    // The original has zero in the slot of vf50: nothing is known of its body.
    virtual void vf50();
    virtual void vf54(uMerceEnemy* enemy, const Unk00498bf0* hit); // probably told of a hit
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68(); // the classes below have their own; nothing is known of one here
    virtual u32 vf6C();
    virtual u32 vf70();
    virtual void vf74();
    virtual void vf78();
    virtual u32 vf7C(u32 no);
    virtual bool vf80(u32& no);
    virtual bool vf84();

    bool FUN_004fd21c(uCharaBase* chara, uCharaBase* target, u32 arg); // probably whether an attack of it hits
    f32 FUN_004fd278(u32 player);                                      // one of unk4C, -1 for no player
    // Asks twice whether the target is a player and returns true only if the answers differ, so it returns false;
    // it does not read the action's number.
    bool FUN_004fd298(u32 no);
    void FUN_004fd31c();
    void FUN_004fd890(const MtVector3& pos, u32 arg);
    void FUN_004fd8d4();
    bool FUN_004fd9f4(uCharaBase* chara, u32 no); // calls vf40 if the character allows it
    void FUN_004fda2c(u32 level, const UnkLevelValue* table, f32* value);
    bool FUN_004fda6c(uCharaBase* chara);

    // The first two steps of an action take one call each; after them vf68 takes over. The name is ours.
    void runOpeningSteps() {
        switch (unk28.unk28_8) {
            case 0:
                setStep(1);
                break;
            case 1:
                setStep(2);
                break;
            case 2:
                vf68();
                break;
        }
    }

    // Enters a step of the action and clears what counts within it. The name is ours.
    void setStep(u32 step) {
        unk28.unk28_0 = 1;
        unk28.unk28_8 = step;
        unk28.unk28_16 = 0;
        unk28.unk28_24 = 0;
    }
    // Probably whether a player is at least a range away. The name is ours.
    bool isPlayerBeyond(u32 player, f32 range) {
        f32 limit = range * range;
        return FUN_004fd278(player) >= limit;
    }

    uCharaBase* unk38; // the character it thinks for
    u8 unk3C;
    bool unk3D;
    char unk3E[2];
    u32 unk40;         // probably the number of the current action
    uCharaBase* unk44; // the target
    f32 unk48;         // probably the time spent on the current action
    f32 unk4C[2];      // probably the squared distance to each player
    char unk54[0x14];
};

} // namespace mercs

#endif
