#include "game/uTreasureBoxC.h"

// Only declared: the values are the game's data.
extern const mercs::Unk004e8b24Entry DAT_008b46a8[6];

namespace mercs {

MT_NEW_INSTANCE(uTreasureBoxC)

uTreasureBoxC::~uTreasureBoxC() {
}

Unk004e8b24List uTreasureBoxC::vf70() const {
    Unk004e8b24List list;
    list.begin = DAT_008b46a8;
    list.end = DAT_008b46a8 + 6;
    return list;
}

u32 uTreasureBoxC::vfC0() {
    return 1;
}

} // namespace mercs
