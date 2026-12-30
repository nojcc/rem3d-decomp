// The queries on the sbcs. One static initialiser registers these classes; it is not here yet.
#include "engine/sCollision.h"

MT_NEW_INSTANCE(sCollision::ScrColInfoBasicBase)
MT_NEW_INSTANCE(sCollision::ScrColInfoBasic)
MT_NEW_INSTANCE(sCollision::ScrColInfoFind)
MT_NEW_INSTANCE(sCollision::ScrColInfoCastConvex)
MT_NEW_INSTANCE(sCollision::ScrColInfoAdjustPosition)
MT_NEW_INSTANCE(sCollision::ScrColInfoGetAreaPoly)
MT_NEW_INSTANCE(sCollision::ScrColInfoOriginal)
MT_NEW_INSTANCE(sCollision::ScrColInfoPreTraverse)

sCollision::ScrColInfoBasicBase::~ScrColInfoBasicBase() {
}

sCollision::ScrColInfoBasic::ScrColInfoBasic() {
}

sCollision::ScrColInfoBasic::~ScrColInfoBasic() {
}

sCollision::ScrColInfoFind::~ScrColInfoFind() {
}

sCollision::ScrColInfoCastConvex::~ScrColInfoCastConvex() {
}

sCollision::ScrColInfoAdjustPosition::~ScrColInfoAdjustPosition() {
}

// The destructor is not here: the original does not destroy the box, which MtGeomOBB's declaration makes it do.

sCollision::ScrColInfoOriginal::~ScrColInfoOriginal() {
}

sCollision::ScrColInfoPreTraverse::~ScrColInfoPreTraverse() {
}

sCollision::ScrColInfoFind4::~ScrColInfoFind4() {
}
