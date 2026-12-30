#ifndef ENGINE_U_DYNAMIC_SBC_H
#define ENGINE_U_DYNAMIC_SBC_H

#include "engine/cDynamicBVHCollision.h"
#include "engine/cUnit.h"

// Probably a unit whose mesh takes part in the collision tests. Only what is used is declared.
class uDynamicSbc : public cUnit {
    MT_CLASS(uDynamicSbc)

    char unk30[0x64];
    cDynamicBVHCollision::Node* unk94; // its leaf in the tree of the skinned meshes
    char unk98[0x108];
};

#endif
