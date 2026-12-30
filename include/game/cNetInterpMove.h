#ifndef GAME_C_NET_INTERP_MOVE_H
#define GAME_C_NET_INTERP_MOVE_H

#include "engine/MtObject.h"

namespace mercs {

// Probably moves a character between what the network tells of it. Only the members used are declared.
class cNetInterpMove : public MtObject {
    MT_CLASS(cNetInterpMove)

    virtual ~cNetInterpMove();
    void FUN_005065c0(u32 arg);
    void FUN_005069fc();
    void FUN_00506e9c();

    u8 unk04[0x80];
    u32 unk84; // flags
};

} // namespace mercs

#endif
