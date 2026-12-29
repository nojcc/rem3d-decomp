#ifndef GAME_C_STAGE_ADJUST_H
#define GAME_C_STAGE_ADJUST_H

#include "engine/MtObject.h"

namespace mercs {

// A part of a character. Only the members used are declared; the names of the members and setters are ours.
class cStageAdjust : public MtObject {
    MT_CLASS(cStageAdjust)

    void setUnk04(bool value);
    void setUnk71(bool value);
    void setUnk130(bool value);
    void putUnk130(bool value) { // the name is ours
        unk130 = value;
    }
    void putUnk70(bool value) { // the name is ours
        unk70 = value;
    }
    void putUnk71(bool value) { // the name is ours
        unk71 = value;
    }

    bool unk04;
    u8 unk05;
    u8 unk06;
    u8 unk07;
    char unk08[0x3c];
    u32 unk44;
    char unk48[0x28];
    bool unk70;
    u8 unk71;
    char unk72[2];
    u32 unk74; // bit 0: probably whether it is on the ground
    char unk78[0xb8];
    bool unk130;
    char unk131[0x17];
};

} // namespace mercs

#endif
