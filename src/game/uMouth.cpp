#include "game/uMouth.h"

extern const mercs::Unk004e8b24Entry DAT_008abd10[7];

namespace mercs {

MT_NEW_INSTANCE(uMouth)

Unk004e8b24List uMouth::vf70() const {
    Unk004e8b24List list;
    list.set(DAT_008abd10);
    return list;
}

} // namespace mercs
