#include "engine/MtCollisionUtil.h"

namespace MtCollisionUtil {

MT_NEW_INSTANCE(MtList)

void MtDtiObject::setDtiID(u32 id) {
    unk04 = FUN_00478c4c(id);
}

} // namespace MtCollisionUtil
