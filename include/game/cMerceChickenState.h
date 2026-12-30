#ifndef GAME_C_MERCE_CHICKEN_STATE_H
#define GAME_C_MERCE_CHICKEN_STATE_H

#include "game/UnkHalf.h"
#include "game/cMerceState.h"
#include "game/uMerceChicken.h"

namespace mercs {

// What the states of the chicken derive from.
class cMerceChickenState : public cMerceState {
    MT_CLASS(cMerceChickenState)

    // What a command hands to a state it enters; the name is ours.
    struct Param {
        u32 unk00;
        UnkHalfVector3 unk04; // probably where the chicken is
        UnkHalf unk0A;        // probably the direction it faces
    };

    cMerceChickenState(u8 unk0C) : cMerceState(unk0C) {
    }
    virtual void vf18(uCharaBase* chara, u32 arg, const void* param);

    f32 unk10; // probably a timer
};

class cMerceChickenStateWait : public cMerceChickenState {
    MT_CLASS(cMerceChickenStateWait)

    cMerceChickenStateWait() : cMerceChickenState(1) {
    }
    virtual ~cMerceChickenStateWait();
    virtual void vf18(uCharaBase* chara, u32 arg, const void* param);
    virtual void vf2C(uCharaBase* chara);
    virtual void vf30(uCharaBase* chara) {
    }
};

class cMerceChickenStateMove : public cMerceChickenState {
    MT_CLASS(cMerceChickenStateMove)

    cMerceChickenStateMove() : cMerceChickenState(3), unk14(0), unk18(0.0f) {
    }
    virtual ~cMerceChickenStateMove();
    virtual void vf18(uCharaBase* chara, u32 arg, const void* param);
    virtual void vf2C(uCharaBase* chara);
    virtual void vf30(uCharaBase* chara) {
    }

    s32 unk14; // the number of times the motion still ends
    f32 unk18;
};

class cMerceChickenStateEscape : public cMerceChickenState {
    MT_CLASS(cMerceChickenStateEscape)

    cMerceChickenStateEscape() : cMerceChickenState(3) {
    }
    virtual ~cMerceChickenStateEscape();
    virtual void vf18(uCharaBase* chara, u32 arg, const void* param);
    virtual void vf2C(uCharaBase* chara);
    virtual void vf30(uCharaBase* chara) {
    }
};

class cMerceChickenStateJump : public cMerceChickenState {
    MT_CLASS(cMerceChickenStateJump)

    cMerceChickenStateJump() : cMerceChickenState(4) {
    }
    virtual ~cMerceChickenStateJump();
    virtual void vf18(uCharaBase* chara, u32 arg, const void* param);
    virtual void vf2C(uCharaBase* chara);
    virtual void vf30(uCharaBase* chara);
};

class cMerceChickenStateDie : public cMerceChickenState {
    MT_CLASS(cMerceChickenStateDie)

    cMerceChickenStateDie() : cMerceChickenState(11) {
    }
    virtual ~cMerceChickenStateDie();
    virtual void vf18(uCharaBase* chara, u32 arg, const void* param);
    virtual void vf2C(uCharaBase* chara);
    virtual void vf30(uCharaBase* chara) {
    }

    f32 unk14;       // probably how long it shrinks
    MtVector3 unk18; // the scale it died with
};

class cMerceChickenStateDieAir : public cMerceChickenState {
    MT_CLASS(cMerceChickenStateDieAir)

    cMerceChickenStateDieAir() : cMerceChickenState(11) {
    }
    virtual ~cMerceChickenStateDieAir();
    virtual void vf18(uCharaBase* chara, u32 arg, const void* param);
    virtual void vf2C(uCharaBase* chara);
    virtual void vf30(uCharaBase* chara) {
    }

    f32 unk14;       // probably how long it shrinks
    MtVector3 unk18; // the scale it died with
};

} // namespace mercs

#endif
