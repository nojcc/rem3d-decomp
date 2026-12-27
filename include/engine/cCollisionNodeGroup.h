#ifndef ENGINE_C_COLLISION_NODE_GROUP_H
#define ENGINE_C_COLLISION_NODE_GROUP_H

#include "engine/MtArray.h"
#include "engine/MtVector.h"

namespace nCollision {

// A list of nodes, with the box around them.
class cCollisionNodeGroup : public MtObject {
    MT_CLASS(cCollisionNodeGroup)

    cCollisionNodeGroup();
    virtual ~cCollisionNodeGroup();
    virtual void vf10(MtPropertyList* list);

    MtAABB mAreaAABB;
    MtArray mGroupNodeArray;
    u32 unk3C;
};

} // namespace nCollision

#endif
