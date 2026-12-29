#ifndef GAME_C_FIGHT_COLLISION_H
#define GAME_C_FIGHT_COLLISION_H

#include "engine/MtObject.h"

namespace mercs {

// One of what a cFightCollision holds; its class is unknown.
struct Unk005ed758 {
    char unk00[0xe9];
    u8 unkE9;
    u8 unkEA;
    char unkEB[0x246];
    u8 unk331;
};

// A part of a character. Only the members used are declared.
class cFightCollision : public MtObject {
    MT_CLASS(cFightCollision)

    void FUN_005ed954(bool on);
    Unk005ed758* FUN_005ed758(u32 id);

    char unk04[0x14];
    u8 unk18; // what FUN_005ed954 was last given
    char unk19[3];
};

} // namespace mercs

#endif
