#ifndef ENGINE_MT_COLLISION_UTIL_H
#define ENGINE_MT_COLLISION_UTIL_H

#include "engine/MtObject.h"

namespace MtCollisionUtil {

class MtDtiObject : public MtObject {
    MT_CLASS(MtDtiObject)

    MtDtiObject();

    void FUN_0023f57c(u32 id); // sets the property "DtiID"

    MtDTI* unk04; // the registration with the DtiID property's id
};

class MtList : public MtObject {
    MT_CLASS(MtList)

    virtual void vf10(MtPropertyList* list);

    MtList() : unk04(0), unk08(0), mFlgAutoDelete(false) {
    }

    u32 unk04;
    u32 unk08;
    bool mFlgAutoDelete;
};

} // namespace MtCollisionUtil

#endif
