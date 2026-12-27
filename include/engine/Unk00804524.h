#ifndef ENGINE_UNK_00804524_H
#define ENGINE_UNK_00804524_H

#include "types.h"

// Atomic operations that are not inline in the image.
s32 FUN_00804524(s32* value);                            // probably adds one, and returns the result
s32 FUN_0080457c(s32* value, s32 expected, s32 desired); // probably stores desired over expected; returns the old value

#endif
