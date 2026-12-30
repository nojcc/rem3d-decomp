#ifndef GAME_GRAPPLED_STATE_BASE_H
#define GAME_GRAPPLED_STATE_BASE_H

#include "game/cCharaStateBase.h"

namespace mercs {

// The base of the states of a player that an enemy holds. Only the members used are declared.
class GrappledStateBase : public cCharaStateBase {
    MT_CLASS(GrappledStateBase)

    GrappledStateBase();
    virtual void vf18(uCharaBase* chara, u32 arg, const void* param);
    virtual void vf30(uCharaBase* chara);

    char unk10[0xc];
};

} // namespace mercs

#endif
