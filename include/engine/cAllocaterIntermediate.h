#ifndef ENGINE_C_ALLOCATER_INTERMEDIATE_H
#define ENGINE_C_ALLOCATER_INTERMEDIATE_H

#include "engine/MtObject.h"

namespace nCollision {

// The base of what the collision allocates for itself. Only the size is known.
class cAllocaterIntermediate : public MtObject {
    MT_CLASS(cAllocaterIntermediate)
};

} // namespace nCollision

#endif
