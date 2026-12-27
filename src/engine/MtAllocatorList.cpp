#include "engine/MtAllocator.h"

#include "engine/Unk008edcc0.h"

// The originals of these are called where the compiler would have put them in place had they been defined in the file
// of the calls, and the lock, the list and the table lie back to back: probably another file defined them. The file's
// name is ours.
#ifdef NON_MATCHING
extern u8 DAT_008b6444; // probably whether there is more than one thread yet

// The original has the critical section's entry in place, which reads the thread register.
void MtAllocator::FUN_0018d13c() {
    if ((mAttr & 2) || ((mAttr & 4) && DAT_008b6444)) {
        mCriticalSection.FUN_0080a9f0();
    }
}

// The original copies the lock's address into another register before the exclusive load, and its other registers
// follow from that.
void MtAllocator::FUN_0018d1dc() {
    if ((mAttr & 2) || ((mAttr & 4) && DAT_008b6444)) {
        mCriticalSection.leave();
    }
}

// The list of the allocators and the lock for it, with the table of DAT_008ee120 behind them. Their first two entries
// are never taken out.
extern Unk00267658 DAT_008ee014;
extern MtAllocator* DAT_008ee020[];
extern u32 DAT_008be5e0; // how many the list holds

// The originals of these three call FUN_0080aa64 and return; here the last call is a tail call. In FUN_0066d3b4 the
// two calls of free also stay apart in the original.
void MtAllocator::FUN_0080c8d0() {
    DAT_008ee014.FUN_0080a9f0();
    unk48 = DAT_008be5e0;
    DAT_008ee020[DAT_008be5e0++] = this;
    DAT_008ee014.FUN_0080aa64();
}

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
    char* first = Unk008edcc0::getInstance()->unk000;
    if (type == 8 || type == 10) {
        reinterpret_cast<MtAllocator*>(first)->memFree(p);
    } else {
        reinterpret_cast<MtAllocator*>(first + 0xa4)->memFree(p);
    }
    DAT_008ee014.FUN_0080aa64();
}
#endif
