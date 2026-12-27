#ifndef ENGINE_MT_COLLISION_UTIL_H
#define ENGINE_MT_COLLISION_UTIL_H

#include "engine/MtObject.h"

namespace MtCollisionUtil {

class MtDtiObject : public MtObject {
    MT_CLASS(MtDtiObject)

    void setDtiID(u32 id);

    MtDTI* unk04; // the registration with the DtiID property's id
};

} // namespace MtCollisionUtil

#endif
