#ifndef ENGINE_MT_HERMITE_CURVE_H
#define ENGINE_MT_HERMITE_CURVE_H

#include "types.h"

// Probably a curve through eight points. The name is ours, after the property type.
struct MtHermiteCurve {
    f32 x[8];
    f32 y[8];
};

extern const MtHermiteCurve DAT_008e5740; // the curve a new object starts with

#endif
