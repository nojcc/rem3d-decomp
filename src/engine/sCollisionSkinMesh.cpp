// The skinned meshes among the sbcs. The static initialiser that registers the class is not here yet.
#include "engine/sCollision.h"

MT_NEW_INSTANCE(sCollision::cSbcSkinMesh)

sCollision::cSbcSkinMesh::~cSbcSkinMesh() {
    unk58.release();
}
