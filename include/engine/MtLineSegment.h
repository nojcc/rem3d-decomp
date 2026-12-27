#ifndef ENGINE_MT_LINE_SEGMENT_H
#define ENGINE_MT_LINE_SEGMENT_H

#include "engine/MtVector.h"

// The two ends. The members' names are the property labels.
struct MtLineSegment {
    MtVector3 p0, p1;
    MtLineSegment() {
    }
    MtLineSegment(const MtVector3& a, const MtVector3& b) : p0(a), p1(b) {
    }
    // Probably whether the position is on the segment.
    static bool FUN_001c0c08(const MtLineSegment& segment, const MtVector3& pos);
};

#endif
