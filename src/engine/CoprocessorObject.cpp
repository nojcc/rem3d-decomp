#include "engine/CoprocessorObject.h"

// Here and not in the header: the classes derived from this one call it, and the image has nops where they do.
CoprocessorObject::~CoprocessorObject() {
}

// Here too: the image has its one store where the calls were.
void CoprocessorObject::setUnk404(u32 value) {
    unk404 = value;
}
