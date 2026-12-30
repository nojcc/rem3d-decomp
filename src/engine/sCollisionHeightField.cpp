// The height fields among the sbcs. One static initialiser registers these classes; it is not here yet.
#include "engine/sCollision.h"

MT_NEW_INSTANCE(sCollision::cSbcHeightField::cHeightField)
MT_NEW_INSTANCE(sCollision::cSbcHeightField)

sCollision::cSbcHeightField::cHeightField::~cHeightField() {
    releaseResource(unk18);
}

sCollision::cSbcHeightField::~cSbcHeightField() {
    unk04.deleteAll();
}

void sCollision::cSbcHeightField::FUN_00153600() {
    unk04.deleteAll();
}
