#ifndef ENGINE_MT_OBB_H
#define ENGINE_MT_OBB_H

#include "engine/MtMatrix.h"

// A box at any angle: where it is and how it is turned, and half its size along its own axes. The member names are
// the property names.
struct MtOBB {
    MtMatrix coord;
    MtVector3 extent;

    MtOBB() {
    }
    MtOBB(const MtMatrix& coord, const MtVector3& extent) : coord(coord), extent(extent) {
    }
    MtOBB& operator=(const MtOBB& other) {
        extent = other.extent;
        coord = other.coord;
        return *this;
    }

    // One row of coord as a vector: an axis, or for the last one the center.
    MtVector3 getRow(u32 row) const {
        return reinterpret_cast<const MtVector3&>(coord.v[row]);
    }
    // Probably whether the position is inside the box.
    static bool FUN_001c32cc(const MtOBB& box, const MtVector3& pos);
};

#endif
