#ifndef GAME_C_COLLISION_LIST_PARAM_H
#define GAME_C_COLLISION_LIST_PARAM_H

#include "engine/MtArray.h"
#include "engine/MtString.h"

class cResource;

namespace mercs {

// 32 bytes. Only what the classes that hold one need is declared; the names of the members are ours.
class cCollisionListParam : public MtObject {
    MT_CLASS(cCollisionListParam)

    cCollisionListParam();
    virtual ~cCollisionListParam();
    virtual void vf10(MtPropertyList* list);

    cResource* mpResource;
    MtString mResourcePath;
    MtArray mCollisionList;
};

} // namespace mercs

#endif
