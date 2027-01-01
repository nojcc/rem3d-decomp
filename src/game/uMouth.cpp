#include "game/uMouth.h"

// Only declared: the values are the game's data.
extern const mercs::Unk004e8b24Entry DAT_008abd10[7];

namespace mercs {

MT_NEW_INSTANCE(uMouth)

Unk004e8b24List uMouth::vf70() const {
    Unk004e8b24List list;
    list.begin = DAT_008abd10;
    list.end = DAT_008abd10 + 7;
    return list;
}

} // namespace mercs
