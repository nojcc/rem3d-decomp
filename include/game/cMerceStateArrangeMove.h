#ifndef GAME_C_MERCE_STATE_ARRANGE_MOVE_H
#define GAME_C_MERCE_STATE_ARRANGE_MOVE_H

#include "game/UnkCallback.h"
#include "game/cCharaStateBase.h"

namespace mercs {

class cMerceStateArrangeMove : public cCharaStateBase {
    MT_CLASS(cMerceStateArrangeMove)

    cMerceStateArrangeMove();
    virtual void vf18(uCharaBase* chara, u32 arg, const void* param);
    virtual void vf2C(uCharaBase* chara);
    virtual void vf30(uCharaBase* chara);
    virtual bool vf34(uCharaBase* chara);
    virtual void vf38(uCharaBase* chara);
    virtual void vf3C(uCharaBase* chara);
    virtual void vf40(uCharaBase* chara);
    virtual bool vf44(uCharaBase* chara);
    // The original has zero in the slot of vf48: nothing is known of its body.
    virtual void vf48();

    char unk10[0xc];
    f32 unk1C;
    char unk20[0xc];
    f32 unk2C;
    UnkCallback unk30;
    char unk3C[0xc];
    UnkCallback unk48;
    f32 unk54;
    u32 unk58;
    char unk5C[0x10];
    f32 unk6C;
    char unk70[0xc];
    f32 unk7C;
    char unk80[0xc];
    f32 unk8C;
    char unk90[0x24];
    f32 unkB4;
};

class cMerceStateArrangeMove_PatternA : public cMerceStateArrangeMove {
    MT_CLASS(cMerceStateArrangeMove_PatternA)

    virtual ~cMerceStateArrangeMove_PatternA();
    virtual void vf2C(uCharaBase* chara);
};

class cMerceStateArrangeMove_PatternB : public cMerceStateArrangeMove {
    MT_CLASS(cMerceStateArrangeMove_PatternB)

    virtual ~cMerceStateArrangeMove_PatternB();
    virtual void vf2C(uCharaBase* chara);
};

class cMerceStateArrangeMove_PatternC : public cMerceStateArrangeMove {
    MT_CLASS(cMerceStateArrangeMove_PatternC)

    virtual ~cMerceStateArrangeMove_PatternC();
    virtual void vf2C(uCharaBase* chara);
};

class cMerceStateArrangeMove_PatternD : public cMerceStateArrangeMove {
    MT_CLASS(cMerceStateArrangeMove_PatternD)

    virtual ~cMerceStateArrangeMove_PatternD();
    virtual void vf2C(uCharaBase* chara);
};

} // namespace mercs

#endif
