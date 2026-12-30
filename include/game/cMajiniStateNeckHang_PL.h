#ifndef GAME_C_MAJINI_STATE_NECK_HANG_PL_H
#define GAME_C_MAJINI_STATE_NECK_HANG_PL_H

#include "game/GrappledStateBase.h"

namespace mercs {

// The state of a player a majini holds by the neck.
class cMajiniStateNeckHang_PL : public GrappledStateBase {
    MT_CLASS(cMajiniStateNeckHang_PL)

    cMajiniStateNeckHang_PL();
    virtual ~cMajiniStateNeckHang_PL();
    virtual void vf18(uCharaBase* chara, u32 arg, const void* param);
    virtual void vf30(uCharaBase* chara);
};

} // namespace mercs

#endif
