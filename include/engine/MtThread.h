#ifndef ENGINE_MT_THREAD_H
#define ENGINE_MT_THREAD_H

#include "engine/MtObject.h"

// Only what the movie player and the sound system call is declared.
class MtThread : public MtObject {
    MT_CLASS(MtThread)

    MtThread(u32 stackSize, u32 unk0, u32 unk1); // not written
    virtual ~MtThread();

    void FUN_00806910(u32 value); // probably sets its priority

    void FUN_0080c914(); // probably takes its lock
    void FUN_0080c9b4(); // probably leaves it
    void FUN_00806958(); // probably starts it
    void FUN_0066ebb0(); // probably waits for it to end

    char unk04[0x74];
};

#endif
