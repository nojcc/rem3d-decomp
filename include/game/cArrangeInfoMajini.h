#ifndef GAME_C_ARRANGE_INFO_MAJINI_H
#define GAME_C_ARRANGE_INFO_MAJINI_H

#include "engine/MtObject.h"

namespace mercs {

class cArrangeInfoBase : public MtObject {
    MT_CLASS(cArrangeInfoBase)
};

class cArrangeInfoEnemy : public cArrangeInfoBase {
    MT_CLASS(cArrangeInfoEnemy)

    char unk04[0x64];
};

class cArrangeInfoMajini : public cArrangeInfoEnemy {
    MT_CLASS(cArrangeInfoMajini)

    cArrangeInfoMajini();

    char unk68[0x18];
};

} // namespace mercs

#endif
