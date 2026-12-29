// The registered meshes and their array. One static initialiser registers these classes; it is not here yet.
#include "engine/sCollision.h"

MT_NEW_INSTANCE(sCollision::cSbcArrayBP::cDBVTMaster)
MT_NEW_INSTANCE(sCollision::cSbcArrayBP)
MT_NEW_INSTANCE(sCollision::Sbc::Parts)
MT_NEW_INSTANCE(sCollision::Sbc)

sCollision::cSbcArrayBP::cDBVTMaster::~cDBVTMaster() {
}

sCollision::Sbc::Parts::~Parts() {
}
