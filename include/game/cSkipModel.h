#ifndef GAME_C_SKIP_MODEL_H
#define GAME_C_SKIP_MODEL_H

#include "engine/MtObject.h"

namespace mercs {

// A part of a character. Only the members used are declared; the names of the members and helpers are ours.
class cSkipModel : public MtObject {
    MT_CLASS(cSkipModel)

    void FUN_004ebc30();

    void setUnk04(bool value) { // the name is ours
        unk04 = value;
    }
    void reset() { // the name is ours
        unk04 = false;
        unk10 = false;
    }

    u8 unk04;
    char unk05[0xb];
    bool unk10;
    char unk11[3];
};

} // namespace mercs

#endif
