#include "demo/cSessionListener.h"

#include "engine/Unk008be7f0.h"

namespace app {

MT_NEW_INSTANCE(cSessionListener)

void cSessionListener::vf18() {
    DAT_008be7f0->setCount(1);
}

// Both keep the player's number in another register: the form of Unk008be7f0::getId is not known.
#ifdef NON_MATCHING
void cSessionListener::vf20(u32 id, u32 arg1) {
    if (DAT_008be7f0->getId() != id) {
        DAT_008be7f0->unk1D8++;
    }
}

void cSessionListener::vf24(u32 id, u32 arg1) {
    if (DAT_008be7f0->getId() != id) {
        DAT_008be7f0->unk1D8--;
    } else {
        DAT_008be7f0->unk1D8 = 1;
    }
}
#endif

void cSessionListener::vf28(u32 arg0, u32 arg1) {
}

void cSessionListener::vf34(bool succeeded, const MtNetObject::Fatal* error) {
    if (!succeeded) {
        DAT_008be7f0->setError(error);
    }
}

void cSessionListener::vf38(bool succeeded, const MtNetObject::Fatal* error) {
    if (!succeeded) {
        DAT_008be7f0->setError(error);
    }
}

void cSessionListener::vf3C(bool succeeded, const MtNetObject::Fatal* error) {
    if (!succeeded) {
        DAT_008be7f0->setError(error);
    }
}

void cSessionListener::vf40(bool succeeded, u32 arg1, const MtNetObject::Fatal* error) {
    if (!succeeded) {
        DAT_008be7f0->setError(error);
    }
}

void cSessionListener::vf44() {
    DAT_008be7f0->send(8);
}

void cSessionListener::vf48() {
    DAT_008be7f0->send(9);
}

void cSessionListener::vf4C() {
}

void cSessionListener::vf50() {
}

} // namespace app
