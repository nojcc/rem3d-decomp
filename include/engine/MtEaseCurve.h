#ifndef ENGINE_MT_EASE_CURVE_H
#define ENGINE_MT_EASE_CURVE_H

#include "types.h"

// Probably an easing curve, by its two parameters. The name is ours, after the property type.
struct MtEaseCurve {
    f32 p1, p2;
};

extern const MtEaseCurve DAT_008b6568;

#endif
