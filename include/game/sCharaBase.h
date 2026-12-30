#ifndef GAME_S_CHARA_BASE_H
#define GAME_S_CHARA_BASE_H

#include "engine/cSystem.h"

namespace mercs {

class uCharaBase;
template <class T> class Unk00899590;

// Only the members used are declared. Its constructor stores itself in the instance's pointer, a second vtable at
// 0x14 and the pointer's index at 0x18, so MtSingleton is not its base.
class sCharaBase : public cSystem {
    MT_CLASS(sCharaBase)

    uCharaBase* FUN_004ecb48(u32 no);                 // probably the character of a player's number
    void FUN_004ecbec(Unk00899590<uCharaBase>* link); // probably adds the link to a list

    char unk14[0x1c];
};

extern sCharaBase* DAT_008d5938;

} // namespace mercs

#endif
