#ifndef GAME_C_OBJECT_ADJUST_H
#define GAME_C_OBJECT_ADJUST_H

#include "engine/MtObject.h"

namespace mercs {

// A part of a character. Only the members used are declared.
class cObjectAdjust : public MtObject {
    MT_CLASS(cObjectAdjust)

    void FUN_005e9270(bool flag, f32 value);

    char unk04[0x54];
    u8 unk58; // the flag FUN_005e9270 was last given
    char unk59[0x237];
};

} // namespace mercs

#endif
