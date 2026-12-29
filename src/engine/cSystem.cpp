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
// The original is four words longer: it keeps a second copy of the lock's address, holds the result of the attempt in a
// register that is 0 before the loop and set after it, and releases the exclusive monitor behind the return.
void cSystem::FUN_0064eee4() {
    if (isShared()) {
        mCriticalSection.enter();
    }
}
#endif

void cSystem::FUN_0064ef7c() {
    if (isShared()) {
        mCriticalSection.leave();
    }
}

void cSystem::operator delete(void* p) {
    DTI.FUN_008048e0()->memFree(p);
}

void* cSystem::operator new(size_t size, u32 align) throw() {
    return DTI.FUN_008048e0()->memAlloc(size, align, DTI.mID);
}
