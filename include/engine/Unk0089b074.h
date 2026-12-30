#ifndef ENGINE_UNK_0089B074_H
#define ENGINE_UNK_0089B074_H

#include "engine/MtThread.h"

// Probably the signal a resting thread waits for.
class Unk008083fc {
  public:
    void FUN_008083fc(); // probably raises it
    void FUN_0080d4d8(); // probably waits for it

    // Writes -1, probably leaving it not raised. The name is ours.
    void initialize() {
        do {
            __ldrex(&unk00);
        } while (__strex(~0u, &unk00));
    }

    s32 unk00;
};

// A thread that rests until it is woken. The names of its functions that are defined here are ours: they are
// inlined wherever they are used.
class Unk0089b074 : public MtThread {
  public:
    Unk0089b074(void* arg, u32 stackSize, u32 priority, const char* name); // not written
    virtual ~Unk0089b074() {
        unk7A = false;
        resume();
    }
    virtual void vf18();          // not written; the thread's loop
    virtual void vf1C(void* arg); // the work of one turn of the loop

    void resume() {
        FUN_0080c914();
        unk78 = false;
        if (unk79) {
            unk79 = false;
            FUN_0080c9b4();
            unk7C.FUN_008083fc();
        } else {
            FUN_0080c9b4();
        }
    }
    void suspend() {
        FUN_0080c914();
        unk78 = true;
        FUN_0080c9b4();
    }
    bool isResting() {
        FUN_0080c914();
        s8 resting = unk79;
        FUN_0080c9b4();
        return resting;
    }

    bool unk78; // asks the thread to rest
    s8 unk79;   // set while it rests
    bool unk7A; // cleared to end it
    Unk008083fc unk7C;
};

#endif
