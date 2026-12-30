#ifndef SDK_SVC_H
#define SDK_SVC_H

#include "types.h"

// A kernel object. The type and its member's name are ours.
struct Handle {
    u32 value;
};

// Probably the SDK's system call wrapper that stores a thread's id and returns a result code.
s32 FUN_0080723c(u32* id, Handle thread);
// Probably stops the program with a failed result.
void FUN_008088d8(s32 result);
// The same call as libctru's svcCloseHandle: the kernel closes a handle.
__svc(0x23) void svcCloseHandle(u32 handle);
// Probably sleeps for the given number of nanoseconds.
void FUN_008085f4(s64 nanoSeconds);
// Milliseconds in the sleep's unit. The name is ours.
inline s64 milliSeconds(s64 ms) {
    return ms * 1000000;
}
// Sleeps for a time in that unit. The time is taken by reference. The name is ours.
inline void sleepFor(const s64& nanoSeconds) {
    FUN_008085f4(nanoSeconds);
}

// The names of this constant and this helper are ours.
static const Handle CURRENT_THREAD = { 0xffff8000 };

static inline u32 getThreadId(Handle thread) {
    u32 id;
    s32 result = FUN_0080723c(&id, thread);
    s32 level = static_cast<u32>(result) >> 27;
    if (result & 0x80000000) {
        level -= 32;
    }
    if (level != -7 && level != 0 && level != 1) {
        FUN_008088d8(result);
    }
    return id;
}

static inline u32 getCurrentThreadId() {
    return getThreadId(CURRENT_THREAD);
}

#endif
