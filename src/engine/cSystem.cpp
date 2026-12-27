#include "engine/cSystem.h"

cSystem::MyDTI cSystem::DTI("cSystem", dtiOf<MtObject>(), sizeof(cSystem), 0, 1, 0, 0);

MtObject* cSystem::MyDTI::newInstance() const {
    return 0;
}

#ifdef NON_MATCHING
// The original has the critical section's constructor in place.
cSystem::cSystem() : unk10(0) {
}
#endif

cSystem::~cSystem() {
}

void cSystem::vf10(MtPropertyList*) {
}

void cSystem::vf18() {
}

void cSystem::vf1C() {
}

#ifdef NON_MATCHING
// The original has the critical section's entry in place, which reads the thread's storage pointer from the
// coprocessor.
void cSystem::FUN_0064eee4() {
    if (unk10 | DAT_008be744) {
        mCriticalSection.FUN_0080a9f0();
    }
}
#endif

#ifdef NON_MATCHING
// One word short: the original keeps a second copy of the lock's address while it releases it.
void cSystem::FUN_0064ef7c() {
    if (unk10 | DAT_008be744) {
        mCriticalSection.leave();
    }
}
#endif

void cSystem::operator delete(void* p) {
    DTI.getAllocator()->memFree(p);
}

void* cSystem::operator new(size_t size, u32 align) throw() {
    return DTI.getAllocator()->memAlloc(size, align, DTI.mID);
}
