#ifndef ENGINE_MT_LINE_H
#define ENGINE_MT_LINE_H

#include "engine/MtVector.h"

// A line through a point, along a direction. The names of the members are ours.
struct MtLine {
    MtVector3 from;
    MtVector3 dir;
};

#endif
