#ifndef GAME_C_ACTION_COMMAND_H
#define GAME_C_ACTION_COMMAND_H

#include "game/uActionIcon.h"

namespace mercs {

// What FUN_0049d4ec gives; only the members used are declared.
struct Unk0049d4ec {
    char unk00[0x20];
    MtVector3 unk20; // probably where it is shown
    f32 unk30;       // probably how far above
};

// Only the members used are declared; the setter's name is ours.
class cActionCommand : public MtObject {
    MT_CLASS(cActionCommand)

    cActionCommand();
    virtual ~cActionCommand();

    bool isUnk05Below2() const { // the name is ours
        return unk05 == 0 || unk05 == 1;
    }

    void FUN_0049bebc();
    void showIcon(u32 id, bool flag) { // the name is ours
        unk8C->FUN_0049ad10(id, flag);
    }
    void FUN_0049cf98(u32 button, u32 arg2);
    void FUN_0049c7e8(u16 no, f32 arg2); // sets unk0C and the number after it
    Unk0049d4ec* FUN_0049d4ec(u32 no, f32 arg2);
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
