#ifndef ENGINE_U_GEOMETRY2_BASE_H
#define ENGINE_U_GEOMETRY2_BASE_H

#include "engine/cUnit.h"

// The base of the units that hold collision shapes. It adds nothing to cUnit.
class uGeometry2Base : public cUnit {
    MT_CLASS(uGeometry2Base)

    uGeometry2Base();
    virtual ~uGeometry2Base();
};

#endif
