#ifndef ENGINE_UNK001C4810_H
#define ENGINE_UNK001C4810_H

#include "engine/MtVector.h"

// A point and a direction.
struct Unk001c4810 {
    MtVector3 unk00;
    MtVector3 unk10;
};

// Where the line crosses the plane, as a multiple of its direction; plane holds a normal and a distance. For a line
// along the plane it gives a very large value and tells whether the line lies in it.
bool FUN_001c4810(const Unk001c4810& line, const MtVector4& plane, f32* t);
// Whether two spheres, each a centre and a radius, touch.
bool FUN_001c53b4(const MtVector4& a, const MtVector4& b);

#endif
