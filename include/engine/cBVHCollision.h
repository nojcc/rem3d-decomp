#ifndef ENGINE_C_BVH_COLLISION_H
#define ENGINE_C_BVH_COLLISION_H

#include "engine/MtObject.h"

class Unk001de250;

// A tree of boxes over the triangles of a collision mesh.
class cBVHCollision : public MtObject {
    MT_CLASS(cBVHCollision)

    cBVHCollision();
    virtual ~cBVHCollision();

    bool FUN_002054d8(Unk001de250& reader); // loads it

    char unk04[0x764];
};

#endif
