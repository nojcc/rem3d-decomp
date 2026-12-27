#ifndef GAME_C_MERCE_POPOKARIMU_STATE_H
#define GAME_C_MERCE_POPOKARIMU_STATE_H

#include "engine/MtVector.h"
#include "game/cMerceState.h"
#include "game/uMercePopokarimu.h"

namespace mercs {

extern const f32 DAT_008149e0; // probably the scale of it while it warps
extern f32 DAT_008ac6f8;
extern f32 DAT_008ac6fc;
extern f32 DAT_008ac700;
extern f32 DAT_008ac704;
extern f32 DAT_008ac708;

extern const f32 DAT_008ac6f0;
extern const f32 DAT_00814930[]; // probably how long it waits, by some level
extern f32 DAT_008ac69c;         // probably how near it stops running
extern f32 DAT_008ac6d0;         // probably how far ahead it strikes
extern f32 DAT_008ac6d4;         // probably how far to the side it strikes
extern f32 DAT_008ac6d8;         // probably the greatest height above the target
extern f32 DAT_008ac6dc;         // probably the least height above the target
extern f32 DAT_008ac6e0;         // the same four for the dive
extern f32 DAT_008ac6e4;
extern f32 DAT_008ac6e8;
extern f32 DAT_008ac6ec;
extern const f32 DAT_008149b4[]; // probably another time, by the same level

// What the states of Popokarimu derive from.
class cMercePopokarimuState : public cMerceState {
    MT_CLASS(cMercePopokarimuState)

    // What a command hands to a state it enters; the name is ours.
    struct Param {
        u32 unk00[2];
        MtVector3 unk08; // probably where the target is
        f32 unk18;       // probably the direction to face
        bool unk1C;
    };

    cMercePopokarimuState(u8 unk0C) : cMerceState(unk0C), unk0D(false) {
    }
    virtual void vf18(uCharaBase* chara, u32 arg, const void* param);
    // Probably picks the point it looks at and returns it.
    MtVector3 FUN_0052e694(uMercePopokarimu* enemy);

    bool unk0D; // probably whether unk10 is looked at
    MtVector3 unk10;
};

class cMercePopokarimuStateWait : public cMercePopokarimuState {
    MT_CLASS(cMercePopokarimuStateWait)

    cMercePopokarimuStateWait() : cMercePopokarimuState(1) {
    }
    virtual ~cMercePopokarimuStateWait();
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

class cMercePopokarimuStateWalkBgn : public cMercePopokarimuState {
    MT_CLASS(cMercePopokarimuStateWalkBgn)

    cMercePopokarimuStateWalkBgn() : cMercePopokarimuState(3) {
    }
    virtual ~cMercePopokarimuStateWalkBgn();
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

class cMercePopokarimuStateWalk : public cMercePopokarimuState {
    MT_CLASS(cMercePopokarimuStateWalk)

    cMercePopokarimuStateWalk() : cMercePopokarimuState(3) {
    }
    virtual ~cMercePopokarimuStateWalk();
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

class cMercePopokarimuStateWalkEnd : public cMercePopokarimuState {
    MT_CLASS(cMercePopokarimuStateWalkEnd)

    cMercePopokarimuStateWalkEnd() : cMercePopokarimuState(3) {
    }
    virtual ~cMercePopokarimuStateWalkEnd();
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

class cMercePopokarimuStateWalkStop : public cMercePopokarimuState {
    MT_CLASS(cMercePopokarimuStateWalkStop)

    cMercePopokarimuStateWalkStop() : cMercePopokarimuState(3) {
    }
    virtual ~cMercePopokarimuStateWalkStop();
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

class cMercePopokarimuStateRunBgn : public cMercePopokarimuState {
    MT_CLASS(cMercePopokarimuStateRunBgn)

    cMercePopokarimuStateRunBgn() : cMercePopokarimuState(3) {
    }
    virtual ~cMercePopokarimuStateRunBgn();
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

class cMercePopokarimuStateRun : public cMercePopokarimuState {
    MT_CLASS(cMercePopokarimuStateRun)

    cMercePopokarimuStateRun() : cMercePopokarimuState(3) {
    }
    virtual ~cMercePopokarimuStateRun();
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

class cMercePopokarimuStateRunEnd : public cMercePopokarimuState {
    MT_CLASS(cMercePopokarimuStateRunEnd)

    cMercePopokarimuStateRunEnd() : cMercePopokarimuState(3) {
    }
    virtual ~cMercePopokarimuStateRunEnd();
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

class cMercePopokarimuStateStamp : public cMercePopokarimuState {
    MT_CLASS(cMercePopokarimuStateStamp)

    cMercePopokarimuStateStamp() : cMercePopokarimuState(3) {
    }
    virtual ~cMercePopokarimuStateStamp();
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

class cMercePopokarimuStateTurn : public cMercePopokarimuState {
    MT_CLASS(cMercePopokarimuStateTurn)

    cMercePopokarimuStateTurn() : cMercePopokarimuState(3) {
    }
    virtual ~cMercePopokarimuStateTurn();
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

class cMercePopokarimuStateThreat : public cMercePopokarimuState {
    MT_CLASS(cMercePopokarimuStateThreat)

    cMercePopokarimuStateThreat() : cMercePopokarimuState(3) {
    }
    virtual ~cMercePopokarimuStateThreat();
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

class cMercePopokarimuStateTakeOff : public cMercePopokarimuState {
    MT_CLASS(cMercePopokarimuStateTakeOff)

    cMercePopokarimuStateTakeOff() : cMercePopokarimuState(3) {
    }
    virtual ~cMercePopokarimuStateTakeOff();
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

class cMercePopokarimuStateFly : public cMercePopokarimuState {
    MT_CLASS(cMercePopokarimuStateFly)

    cMercePopokarimuStateFly() : cMercePopokarimuState(3) {
    }
    virtual ~cMercePopokarimuStateFly();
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

class cMercePopokarimuStateLand : public cMercePopokarimuState {
    MT_CLASS(cMercePopokarimuStateLand)

    cMercePopokarimuStateLand() : cMercePopokarimuState(3) {
    }
    virtual ~cMercePopokarimuStateLand();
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

class cMercePopokarimuStateAtckArm : public cMercePopokarimuState {
    MT_CLASS(cMercePopokarimuStateAtckArm)

    cMercePopokarimuStateAtckArm() : cMercePopokarimuState(5) {
    }
    virtual ~cMercePopokarimuStateAtckArm();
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

    bool unk20; // whether the hit was made
};

class cMercePopokarimuStateAtckJump : public cMercePopokarimuState {
    MT_CLASS(cMercePopokarimuStateAtckJump)

    cMercePopokarimuStateAtckJump() : cMercePopokarimuState(6) {
    }
    virtual ~cMercePopokarimuStateAtckJump();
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

    f32 unk20; // the height it jumped from
};

class cMercePopokarimuStateAtckDash : public cMercePopokarimuState {
    MT_CLASS(cMercePopokarimuStateAtckDash)

    cMercePopokarimuStateAtckDash() : cMercePopokarimuState(6) {
    }
    virtual ~cMercePopokarimuStateAtckDash();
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

    bool unk20;
    bool unk21; // probably whether it goes on until the floor is left
    char unk22[6];
};

class cMercePopokarimuStateAtckDive : public cMercePopokarimuState {
    MT_CLASS(cMercePopokarimuStateAtckDive)

    cMercePopokarimuStateAtckDive() : cMercePopokarimuState(6) {
    }
    virtual ~cMercePopokarimuStateAtckDive();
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

    bool unk20;
    bool unk21;
    char unk22[6];
};

class cMercePopokarimuStateDamage : public cMercePopokarimuState {
    MT_CLASS(cMercePopokarimuStateDamage)

    cMercePopokarimuStateDamage() : cMercePopokarimuState(9) {
    }
    virtual ~cMercePopokarimuStateDamage();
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

class cMercePopokarimuStateToDown : public cMercePopokarimuState {
    MT_CLASS(cMercePopokarimuStateToDown)

    cMercePopokarimuStateToDown() : cMercePopokarimuState(9) {
    }
    virtual ~cMercePopokarimuStateToDown();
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

class cMercePopokarimuStateDown : public cMercePopokarimuState {
    MT_CLASS(cMercePopokarimuStateDown)

    cMercePopokarimuStateDown() : cMercePopokarimuState(9) {
    }
    virtual ~cMercePopokarimuStateDown();
    virtual void vf18(uCharaBase* chara, u32 arg, const void* param);
    virtual void vf1C(uCharaBase*) {
    }
    virtual void vf20(uCharaBase*) {
    }
    virtual void vf24(uCharaBase*) {
    }
    virtual void vf28(uCharaBase*) {
    }
    virtual void vf2C(uCharaBase* chara) {
    }
    virtual void vf30(uCharaBase* chara) {
    }
};

class cMercePopokarimuStateGetup : public cMercePopokarimuState {
    MT_CLASS(cMercePopokarimuStateGetup)

    cMercePopokarimuStateGetup() : cMercePopokarimuState(3) {
    }
    virtual ~cMercePopokarimuStateGetup();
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

class cMercePopokarimuStateDmgFall : public cMercePopokarimuState {
    MT_CLASS(cMercePopokarimuStateDmgFall)

    cMercePopokarimuStateDmgFall() : cMercePopokarimuState(9) {
    }
    virtual ~cMercePopokarimuStateDmgFall();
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

class cMercePopokarimuStateDie : public cMercePopokarimuState {
    MT_CLASS(cMercePopokarimuStateDie)

    cMercePopokarimuStateDie() : cMercePopokarimuState(11) {
    }
    virtual ~cMercePopokarimuStateDie();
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

    char unk20[8];
};

class cMercePopokarimuStateWarpIn : public cMercePopokarimuState {
    MT_CLASS(cMercePopokarimuStateWarpIn)

    cMercePopokarimuStateWarpIn() : cMercePopokarimuState(4) {
    }
    virtual ~cMercePopokarimuStateWarpIn();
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

    f32 unk20; // probably how long this step lasts
    f32 unk24; // the scale it goes to
    f32 unk28; // the scale it started with
    f32 unk2C; // how much the scale changes a frame
    f32 unk30; // how long the change still takes
    char unk34[4];
};

class cMercePopokarimuStateWarpOut : public cMercePopokarimuState {
    MT_CLASS(cMercePopokarimuStateWarpOut)

    cMercePopokarimuStateWarpOut() : cMercePopokarimuState(4) {
    }
    virtual ~cMercePopokarimuStateWarpOut();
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

    f32 unk20; // probably how long this step lasts
    f32 unk24; // the scale it goes to
    f32 unk28; // the scale it started with
    f32 unk2C; // how much the scale changes a frame
    f32 unk30; // how long the change still takes
    char unk34[4];
};

} // namespace mercs

#endif
