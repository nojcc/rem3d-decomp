#ifndef GAME_S_CHARA_BASE_H
#define GAME_S_CHARA_BASE_H

#include "engine/cSystem.h"
#include "game/Unk00899720.h"

namespace mercs {

class uCharaBase;
template <class T> class Unk00899590;

// Only the members used are declared.
class sCharaBase : public cSystem, public Unk00899720<sCharaBase> {
    MT_CLASS(sCharaBase)

    uCharaBase* FUN_004ecb48(u32 no);                 // probably the character of a player's number
    void FUN_004ecbec(Unk00899590<uCharaBase>* link); // probably adds the link to a list

    char unk1C[0x14];
};

} // namespace mercs

#endif
