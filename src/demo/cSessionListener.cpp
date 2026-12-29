#include "demo/cSessionListener.h"

#include "demo/sNetworkManage.h"

namespace app {

MT_NEW_INSTANCE(cSessionListener)

void cSessionListener::vf18() {
    sNetworkManage::getInstance()->setCount(1);
}

// Both keep the player's number in another register: the form of sNetwork::getId is not known.
#ifdef NON_MATCHING
void cSessionListener::vf20(u32 id, u32 arg1) {
    if (sNetwork::getInstance()->getId() != id) {
        sNetworkManage::getInstance()->unk1D8++;
    }
}

void cSessionListener::vf24(u32 id, u32 arg1) {
    if (sNetwork::getInstance()->getId() != id) {
        sNetworkManage::getInstance()->unk1D8--;
    } else {
        sNetworkManage::getInstance()->unk1D8 = 1;
    }
}
#endif

void cSessionListener::vf28(u32 arg0, u32 arg1) {
}

void cSessionListener::vf34(bool succeeded, const MtNetObject::Fatal* error) {
    if (!succeeded) {
        sNetworkManage::getInstance()->setError(error);
    }
}

void cSessionListener::vf38(bool succeeded, const MtNetObject::Fatal* error) {
    if (!succeeded) {
        sNetworkManage::getInstance()->setError(error);
    }
}

void cSessionListener::vf3C(bool succeeded, const MtNetObject::Fatal* error) {
    if (!succeeded) {
        sNetworkManage::getInstance()->setError(error);
    }
}

void cSessionListener::vf40(bool succeeded, u32 arg1, const MtNetObject::Fatal* error) {
    if (!succeeded) {
        sNetworkManage::getInstance()->setError(error);
    }
}

void cSessionListener::vf44() {
    sNetwork::getInstance()->send(8);
}

void cSessionListener::vf48() {
    sNetwork::getInstance()->send(9);
}

void cSessionListener::vf4C() {
}

void cSessionListener::vf50() {
}

} // namespace app
