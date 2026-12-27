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

#endif
