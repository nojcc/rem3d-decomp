#ifndef ENGINE_C_GRID_COLLISION_H
#define ENGINE_C_GRID_COLLISION_H

#include "engine/MtObject.h"

class Unk001de250;

// A grid over the triangles of a collision mesh.
class cGridCollision : public MtObject {
    MT_CLASS(cGridCollision)

    cGridCollision();
    virtual ~cGridCollision();

    bool FUN_0022e738(Unk001de250& reader); // loads it

    char unk04[0x8c];
};

#endif
