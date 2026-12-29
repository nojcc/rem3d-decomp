#ifndef GAME_U_ENEMY_BASE_H
#define GAME_U_ENEMY_BASE_H

#include "game/Unk005e41f4.h"
#include "game/uCharaBase.h"

namespace mercs {

// The base of the enemies. Members declared as properties have the engine's names; the others are named after
// their offsets.
class uEnemyBase : public uCharaBase {
    MT_CLASS(uEnemyBase)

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

    void FUN_004fb868(u32 request, const MtVector3& pos);
    UnkValue getUnk110C() const {
        return unk110C;
    }

    u32 unkD34; // properties LodCheck and the state; flags
    char unkD38[0x10];
    s32 unkD48;
    u32 mParamNo;
    f32 unkD50;    // property "special HP"
    f32 unkD54[8]; // properties PartsHp01 to PartsHp07
    f32 unkD74[8]; // properties PartsMaxHp01 to PartsMaxHp07
    f32 unkD94[8]; // properties ParasResist01 to ParasResist07
    f32 unkDB4[19];
    MtObject* mpTarget;
    char unkE04[0x24];
    Unk00899590<uEnemyBase> unkE28;
    Unk00899590<uEnemyBase> unkE3C;
    Unk00899590<uEnemyBase> unkE50;
    u8 unkE64;
    u8 unkE65;
    MtVector3 unkE68;
    MtVector3 unkE78;
    Unk005e41f4 unkE88;
    char unk10C8[0x10];
    u8 unk10D8;
    f32 mBaseStopInFRange;
    f32 mBaseStopOutFRange;
    f32 mBaseStopInBRange;
    f32 mBaseStopOutBRange;
    f32 mBaseStopTimer;
    f32 unk10F0;
    f32 mBaseNotStopThinkTime;
    f32 unk10F8;
    u32 unk10FC;
    f32 unk1100;
    u32 unk1104;
    f32 mAdjustLodRate;
    UnkValue unk110C; // probably a time in seconds
};

} // namespace mercs

#endif
