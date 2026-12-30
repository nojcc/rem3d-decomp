#ifndef GAME_U_ENEMY_BASE_H
#define GAME_U_ENEMY_BASE_H

#include "game/Unk005e41f4.h"
#include "game/uCharaBase.h"

namespace mercs {

// The base of the enemies. Members named mXxx have their property's name; the others are named after their
// offsets.
class uEnemyBase : public uCharaBase {
    MT_CLASS(uEnemyBase)

    uEnemyBase();
    virtual ~uEnemyBase();
    virtual void vf10(MtPropertyList* list);
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C(cDraw* context);
    virtual void vf3C();
    virtual bool vf74(cResource* resource, u32 no);
    virtual void vf78();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    // The original has zero in the slots of vfC0 and vfC4: nothing is known of these bodies.
    virtual void vfC0(s32 state);
    virtual u32 vfC4(s32 state);

    // Targets a character, or no one.
    void FUN_004f3bbc(uCharaBase* target);
    // Probably these start noticing a player: the second for a time of its own.
    void FUN_004f2cfc(uCharaBase* target);
    void FUN_004f2e04(uCharaBase* target, f32 time);
    void FUN_004f2f14(); // probably stops noticing
    void FUN_004f2f6c(); // probably counts the times down
    bool FUN_004f3304(uCharaBase* target);
    bool FUN_004f3654(uCharaBase* target, f32 time, f32 time2);
    void FUN_004f380c();                 // probably chooses the level of detail
    bool FUN_004f39f0(const char* path); // reads the values of its kind from an rEnemyParam
    // Probably what follows from being struck: tells what struck and counts it for the mission, once.
    void FUN_004f1da8(const Unk00498bf0* hit, uCharaBase* other);
    void FUN_004f1e90(u32 flags); // sets bits of unkD34
    // Probably whether something stands between two points; far apart ones count as blocked.
    bool FUN_004f1ea0(const MtVector3& from, const MtVector3& to);
    void FUN_004f20a0();          // what mStageAdj calls
    void FUN_004f20c8(u32 flags); // probably clears flags of unkD34
    bool FUN_004f20fc();          // probably whether this player is the one targeted
    void FUN_004f1fb8();
    UnkValue getUnk110C() const {
        return unk110C;
    }

    u32 unkD34;       // properties LodCheck and 状態; flags
    MtVector3 unkD38; // probably where it was placed
    s32 unkD48;
    u32 mParamNo;
    f32 unkD50;    // property 特殊HP (special HP)
    f32 unkD54[8]; // properties PartsHp01 to PartsHp07
    f32 unkD74[8]; // properties PartsMaxHp01 to PartsMaxHp07
    f32 unkD94[8]; // properties ParasResist01 to ParasResist07
    f32 unkDB4[19];
    MtObject* mpTarget;
    char unkE04[4];
    MtVector3 unkE08;
    MtVector3 unkE18;
    Unk00899590<uEnemyBase> unkE28;
    Unk00899590<uEnemyBase> unkE3C;
    Unk00899590<uEnemyBase> unkE50;
    u8 unkE64;
    u8 unkE65;
    MtVector3 unkE68;
    MtVector3 unkE78;
    Unk005e41f4 unkE88;
    u8 unk10D8;
    f32 mBaseStopInFRange;
    f32 mBaseStopOutFRange;
    f32 mBaseStopInBRange;
    f32 mBaseStopOutBRange;
    f32 mBaseStopTimer;
    f32 unk10F0; // the time left of mBaseStopTimer, probably
    f32 mBaseNotStopThinkTime;
    f32 unk10F8; // the time left of mBaseNotStopThinkTime, probably
    u32 unk10FC; // probably the kind of enemy, made from its class's ID
    f32 unk1100;
    u32 unk1104;
    f32 mAdjustLodRate;
    UnkValue unk110C; // probably a time in seconds
};

} // namespace mercs

#endif
