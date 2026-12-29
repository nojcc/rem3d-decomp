#ifndef ENGINE_N_AI_LOCAL_PROPERTY_LIST_H
#define ENGINE_N_AI_LOCAL_PROPERTY_LIST_H

#include "engine/MtObject.h"

// An element of the array, of which only that it has a destructor is known. The name, after the destructor of the
// list, is ours.
struct Unk00466354 {
    ~Unk00466354() {
    }
};

namespace nAI {

class LocalPropertyList : public MtObject {
    MT_CLASS(LocalPropertyList)

    LocalPropertyList() : unk04(0), unk08(0) {
    }
    virtual ~LocalPropertyList();

    u32 unk04;
    Unk00466354* unk08;
};

} // namespace nAI

#endif
