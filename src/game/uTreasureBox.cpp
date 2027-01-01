#include "game/uTreasureBox.h"

// Only declared: the values are the game's data.
extern const mercs::Unk004e8b24Entry DAT_008b4658[6];

namespace mercs {

MT_NEW_INSTANCE(uTreasureBox)

uTreasureBox::~uTreasureBox() {
}

Unk004e8b24List uTreasureBox::vf70() const {
    Unk004e8b24List list;
    list.begin = DAT_008b4658;
    list.end = DAT_008b4658 + 6;
    return list;
}

u32 uTreasureBox::vfC0() {
    return 0;
}

} // namespace mercs
