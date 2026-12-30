#ifndef ENGINE_U_SCROLL_COLLISION_H
#define ENGINE_U_SCROLL_COLLISION_H

#include "engine/cUnit.h"

// The base of the units that put geometry into the scene's collision. It adds nothing but its constructor and its
// destructor.
class uScrollCollision : public cUnit {
    MT_CLASS(uScrollCollision)

    uScrollCollision();
    virtual ~uScrollCollision();
};

#endif
