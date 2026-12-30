#include "engine/MtAllocator.h"

#include "engine/Unk008edcc0.h"

// The originals of these are called where the compiler would have put them in place had they been defined in the file
// of the calls, and the lock, the list and the table lie back to back: probably another file defined them. The file's
// name is ours.
#ifdef NON_MATCHING
// The original is three words longer: it holds the result of the attempt in a register that is 0 before the loop and
// set after it, and releases the exclusive monitor behind the return.
void MtAllocator::FUN_0018d13c() {
    if (usesLock()) {
        mCriticalSection.enter();
    }
}
#endif

void MtAllocator::FUN_0018d1dc() {
    if (usesLock()) {
        mCriticalSection.leave();
    }
}

// The list of the allocators and the lock for it, with the table of DAT_008ee120 behind them. Their first two entries
// are never taken out.
extern Unk00267658 DAT_008ee014;
extern MtAllocator* DAT_008ee020[];
extern u32 DAT_008be5e0; // how many the list holds

void MtAllocator::FUN_0066d354() {
    DAT_008ee014.FUN_0080a9f0();
    for (u32 i = 2; i < DAT_008be5e0; ++i) {
        if (DAT_008ee020[i] == this) {
            DAT_008ee020[i] = 0;
            break;
        }
    }
    DAT_008ee014.FUN_0080aa64();
}

void MtAllocator::FUN_0066d3b4(u32 type, void* p) {
    DAT_008ee014.FUN_0080a9f0();
    Unk008edcc0* first = Unk008edcc0::getInstance();
    if (type == 8 || type == 10) {
        MtAllocator* heap = &first->unk000;
        heap->memFree(p);
    } else {
        MtAllocator* device = &first->unkA4;
        device->memFree(p);
    }
    DAT_008ee014.FUN_0080aa64();
}

#ifdef NON_MATCHING
// 1 word differs: the original takes the lock's address from the list's, so both were probably defined in the file of
// this function.
void MtAllocator::FUN_0080c8d0() {
    DAT_008ee014.FUN_0080a9f0();
    unk48 = DAT_008be5e0;
    DAT_008ee020[DAT_008be5e0++] = this;
    DAT_008ee014.FUN_0080aa64();
}
#endif
