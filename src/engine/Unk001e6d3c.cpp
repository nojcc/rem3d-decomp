#include "engine/Unk001e6d3c.h"

// The image has neither of these, only what replaced the calls: the constructor's one store and, for the empty
// destructor, nops.
Unk001e6d3c::Unk001e6d3c(u32 size) : unk100(size) {
}

Unk001e6d3c::~Unk001e6d3c() {
}
