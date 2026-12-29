#ifndef GAME_C_MERCE_CHAIN_SAW_STATE_H
#define GAME_C_MERCE_CHAIN_SAW_STATE_H

#include "game/UnkCallback.h"
#include "engine/MtVector.h"
#include "game/cMerceState.h"
#include "game/cNeckControl.h"
#include "game/uMerceChainSaw.h"

namespace mercs {

extern u32 DAT_00814594[]; // IDs
extern u32 DAT_008145a8;   // how many of them there are

// What the states of the chainsaw Majini derive from.
class cMerceChainSawState : public cMerceState {
    MT_CLASS(cMerceChainSawState)

    // What a state is entered with; the names are ours.
    struct Param {
        u32 unk00[2];
        MtVector3 unk08; // probably where the target is
        f32 unk18;       // probably the direction to face
        bool unk1C;
        bool unk1D;
    };
    // What a damage state is entered with; the name is ours.
    struct DmgParam {
        u32 unk00;
        bool unk04;
    };

    cMerceChainSawState(u8 unk0C) : cMerceState(unk0C), unk0D(false) {
    }
    // Probably picks the point the enemy looks at, hands it to the enemy and returns it.
    MtVector3 FUN_0051ce9c(uMerceEnemy* enemy);

    bool unk0D; // probably whether unk10 is looked at
    MtVector3 unk10;
};

class cMerceChainSawStateWait : public cMerceChainSawState {
    MT_CLASS(cMerceChainSawStateWait)

    cMerceChainSawStateWait() : cMerceChainSawState(1) {
    }
    virtual ~cMerceChainSawStateWait();
    virtual void vf18(uCharaBase* chara, u32 arg, const void* param);
    virtual void vf1C(uCharaBase*) {
    }
    virtual void vf20(uCharaBase*) {
    }
    virtual void vf24(uCharaBase*) {
    }
    virtual void vf28(uCharaBase*) {
    }
    virtual void vf2C(uCharaBase* chara);
    virtual void vf30(uCharaBase* chara) {
    }

    f32 unk20;
};

class cMerceChainSawStateWalk : public cMerceChainSawState {
    MT_CLASS(cMerceChainSawStateWalk)

    cMerceChainSawStateWalk() : cMerceChainSawState(3) {
    }
    virtual ~cMerceChainSawStateWalk();
    virtual void vf18(uCharaBase* chara, u32 arg, const void* param);
    virtual void vf1C(uCharaBase*) {
    }
    virtual void vf20(uCharaBase*) {
    }
    virtual void vf24(uCharaBase*) {
    }
    virtual void vf28(uCharaBase*) {
    }
    virtual void vf2C(uCharaBase* chara);
    virtual void vf30(uCharaBase* chara) {
    }
};

class cMerceChainSawStateTurn : public cMerceChainSawState {
    MT_CLASS(cMerceChainSawStateTurn)

    cMerceChainSawStateTurn() : cMerceChainSawState(3) {
    }
    virtual ~cMerceChainSawStateTurn();
    virtual void vf18(uCharaBase* chara, u32 arg, const void* param);
    virtual void vf1C(uCharaBase*) {
    }
    virtual void vf20(uCharaBase*) {
    }
    virtual void vf24(uCharaBase*) {
    }
    virtual void vf28(uCharaBase*) {
    }
    virtual void vf2C(uCharaBase* chara);
    virtual void vf30(uCharaBase* chara) {
    }
};

class cMerceChainSawStateGetUp : public cMerceChainSawState {
    MT_CLASS(cMerceChainSawStateGetUp)

    cMerceChainSawStateGetUp() : cMerceChainSawState(3) {
    }
    virtual ~cMerceChainSawStateGetUp();
    virtual void vf18(uCharaBase* chara, u32 arg, const void* param);
    virtual void vf1C(uCharaBase*) {
    }
    virtual void vf20(uCharaBase*) {
    }
    virtual void vf24(uCharaBase*) {
    }
    virtual void vf28(uCharaBase*) {
    }
    virtual void vf2C(uCharaBase* chara);
    virtual void vf30(uCharaBase* chara) {
    }
};

class cMerceChainSawStateRun : public cMerceChainSawState {
    MT_CLASS(cMerceChainSawStateRun)

    cMerceChainSawStateRun() : cMerceChainSawState(3) {
    }
    virtual ~cMerceChainSawStateRun();
    virtual void vf18(uCharaBase* chara, u32 arg, const void* param);
    virtual void vf1C(uCharaBase*) {
    }
    virtual void vf20(uCharaBase*) {
    }
    virtual void vf24(uCharaBase*) {
    }
    virtual void vf28(uCharaBase*) {
    }
    virtual void vf2C(uCharaBase* chara);
    virtual void vf30(uCharaBase* chara) {
        static_cast<uMerceEnemy*>(chara)->unkE88.FUN_005e3ecc();
    }
};

class cMerceChainSawStateAtkCut : public cMerceChainSawState {
    MT_CLASS(cMerceChainSawStateAtkCut)

    cMerceChainSawStateAtkCut() : cMerceChainSawState(5) {
    }
    virtual ~cMerceChainSawStateAtkCut();
    virtual void vf18(uCharaBase* chara, u32 arg, const void* param);
    virtual void vf1C(uCharaBase*) {
    }
    virtual void vf20(uCharaBase*) {
    }
    virtual void vf24(uCharaBase*) {
    }
    virtual void vf28(uCharaBase*) {
    }
    virtual void vf2C(uCharaBase* chara);
    virtual void vf30(uCharaBase* chara) {
        static_cast<uMerceChainSaw*>(chara)->unk1394 = 0;
    }

    f32 unk20; // probably the time left
};

class cMerceChainSawStateAtkTurnCut : public cMerceChainSawState {
    MT_CLASS(cMerceChainSawStateAtkTurnCut)

    cMerceChainSawStateAtkTurnCut() : cMerceChainSawState(5) {
    }
    virtual ~cMerceChainSawStateAtkTurnCut();
    virtual void vf18(uCharaBase* chara, u32 arg, const void* param);
    virtual void vf1C(uCharaBase*) {
    }
    virtual void vf20(uCharaBase*) {
    }
    virtual void vf24(uCharaBase*) {
    }
    virtual void vf28(uCharaBase*) {
    }
    virtual void vf2C(uCharaBase* chara);
    virtual void vf30(uCharaBase* chara) {
        static_cast<uMerceChainSaw*>(chara)->unk1394 = 0;
    }

    f32 unk20;
};

class cMerceChainSawStateAtkCritical : public cMerceChainSawState {
    MT_CLASS(cMerceChainSawStateAtkCritical)

    cMerceChainSawStateAtkCritical() : cMerceChainSawState(7) {
    }
    virtual ~cMerceChainSawStateAtkCritical();
    virtual void vf18(uCharaBase* chara, u32 arg, const void* param);
    virtual void vf1C(uCharaBase*) {
    }
    virtual void vf20(uCharaBase*) {
    }
    virtual void vf24(uCharaBase*) {
    }
    virtual void vf28(uCharaBase*) {
    }
    virtual void vf2C(uCharaBase* chara);
    virtual void vf30(uCharaBase* chara) {
        static_cast<uMerceChainSaw*>(chara)->unk1394 = 0;
    }
};

class cMerceChainSawStateDmg : public cMerceChainSawState {
    MT_CLASS(cMerceChainSawStateDmg)

    cMerceChainSawStateDmg() : cMerceChainSawState(9) {
    }
    virtual ~cMerceChainSawStateDmg();
    virtual void vf18(uCharaBase* chara, u32 arg, const void* param);
    virtual void vf1C(uCharaBase*) {
    }
    virtual void vf20(uCharaBase*) {
    }
    virtual void vf24(uCharaBase*) {
    }
    virtual void vf28(uCharaBase*) {
    }
    virtual void vf2C(uCharaBase* chara);
    virtual void vf30(uCharaBase* chara) {
    }
};

class cMerceChainSawStateDmgStagger : public cMerceChainSawState {
    MT_CLASS(cMerceChainSawStateDmgStagger)

    cMerceChainSawStateDmgStagger() : cMerceChainSawState(9) {
    }
    virtual ~cMerceChainSawStateDmgStagger();
    virtual void vf18(uCharaBase* chara, u32 arg, const void* param);
    virtual void vf1C(uCharaBase*) {
    }
    virtual void vf20(uCharaBase*) {
    }
    virtual void vf24(uCharaBase*) {
    }
    virtual void vf28(uCharaBase*) {
    }
    virtual void vf2C(uCharaBase* chara);
    virtual void vf30(uCharaBase* chara) {
        static_cast<uMerceEnemy*>(chara)->FUN_004faac8();
    }

    f32 unk20;
};

class cMerceChainSawStateDie : public cMerceChainSawState {
    MT_CLASS(cMerceChainSawStateDie)

    cMerceChainSawStateDie() : cMerceChainSawState(11) {
    }
    virtual ~cMerceChainSawStateDie();
    virtual void vf18(uCharaBase* chara, u32 arg, const void* param);
    virtual void vf1C(uCharaBase*) {
    }
    virtual void vf20(uCharaBase*) {
    }
    virtual void vf24(uCharaBase*) {
    }
    virtual void vf28(uCharaBase*) {
    }
    virtual void vf2C(uCharaBase* chara);
    virtual void vf30(uCharaBase* chara) {
    }

    f32 unk20; // probably the time left
};

class cMerceChainSawStateDieLie : public cMerceChainSawState {
    MT_CLASS(cMerceChainSawStateDieLie)

    cMerceChainSawStateDieLie() : cMerceChainSawState(9) {
    }
    virtual ~cMerceChainSawStateDieLie();
    virtual void vf18(uCharaBase* chara, u32 arg, const void* param);
    virtual void vf1C(uCharaBase*) {
    }
    virtual void vf20(uCharaBase*) {
    }
    virtual void vf24(uCharaBase*) {
    }
    virtual void vf28(uCharaBase*) {
    }
    virtual void vf2C(uCharaBase* chara);
    virtual void vf30(uCharaBase* chara) {
        chara->mDamageCollision->FUN_005ed954(true);
    }

    f32 unk20; // probably the time left
};

class cMerceChainSawStateDieBomb : public cMerceChainSawState {
    MT_CLASS(cMerceChainSawStateDieBomb)

    cMerceChainSawStateDieBomb() : cMerceChainSawState(9) {
    }
    virtual ~cMerceChainSawStateDieBomb();
    virtual void vf18(uCharaBase* chara, u32 arg, const void* param);
    virtual void vf1C(uCharaBase*) {
    }
    virtual void vf20(uCharaBase*) {
    }
    virtual void vf24(uCharaBase*) {
    }
    virtual void vf28(uCharaBase*) {
    }
    virtual void vf2C(uCharaBase* chara);
    virtual void vf30(uCharaBase* chara) {
    }

    f32 unk20; // probably the time left
};

class cMerceChainSawStateDmgActBtn : public cMerceChainSawState {
    MT_CLASS(cMerceChainSawStateDmgActBtn)

    cMerceChainSawStateDmgActBtn() : cMerceChainSawState(9) {
    }
    virtual ~cMerceChainSawStateDmgActBtn();
    virtual void vf18(uCharaBase* chara, u32 arg, const void* param);
    virtual void vf1C(uCharaBase*) {
    }
    virtual void vf20(uCharaBase*) {
    }
    virtual void vf24(uCharaBase*) {
    }
    virtual void vf28(uCharaBase*) {
    }
    virtual void vf2C(uCharaBase* chara);
    virtual void vf30(uCharaBase* chara) {
        static_cast<uMerceEnemy*>(chara)->FUN_004faac8();
    }
};

class cMerceChainSawStateAtkRanbu : public cMerceChainSawState {
    MT_CLASS(cMerceChainSawStateAtkRanbu)

    cMerceChainSawStateAtkRanbu() : cMerceChainSawState(6) {
    }
    virtual ~cMerceChainSawStateAtkRanbu();
    virtual void vf18(uCharaBase* chara, u32 arg, const void* param);
    virtual void vf1C(uCharaBase*) {
    }
    virtual void vf20(uCharaBase*) {
    }
    virtual void vf24(uCharaBase*) {
    }
    virtual void vf28(uCharaBase*) {
    }
    virtual void vf2C(uCharaBase* chara);
    virtual void vf30(uCharaBase* chara) {
        static_cast<uMerceEnemy*>(chara)->unkE88.FUN_005e3ecc();
    }
};

class cMerceChainSawStateAtkCutDown : public cMerceChainSawState {
    MT_CLASS(cMerceChainSawStateAtkCutDown)

    cMerceChainSawStateAtkCutDown() : cMerceChainSawState(5) {
    }
    virtual ~cMerceChainSawStateAtkCutDown();
    virtual void vf18(uCharaBase* chara, u32 arg, const void* param);
    virtual void vf1C(uCharaBase*) {
    }
    virtual void vf20(uCharaBase*) {
    }
    virtual void vf24(uCharaBase*) {
    }
    virtual void vf28(uCharaBase*) {
    }
    virtual void vf2C(uCharaBase* chara);
    virtual void vf30(uCharaBase* chara);
};

class cMerceChainSawStateAtkCutting : public cMerceChainSawState {
    MT_CLASS(cMerceChainSawStateAtkCutting)

    cMerceChainSawStateAtkCutting() : cMerceChainSawState(7) {
    }
    virtual ~cMerceChainSawStateAtkCutting();
    virtual void vf18(uCharaBase* chara, u32 arg, const void* param);
    virtual void vf1C(uCharaBase*) {
    }
    virtual void vf20(uCharaBase*) {
    }
    virtual void vf24(uCharaBase*) {
    }
    virtual void vf28(uCharaBase*) {
    }
    virtual void vf2C(uCharaBase* chara);
    virtual void vf30(uCharaBase* chara);
};

class cMerceChainSawStateJump : public cMerceChainSawState {
    MT_CLASS(cMerceChainSawStateJump)

    cMerceChainSawStateJump() : cMerceChainSawState(4) {
    }
    virtual ~cMerceChainSawStateJump();
    virtual void vf18(uCharaBase* chara, u32 arg, const void* param);
    virtual void vf1C(uCharaBase*) {
    }
    virtual void vf20(uCharaBase*) {
    }
    virtual void vf24(uCharaBase*) {
    }
    virtual void vf28(uCharaBase*) {
    }
    virtual void vf2C(uCharaBase* chara);
    virtual void vf30(uCharaBase* chara);

    MtVector3 unk20;
    MtVector3 unk30;
    UnkCallback unk40;
    char unk4C[0xc];
    UnkCallback unk58;
    f32 unk64; // the height the state was entered at
};

class cMerceChainSawStateSideJump : public cMerceChainSawState {
    MT_CLASS(cMerceChainSawStateSideJump)

    cMerceChainSawStateSideJump() : cMerceChainSawState(4) {
    }
    virtual ~cMerceChainSawStateSideJump();
    virtual void vf18(uCharaBase* chara, u32 arg, const void* param);
    virtual void vf1C(uCharaBase*) {
    }
    virtual void vf20(uCharaBase*) {
    }
    virtual void vf24(uCharaBase*) {
    }
    virtual void vf28(uCharaBase*) {
    }
    virtual void vf2C(uCharaBase* chara);
    virtual void vf30(uCharaBase* chara);

    f32 unk20; // the height the state was entered at
};

class cMerceChainSawStateJumpDown : public cMerceChainSawState {
    MT_CLASS(cMerceChainSawStateJumpDown)

    cMerceChainSawStateJumpDown() : cMerceChainSawState(4) {
    }
    virtual ~cMerceChainSawStateJumpDown();
    virtual void vf18(uCharaBase* chara, u32 arg, const void* param);
    virtual void vf1C(uCharaBase*) {
    }
    virtual void vf20(uCharaBase*) {
    }
    virtual void vf24(uCharaBase*) {
    }
    virtual void vf28(uCharaBase*) {
    }
    virtual void vf2C(uCharaBase* chara);
    virtual void vf30(uCharaBase* chara);

    MtVector3 unk20;
    MtVector3 unk30;
    UnkCallback unk40;
    char unk4C[0xc];
    UnkCallback unk58;
    f32 unk64; // the height the state was entered at
};

class cMerceChainSawStateOver1m : public cMerceChainSawState {
    MT_CLASS(cMerceChainSawStateOver1m)

    cMerceChainSawStateOver1m() : cMerceChainSawState(4) {
    }
    virtual ~cMerceChainSawStateOver1m();
    virtual void vf18(uCharaBase* chara, u32 arg, const void* param);
    virtual void vf1C(uCharaBase*) {
    }
    virtual void vf20(uCharaBase*) {
    }
    virtual void vf24(uCharaBase*) {
    }
    virtual void vf28(uCharaBase*) {
    }
    virtual void vf2C(uCharaBase* chara);
    virtual void vf30(uCharaBase* chara);

    MtVector3 unk20;
    MtVector3 unk30;
    UnkCallback unk40;
    char unk4C[0xc];
    UnkCallback unk58;
    f32 unk64; // the height the state was entered at
};

class cMerceChainSawStateOverFence : public cMerceChainSawState {
    MT_CLASS(cMerceChainSawStateOverFence)

    cMerceChainSawStateOverFence() : cMerceChainSawState(4) {
    }
    virtual ~cMerceChainSawStateOverFence();
    virtual void vf18(uCharaBase* chara, u32 arg, const void* param);
    virtual void vf1C(uCharaBase*) {
    }
    virtual void vf20(uCharaBase*) {
    }
    virtual void vf24(uCharaBase*) {
    }
    virtual void vf28(uCharaBase*) {
    }
    virtual void vf2C(uCharaBase* chara);
    virtual void vf30(uCharaBase* chara);

    MtVector3 unk20;
    MtVector3 unk30;
    UnkCallback unk40;
    char unk4C[0xc];
    UnkCallback unk58;
    f32 unk64; // the height the state was entered at
};

} // namespace mercs

#endif
