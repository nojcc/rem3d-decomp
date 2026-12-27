#ifndef GAME_C_MERCE_GATLINGGUN_STATE_H
#define GAME_C_MERCE_GATLINGGUN_STATE_H

#include "game/cCharaStateBase.h"

namespace mercs {

class uMerceEnemy;

class cMerceGatlinggunState : public cCharaStateBase {
    MT_CLASS(cMerceGatlinggunState)

    virtual ~cMerceGatlinggunState();
    virtual void vf18(uCharaBase* chara, u32 arg, const void* param);

    uMerceEnemy* unk10;
    bool unk14;
    char unk15[0x13];
};

class cMerceGatlinggunStateTurn : public cMerceGatlinggunState {
    MT_CLASS(cMerceGatlinggunStateTurn)

    virtual ~cMerceGatlinggunStateTurn();
    virtual void vf18(uCharaBase* chara, u32 arg, const void* param);
};

} // namespace mercs

#endif
