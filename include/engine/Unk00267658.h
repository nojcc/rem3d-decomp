#ifndef ENGINE_UNK00267658_H
#define ENGINE_UNK00267658_H

#include "types.h"

// The thread register (CP15 c13, c0, 3): the address of the running thread's local storage, so it tells threads apart.
// It is only read. The names are ours.
register u32 threadRegister __asm("cp15:0:c13:c0:3");

inline u32 getThreadRegister() {
    return threadRegister;
}

extern u32 DAT_008b6414; // probably the address arbiter's handle: the first argument of FUN_0080cd2c
// Probably the address arbitration system call: the function is supervisor call 0x22 and a return.
s32 FUN_0080cd2c(u32 arbiter, s32* address, s32 type, s32 value);

// Probably a critical section.
class Unk00267658 {
  public:
    Unk00267658();
    ~Unk00267658() {
        unk08 = -1;
    }
    void FUN_0080a9f0(); // probably enters it
    void FUN_0080aa64(); // probably leaves it

    // What FUN_0080aa64 does, for code that has it in place. It has a name of its own, which is ours, because the
    // callers of FUN_0080aa64 call it.
    void leave() {
        if (--unk08 == 0) {
            unk04 = 0;
            unlock(&unk00);
        }
    }

    s32 unk00;
    s32 unk04;
    s32 unk08;

  private:
    // Negates the value and, if it was below -1, probably wakes a thread that waits for the lock. The name is ours.
    static void unlock(s32* lock) {
        s32 value;
        do {
            value = -static_cast<s32>(__ldrex(lock));
        } while (__strex(value, lock));
        if (value > 1) {
            FUN_0080cd2c(DAT_008b6414, lock, 0, 1);
        }
    }
};

#endif
