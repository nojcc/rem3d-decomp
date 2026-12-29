#ifndef GAME_UNK004E6120_H
#define GAME_UNK004E6120_H

#include "engine/MtVector.h"

namespace mercs {

f32 FUN_004e6120(const MtVector3& from, const MtVector3& to); // probably the direction from one point to another
f32 FUN_004e61c0(f32 angle);                                  // probably brings an angle into one turn
f32 FUN_004e6300(f32 angle, f32 base);                        // probably how far one angle is from another
// Probably whether a point is within a range of angles of the direction faced.
bool FUN_004e6bec(const MtVector3& from, const MtVector3& to, f32 angle, f32 range);

} // namespace mercs

#endif
