#include "engine/CoprocessorObject.h"
#include "engine/MtPropertyList.h"

// Here and not in the header: the classes derived from this one call it, and the image has nops where they do.
CoprocessorObject::~CoprocessorObject() {
}

// Here too: the image has its one store where the calls were.
void CoprocessorObject::setUnk404(u32 value) {
    mBehavior = value;
}

void CoprocessorObject::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mBehavior", &mBehavior));
    list->FUN_002234b8(MtProperty(this, "mSizeLS", &mSizeLS, MtProperty::ATTR_READ_ONLY));
}
