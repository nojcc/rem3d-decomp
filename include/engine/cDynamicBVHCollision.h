#ifndef ENGINE_C_DYNAMIC_BVH_COLLISION_H
#define ENGINE_C_DYNAMIC_BVH_COLLISION_H

#include "engine/MtGeometry.h"
#include "engine/MtObject.h"

// Probably a tree of boxes that changes as its shapes move. Only the size is known.
class cDynamicBVHCollision : public MtObject {
    MT_CLASS(cDynamicBVHCollision)

    cDynamicBVHCollision();
    virtual ~cDynamicBVHCollision();

    void FUN_00301e90(); // probably empties the tree
    void FUN_003013e4(); // probably empties its list of nodes
    // Probably puts in a leaf with the box for element and returns it.
    s32 FUN_00300c64(const MtAABB& box, MtObject* element);
    // Probably takes the leaf out again.
    void FUN_00300e80(s32 leaf);

    char unk04[0x4c];
};

#endif
