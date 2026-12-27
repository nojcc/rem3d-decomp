#ifndef GAME_R_SWITCH_PARTS_H
#define GAME_R_SWITCH_PARTS_H

#include "engine/cResource.h"

namespace mercs {

// 120 bytes. Its members and functions are not written yet.
class rSwitchParts : public cResource {
    MT_CLASS(rSwitchParts)

    // Probably the bit set of the parts that the set with this crc turns on. The name is ours.
    u32* FUN_006fdae8(u32 crc) const;

    char unk60[0x18];
};

} // namespace mercs

#endif
