#ifndef GAME_U_MERCE_GARRADOR_THINK_H
#define GAME_U_MERCE_GARRADOR_THINK_H

#include "game/UnkNoise.h"
#include "game/uMerceGarrador.h"
#include "game/uMerceThink.h"

namespace mercs {

class uPlayer;

// What the enemy's parameter shares of its thinking with the other players. Only the members used are declared; the
// name is ours.
struct UnkGarradorNet {
    char unk00[0x12];
    UnkPackedNoise unk12;
    UnkPackedNoise unk1A;
    bool unk22;
};

// The member names that are words are our translations of the property labels.
class uMerceGarradorThink : public uMerceThink {
    MT_CLASS(uMerceGarradorThink)

    uMerceGarradorThink();
    uMerceGarradorThink(uCharaBase* chara);
    virtual ~uMerceGarradorThink();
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
    // The original has zero in the slot of vf88: nothing is known of its body.
    virtual void vf88();

    void FUN_00520114(); // probably decides what to do next
    bool FUN_00520600(); // probably goes for the place it hates
    bool FUN_005209d0();
    void FUN_0052114c();
    void FUN_00521350(); // acts by how much it hates, once it has noticed something
    void FUN_00521504(); // as FUN_00521350, searching again first when the time for it has come
    bool FUN_00521b58(f32 length, f32 arg, f32 height); // probably whether something is in front
    void FUN_00521cd8();                                // probably advances the timers and listens
    bool FUN_00522174();                                // whether the target is near enough to attack
    void FUN_0052204c();                                // acts by how much it hates, while it can
    void FUN_00522210();
    void FUN_0052233c();
    void FUN_00522464(UnkGarradorNet* net);
    void FUN_00522494();
    void FUN_005224fc();
    void FUN_005226d0(const UnkGarradorNet* net);
    void FUN_00522760(); // picks what to do next by how much it hates
    void FUN_00522894();

    // Probably how much it hates what is at the place it goes for: -1, 0 or 1. The name is ours.
    s32 getHateLevel() const {
        s32 level = -1;
        if (unk90.unk00 > 0) {
            if (unk90.unk00 <= 2) {
                level = 0;
            } else {
                level = 1;
            }
        }
        return level;
    }
    // Probably whether it has heard a noise from somewhere new. The name is ours.
    bool isNewNoise() const {
        return unk78.unk00 > 0 && unk78.unk08 != unkA8.unk08;
    }

    uMerceGarrador* unk68;
    u32 mActionNo;        // アクション番号
    f32 mHateDecTimer;    // HateDecTimer
    bool mNoObstacle;     // 音源までの障害物なし
    bool mCanCloseAttack; // 至近距離攻撃可能
    UnkNoise unk78;       // the noise heard last
    UnkNoise unk90;       // where it goes and how much it hates
    UnkNoise unkA8;       // the noise it last went for
    bool unkC0;           // probably whether it searches
    f32 mSearchTimer;     // 再検索Timer
    MtVector3 unkC8;
    MtVector3 unkD8;
    MtVector3 unkE8;
    MtVector3 unkF8;
    char unk108[0x18];
    uPlayer* mpHitTarget; // 即死攻撃命中相手
};

} // namespace mercs

#endif
