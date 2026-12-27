#ifndef GAME_C_MERCE_CHAIN_SAW_STATE_H
#define GAME_C_MERCE_CHAIN_SAW_STATE_H

#include "engine/MtVector.h"
#include "game/cMerceState.h"

namespace mercs {

// What the states of the chainsaw Majini derive from.
class cMerceChainSawState : public cMerceState {
    MT_CLASS(cMerceChainSawState)

    cMerceChainSawState(u8 unk0C) : cMerceState(unk0C), unk0D(false) {
    }

    bool unk0D; // probably whether unk10 is looked at
    MtVector3 unk10;
};

class cMerceChainSawStateWait : public cMerceChainSawState {
    MT_CLASS(cMerceChainSawStateWait)

    cMerceChainSawStateWait() : cMerceChainSawState(1) {
    }
    virtual ~cMerceChainSawStateWait();
    virtual void vf18(uCharaBase* chara, u32 arg, const void* param);
    virtual void vf1C() {
    }
    virtual void vf20() {
    }
    virtual void vf24() {
    }
    virtual void vf28() {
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
    virtual void vf1C() {
    }
    virtual void vf20() {
    }
    virtual void vf24() {
    }
    virtual void vf28() {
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
    virtual void vf1C() {
    }
    virtual void vf20() {
    }
    virtual void vf24() {
    }
    virtual void vf28() {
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
    virtual void vf1C() {
    }
    virtual void vf20() {
    }
    virtual void vf24() {
    }
    virtual void vf28() {
    }
    virtual void vf2C(uCharaBase* chara);
    virtual void vf30(uCharaBase* chara) {
    }
};

} // namespace mercs

#endif
