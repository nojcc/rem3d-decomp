#ifndef ENGINE_C_DYNAMIC_BVH_COLLISION_H
#define ENGINE_C_DYNAMIC_BVH_COLLISION_H

#include "engine/MtGeometry.h"
#include "engine/MtObject.h"
#include "engine/cAllocaterIntermediate.h"

// Probably a tree of boxes that changes as its shapes move. Only the size is known.
class cDynamicBVHCollision : public MtObject {
    MT_CLASS(cDynamicBVHCollision)

    cDynamicBVHCollision();
    virtual ~cDynamicBVHCollision();

    // A node of the tree. An element put in it is known by its leaf.
    class Node : public nCollision::cAllocaterIntermediate {
        MT_CLASS(Node)

        char unk04[0xc];
        MtAABB unk10; // the box of the node
    };

    void FUN_00301e90(); // probably empties the tree
    void FUN_003013e4(); // probably empties its list of nodes
    // Probably puts in a leaf with the box for element and returns it.
    Node* FUN_00300c64(const MtAABB& box, MtObject* element);
    // Probably takes the leaf out again.
    void FUN_00300e80(Node* leaf);

    char unk04[0x4c];
};

#endif
