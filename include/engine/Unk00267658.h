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

// Probably a critical section that the thread inside it may enter again. The constructor at 0x267658 lies in the
// engine's addresses; the functions that enter and leave it are classed with the SDK's.
class Unk00267658 {
  public:
    Unk00267658();
    ~Unk00267658() {
        unk08 = -1;
    }
    // Probably enters it. Probably a weak symbol: none of its 114 calls is conditional, 3 of them where the compiler
    // would make it so.
    __attribute__((weak)) void FUN_0080a9f0();
    // Probably leaves it. Probably a weak symbol: 44 functions end with a call to it and not one of them branches to
    // it, as the compiler does for any other function.
    __attribute__((weak)) void FUN_0080aa64();

    // What FUN_0080a9f0 and FUN_0080aa64 do, for code that has them in place. They have names of their own, which are
    // ours, because the callers of the two functions call them.
    void enter() {
        if (unk04 != getThreadRegister()) {
            Take take;
            if (update(take)) {
                unk04 = getThreadRegister();
            } else {
                FUN_0080b5a4();
            }
        }
        ++unk08;
    }
    // Enters it if no other thread is inside, and says whether it did. The name is ours.
    bool tryEnter() {
        if (unk04 != getThreadRegister()) {
            if (!tryTake()) {
                return false;
            }
            unk04 = getThreadRegister();
        }
        ++unk08;
        return true;
    }
    void leave() {
        if (--unk08 == 0) {
            unk04 = 0;
            unlock();
        }
    }

    s32 unk00; // above 0 while no thread is inside, probably
    u32 unk04; // the thread register of the thread inside
    s32 unk08; // how often that thread has entered

  private:
    void FUN_0080b5a4(); // probably waits until the lock is free, takes it and sets unk04

    // The changes made to unk00. The names are ours.
    // Negates a value above 0 and declines any other.
    struct Take {
        bool operator()(s32& value) {
            if (value <= 0) {
                return false;
            }
            value = -value;
            return true;
        }
    };
    // Negates the value and keeps what it wrote.
    struct Negate {
        s32 result;

        bool operator()(s32& value) {
            value = -value;
            result = value;
            return true;
        }
    };

    // Both the entry and the release change unk00 this way, and the entry declines. The name is ours.
    template <class Change> bool update(Change& change) {
        s32* word = &unk00;
        s32 value;
        do {
            value = __ldrex(word);
            if (!change(value)) {
                __clrex();
                return false;
            }
        } while (__strex(value, word));
        return true;
    }

    // The name is ours.
    bool tryTake() {
        Take take;
        return update(take);
    }

    // Negates the value and, if it was below -1, probably wakes a thread that waits for the lock. The name is ours.
    void unlock() {
        Negate negate;
        update(negate);
        if (negate.result > 1) {
            FUN_0080cd2c(DAT_008b6414, &unk00, 0, 1);
        }
    }
};

#endif
