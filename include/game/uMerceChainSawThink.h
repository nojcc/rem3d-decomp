#ifndef GAME_U_MERCE_CHAIN_SAW_THINK_H
#define GAME_U_MERCE_CHAIN_SAW_THINK_H

#include "engine/MtVector.h"
#include "game/uMerceThink.h"

namespace mercs {

class uMerceChainSaw;

extern const UnkLevelValue DAT_008145b8[]; // probably a time by level, as is the next
extern const UnkLevelValue DAT_008145d0[];

class uMerceChainSawThink : public uMerceThink {
    MT_CLASS(uMerceChainSawThink)

    uMerceChainSawThink()
        : unk68(0), unk6C(0), unk70(-1.0f), unk74(-1.0f), unk88(0.0f), unk8C(false), unk9C(0.0f), unkA0(0.0f),
          unkA4(0.0f), unkA8(false), unkA9(false) {
        unk78 = MtVector3(0.0f, 0.0f, 0.0f);
    }
    uMerceChainSawThink(uCharaBase* chara);
    virtual ~uMerceChainSawThink();
    virtual void vf10(MtPropertyList* list);
    virtual void vf4C(u32 no, u32 arg, const void* param);
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf68();
    virtual u32 vf6C();
    virtual u32 vf70();
    virtual void vf74();
    virtual void vf78() {
    }
    virtual u32 vf7C(u32 no);
    virtual bool vf80(u32& no); // probably whether to turn on another player
    virtual bool vf84();
    // The original has zero in the slot of vf88: nothing is known of its body.
    virtual void vf88();

    bool FUN_0051d86c();
    bool FUN_0051da04();
    bool FUN_0051e208();
    void FUN_0051e2ec();
    bool FUN_0051e694();
    bool FUN_0051ef3c(u32 arg);
    void FUN_0051f17c(); // probably updates what it knows of the target
    bool FUN_0051f5e8();
    bool FUN_0051fb58();

    // Probably whether it sees its target. The name is ours.
    void updateSight();

    uMerceChainSaw* unk68;
    u32 unk6C;       // the number of the state the enemy is in
    f32 unk70;       // probably the distance to the target
    f32 unk74;       // the distance before
    MtVector3 unk78; // to the target
    f32 unk88;       // probably how far the target is from the direction it faces
    bool unk8C;      // probably whether something is in the way to the target
    u32 unk90;
    f32 unk94; // the direction to the target
    u32 unk98;
    f32 unk9C;
    f32 unkA0;
    f32 unkA4; // probably how long the player has been in state 2
    bool unkA8;
    bool unkA9;
    f32 unkAC;
};

} // namespace mercs

#endif
