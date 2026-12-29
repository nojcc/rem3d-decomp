#include "game/cSessionListener.h"

#include "game/sDuoManager.h"
#include "game/sNetworkManage.h"

extern template class MtSingleton<mercs::sDuoManager>;

namespace mercs {

MT_NEW_INSTANCE(cSessionListener)

// The original copies the pointer it tests (movs) where this compares it; vf20 and vf24 also differ as the demo's do.
#ifdef NON_MATCHING
void cSessionListener::vf18() {
    sNetworkManage::getInstance()->setCount(1);
    if (sDuoManager::getInstance()) {
        sDuoManager::getInstance()->FUN_005e0604();
    }
}

void cSessionListener::vf20(u32 id, u32 arg1) {
    if (sNetwork::getInstance()->getId() != id) {
        sNetworkManage::getInstance()->unk1D8++;
    }
    if (sDuoManager::getInstance()) {
        sDuoManager::getInstance()->FUN_005e1020(id, arg1);
    }
}

void cSessionListener::vf24(u32 id, u32 arg1) {
    if (sNetwork::getInstance()->getId() != id) {
        sNetworkManage::getInstance()->unk1D8--;
    } else {
        sNetworkManage::getInstance()->unk1D8 = 1;
    }
    if (sDuoManager::getInstance()) {
        sDuoManager::getInstance()->FUN_005e1470(id, arg1);
    }
}

void cSessionListener::vf28(u32 arg0, u32 arg1) {
    if (sDuoManager::getInstance()) {
        sDuoManager::getInstance()->FUN_005e142c(arg0, arg1);
    }
}

void cSessionListener::vf34(bool succeeded, const MtNetObject::Fatal* error) {
    if (!succeeded) {
        sNetworkManage::getInstance()->setError(error);
    }
    if (sDuoManager::getInstance()) {
        sDuoManager::getInstance()->FUN_005e1ee4(succeeded, error);
    }
}

void cSessionListener::vf38(bool succeeded, const MtNetObject::Fatal* error) {
    if (!succeeded) {
        sNetworkManage::getInstance()->setError(error);
    }
    if (sDuoManager::getInstance()) {
        sDuoManager::getInstance()->FUN_005e1f40(succeeded, error);
    }
}

void cSessionListener::vf3C(bool succeeded, const MtNetObject::Fatal* error) {
    if (!succeeded) {
        sNetworkManage::getInstance()->setError(error);
    }
    if (sDuoManager::getInstance()) {
        sDuoManager::getInstance()->FUN_005e175c(succeeded, error);
    }
}

void cSessionListener::vf40(bool succeeded, u32 arg1, const MtNetObject::Fatal* error) {
    if (!succeeded) {
        sNetworkManage::getInstance()->setError(error);
    }
    if (sDuoManager::getInstance()) {
        sDuoManager::getInstance()->FUN_005e17b8(succeeded, arg1, error);
    }
}

void cSessionListener::vf44() {
    sNetwork::getInstance()->send(8);
    if (sDuoManager::getInstance()) {
        sDuoManager::getInstance()->FUN_005e2914();
    }
}

void cSessionListener::vf48() {
    sNetwork::getInstance()->send(9);
    if (sDuoManager::getInstance()) {
        sDuoManager::getInstance()->FUN_005e07f0();
    }
}

void cSessionListener::vf4C() {
    if (sDuoManager::getInstance()) {
        sDuoManager::getInstance()->FUN_005e07e0();
    }
}

void cSessionListener::vf50() {
    if (sDuoManager::getInstance()) {
        sDuoManager::getInstance()->FUN_005e2948();
    }
}
#endif

} // namespace mercs
