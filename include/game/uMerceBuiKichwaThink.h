#ifndef GAME_U_MERCE_BUI_KICHWA_THINK_H
#define GAME_U_MERCE_BUI_KICHWA_THINK_H

#include "engine/MtVector.h"
#include "game/uMerceBuiKichwa.h"
#include "game/uMerceThink.h"

namespace mercs {

// Probably pairs of an action to take and its chance out of 100.
extern const s32 DAT_008143f8[][2];
extern const s32 DAT_00814400[][2];
extern const s32 DAT_00814410[][2];
extern const s32 DAT_00814420[][2];
extern const s32 DAT_00814430[][2];
extern f32 DAT_008ac130[];           // probably squared distances, from the farthest
extern const MtVector4 DAT_008eda50; // what each of unkA0 starts with in unk20

class uMerceBuiKichwaThink : public uMerceThink {
    MT_CLASS(uMerceBuiKichwaThink)

    uMerceBuiKichwaThink();
    uMerceBuiKichwaThink(uCharaBase* chara);
    virtual ~uMerceBuiKichwaThink();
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

    bool FUN_0052a3dc();                                           // probably decides whether to act
    void FUN_0052aaa8(const MtVector3& from, const MtVector3& to); // turns the enemy from one point to another
    bool FUN_0052aad8(f32 ahead, f32 range, f32 height);           // probably whether something is near
    bool FUN_0052ac7c(bool now);                                   // probably whether to go for the target
    u32 FUN_0052aee4();
    u32 FUN_0052b00c();
    u32 FUN_0052b164(u32 no); // picks a turn by where the enemy is to face; no is not read
    u32 FUN_0052b254();
    u32 FUN_0052b3fc();
    void FUN_0052bbe8(bool now);            // probably moves where it looks
    s32 FUN_0052c950(const MtVector3& pos); // how far a point is, as a step from 0 to 5
    void FUN_0052ca04();
    void FUN_0052cc74(); // probably enters the action that waits

    // How far it has yet to turn to the direction it is to face. The name is ours.
    f32 getTurn() const {
        return FUN_004e6230(unk68->unk1124 - unk68->getAngle().y);
    }

    // Whether it has more than this far to turn yet. The name is ours.
    bool isTurnOver(f32 limit) const {
        return getTurn() > limit;
    }

    MtVector3 getUnk78() const { // the name is ours
        MtVector3 pos;
        pos = unk78;
        return pos;
    }

    void setDestination(const MtVector3& pos) { // the name is ours
        unk68->setUnk1128(pos);
    }

    void init() { // the name is ours
        unk6C = -1;
        unk68 = 0;
        unk70 = 0.0f;
        unk78 = DAT_008edab0;
        unk88 = 0.0f;
        unk8C = true;
        unk90 = 0.0f;
        unk94 = true;
        unk130 = 0;
        unk134 = 0.0f;
        unk138 = 1.0f;
        unk13C = 1.0f;
        unk140 = -1;
        unk144 = 0;
        unk148 = DAT_008edab0;
        unk158 = 0.0f;
        unk15C = 0.0f;
        unk160 = false;
        unk161 = false;
        unk17C = 0;
        unk98 = 0;
        for (s32 i = 0; i < 3; i++) {
            unkA0[i].reset();
        }
    }

    // What it keeps of each of three; their purposes are unknown.
    struct UnkA0 {
        bool unk00;
        u32 unk04;
        f32 unk08;
        MtVector3 unk10;
        MtVector4 unk20;

        void reset() { // the name is ours
            unk00 = false;
            unk08 = 0.0f;
            unk04 = 0;
            unk10 = DAT_008edab0;
            unk20 = DAT_008eda50;
        }
    };

    uMerceBuiKichwa* unk68;
    u32 unk6C;       // probably the number of the action
    f32 unk70;       // a time left
    MtVector3 unk78; // probably where it looks
    f32 unk88;       // a time left
    bool unk8C;      // probably whether unk78 moves
    f32 unk90;
    bool unk94;
    bool unk95; // probably whether something is between it and its target
    u32 unk98;
    UnkA0 unkA0[3];
    s32 unk130; // probably how far its target is
    f32 unk134; // a time left, as are the next two
    f32 unk138;
    f32 unk13C;
    u32 unk140;       // probably the number of the action that waits
    s32 unk144;       // probably whether it turns to its target for that
    MtVector3 unk148; // and where it goes for that
    f32 unk158;       // and the direction it faces then
    f32 unk15C;
    bool unk160;
    bool unk161;
    MtVector3 unk168; // a position, with unk178 the direction there
    f32 unk178;
    u32 unk17C;
};

} // namespace mercs

#endif
