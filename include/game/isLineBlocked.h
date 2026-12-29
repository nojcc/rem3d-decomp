#ifndef GAME_IS_LINE_BLOCKED_H
#define GAME_IS_LINE_BLOCKED_H

#include "engine/Unk0017b300.h"
#include "engine/sCollision.h"

namespace mercs {

// Probably whether a line hits the stage's collision. The meaning of the collision types is unknown. The
// constructor gets what uCnsIK gives it, and its type and filter are then set for the test. The name is ours.
inline bool isLineBlocked(const MtLineEnds& line, u32 type) {
    Unk0017b300 param(0x7fffffff, COLLISION_FILTER, 0, 0, 10, 0, 1, 1, 0, true);
    param.FUN_0017b0a0(type, COLLISION_FILTER, 1, 1);
    return sCollision::getInstance()->FUN_00152248(line, param);
}

// The same for the line between two points. The name is ours.
inline bool isWayBlocked(const MtVector3& from, const MtVector3& to, u32 type) {
    MtLineEnds line;
    line.unk00 = from;
    line.unk10 = to;
    return isLineBlocked(line, type);
}

} // namespace mercs

#endif
