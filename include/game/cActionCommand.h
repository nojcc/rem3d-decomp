#ifndef GAME_C_ACTION_COMMAND_H
#define GAME_C_ACTION_COMMAND_H

#include "game/uActionIcon.h"

namespace mercs {

// Only the members used are declared; the setter's name is ours.
class cActionCommand : public MtObject {
    MT_CLASS(cActionCommand)

    cActionCommand();
    virtual ~cActionCommand();

    bool isUnk05Below2() const { // the name is ours
        return unk05 == 0 || unk05 == 1;
    }

    void FUN_0049bebc();
    virtual void vf18();
    virtual void vf1C();

    void setUnk0C(u16 value) { // the name is ours
        unk0C = value;
    }

    u8 unk04;
    u8 unk05;
    char unk06[2];
    u32 unk08; // flags
    u16 unk0C;
    char unk0E[6];
    f32 unk14; // probably how near what it is for is
    char unk18[0x74];
    uActionIcon* unk8C;
    char unk90[0x14];
};

} // namespace mercs

#endif
