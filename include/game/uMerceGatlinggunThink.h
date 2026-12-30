#ifndef GAME_U_MERCE_GATLINGGUN_THINK_H
#define GAME_U_MERCE_GATLINGGUN_THINK_H

#include "game/uMerceGatlinggun.h"
#include "game/uMerceThink.h"

namespace mercs {

class uMerceGatlinggunThink : public uMerceThink {
    MT_CLASS(uMerceGatlinggunThink)

    uMerceGatlinggunThink() : unk68(0), unk84(0.0f), unk9C(false) {
    }
    uMerceGatlinggunThink(uCharaBase* chara);
    virtual ~uMerceGatlinggunThink();
    virtual void vf10(MtPropertyList* list);
    virtual void vf4C(u32 no, u32 arg, const void* param);
    virtual void vf54(uMerceEnemy* enemy, const Unk00498bf0* hit);
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf68();
    virtual u32 vf6C();
    virtual u32 vf70();
    virtual void vf74();
    virtual void vf78();
    virtual u32 vf7C(u32 no);
    virtual bool vf80(u32& no);
    virtual bool vf84();
    // The original has zero in the slot of vf88: nothing is known of its body.
    virtual void vf88();

    bool FUN_0052e830();      // probably picks what to do after the current action
    u32 FUN_0052ee00(u32 no); // turns the enemy for the action of a number; returns the number
    bool FUN_0052f058();
    void FUN_0052f530(); // picks the next action
    bool FUN_0052f7b0();
    bool FUN_00530234(); // probably looks for the target now and then
    void FUN_005308fc(); // counts the timers
    bool FUN_005306e4(); // as FUN_00530234, but does not walk up to the target
    bool FUN_00530c68(); // probably what it does when it is done turning
    bool FUN_00530d74(); // probably hits a player that is near

    uMerceGatlinggun* unk68;
    s32 unk6C; // the number of the current action
    f32 unk70; // probably how far the target is
    u8 unk74;
    char unk75[0xf];
    f32 unk84;
    f32 unk88; // probably frames until it shoots again
    f32 unk8C;
    u8 unk90;
    u8 unk91;
    u8 unk92;
    u32 unk94; // which of two looks around is next
    f32 unk98;
    bool unk9C; // probably whether something is in the way of the target
    f32 unkA0;  // seconds until it walks up to the target again
    char unkA4[4];
};

} // namespace mercs

#endif
