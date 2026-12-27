#ifndef ENGINE_MT_NEW_H
#define ENGINE_MT_NEW_H

#include "types.h"

// The global array new: it returns null rather than throwing.
void* operator new[](size_t size) throw();

#endif
