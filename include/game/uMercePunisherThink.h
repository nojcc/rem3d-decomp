#ifndef GAME_U_MERCE_PUNISHER_THINK_H
#define GAME_U_MERCE_PUNISHER_THINK_H

#include "game/uMercePunisher.h"
#include "game/uMerceThink.h"

namespace mercs {

// The member names that are words are our translations of the property labels.
class uMercePunisherThink : public uMerceThink {
    MT_CLASS(uMercePunisherThink)

    uMercePunisherThink() : unk68(0), unk8C(0.0f), mUsesPath(false) {
    }
    uMercePunisherThink(uCharaBase* chara);
    virtual ~uMercePunisherThink();
    virtual void vf10(MtPropertyList* list);
    virtual void vf44(uCharaBase* target);
    virtual void vf4C(u32 no, u32 arg, const void* param);
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf68();
    virtual u32 vf6C();
    virtual u32 vf70();
    virtual void vf74();
    virtual void vf78();
    virtual u32 vf7C(u32 no);
    virtual bool vf80(u32& no); // probably whether to turn on another player
    virtual bool vf84();
    // The original has zero in the slot of vf88: nothing is known of its body.
    virtual void vf88();

    bool FUN_00522acc(); // probably decides what to do next
    bool FUN_00522eac(); // probably picks an attack
    bool FUN_00523468(); // probably finds a way past what is in front
    void FUN_00523b48();
    bool FUN_00523fc0();
    bool FUN_00524118();
    void FUN_005242a0(cMercePunisherStateBaseNet* net); // tells the enemy's parameter whether the way is used
    bool FUN_00524648();                                // probably whether something is between it and the target
    bool FUN_00524d84(u32 attack);                      // probably starts the attack of a number
    void FUN_00524e68();                                // probably advances the timers and grades the enemy's vitality

    // Updates the enemy. The name is ours.
    void updateEnemy() {
        unk68->vf114();
        unk68->FUN_0050aa58();
    }

    void dropLostTarget(); // forgets a target that is gone; the name is ours

    uMercePunisher* unk68;
    u32 unk6C; // the number of the state the enemy is in
    char unk70[0x1c];
    f32 unk8C;
    char unk90[4];
    f32 mNoAttackTimer; // the time attacks are held back
    u8 unk98;
    u8 unk99; // 0, 1 or 2 as the vitality falls
    s8 unk9A; // probably how many swings are left
    u8 unk9B; // probably set when the target was seen held or down
    char unk9C[1];
    bool mUsesPath;   // whether the path is used
    f32 mSearchTimer; // the time until the next path search
    char unkA4[4];
};

} // namespace mercs

#endif
