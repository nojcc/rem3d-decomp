#include "game/cSessionListener.h"

#include "engine/Unk008be7f0.h"
#include "game/Unk008d58d8.h"

namespace mercs {

MT_NEW_INSTANCE(cSessionListener)

// The original copies the pointer it tests (movs) where this compares it; vf20 and vf24 also differ as the demo's do.
#ifdef NON_MATCHING
void cSessionListener::vf18() {
    DAT_008be7f0->setCount(1);
    if (Unk008d58d8::getInstance()) {
        Unk008d58d8::getInstance()->FUN_005e0604();
    }
}

void cSessionListener::vf20(u32 id, u32 arg1) {
    if (DAT_008be7f0->getId() != id) {
        DAT_008be7f0->unk1D8++;
    }
    if (Unk008d58d8::getInstance()) {
        Unk008d58d8::getInstance()->FUN_005e1020(id, arg1);
    }
}

void cSessionListener::vf24(u32 id, u32 arg1) {
    if (DAT_008be7f0->getId() != id) {
        DAT_008be7f0->unk1D8--;
    } else {
        DAT_008be7f0->unk1D8 = 1;
    }
    if (Unk008d58d8::getInstance()) {
        Unk008d58d8::getInstance()->FUN_005e1470(id, arg1);
    }
}

void cSessionListener::vf28(u32 arg0, u32 arg1) {
    if (Unk008d58d8::getInstance()) {
        Unk008d58d8::getInstance()->FUN_005e142c(arg0, arg1);
    }
}

void cSessionListener::vf34(bool succeeded, const MtNetObject::Fatal* error) {
    if (!succeeded) {
        DAT_008be7f0->setError(error);
    }
    if (Unk008d58d8::getInstance()) {
        Unk008d58d8::getInstance()->FUN_005e1ee4(succeeded, error);
    }
}

void cSessionListener::vf38(bool succeeded, const MtNetObject::Fatal* error) {
    if (!succeeded) {
        DAT_008be7f0->setError(error);
    }
    if (Unk008d58d8::getInstance()) {
        Unk008d58d8::getInstance()->FUN_005e1f40(succeeded, error);
    }
}

void cSessionListener::vf3C(bool succeeded, const MtNetObject::Fatal* error) {
    if (!succeeded) {
        DAT_008be7f0->setError(error);
    }
    if (Unk008d58d8::getInstance()) {
        Unk008d58d8::getInstance()->FUN_005e175c(succeeded, error);
    }
}

void cSessionListener::vf40(bool succeeded, u32 arg1, const MtNetObject::Fatal* error) {
    if (!succeeded) {
        DAT_008be7f0->setError(error);
    }
    if (Unk008d58d8::getInstance()) {
        Unk008d58d8::getInstance()->FUN_005e17b8(succeeded, arg1, error);
    }
}

void cSessionListener::vf44() {
    DAT_008be7f0->send(8);
    if (Unk008d58d8::getInstance()) {
        Unk008d58d8::getInstance()->FUN_005e2914();
    }
}

void cSessionListener::vf48() {
    DAT_008be7f0->send(9);
    if (Unk008d58d8::getInstance()) {
        Unk008d58d8::getInstance()->FUN_005e07f0();
    }
}

void cSessionListener::vf4C() {
    if (Unk008d58d8::getInstance()) {
        Unk008d58d8::getInstance()->FUN_005e07e0();
    }
}

void cSessionListener::vf50() {
    if (Unk008d58d8::getInstance()) {
        Unk008d58d8::getInstance()->FUN_005e2948();
    }
}
#endif

} // namespace mercs
