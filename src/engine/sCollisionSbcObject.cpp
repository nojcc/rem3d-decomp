#include "engine/sCollision.h"

void sCollision::SbcObject::FUN_00180004() {
    for (u32 i = 0, num = unk08.mLength; i < num; i++) {
        Unk0031c738* element = static_cast<Unk0031c738*>(unk08.mpArray[i]);
        if (element) {
            element->FUN_0031c738();
        }
    }
}

#ifdef NON_MATCHING
// The original has the lock's constructor in place; here it is a call to it.
sCollision::SbcObject::SbcObject() : unk08(false) {
    unk04 = true;
    unk142C = false;
}
#endif

sCollision::SbcObject::~SbcObject() {
}
