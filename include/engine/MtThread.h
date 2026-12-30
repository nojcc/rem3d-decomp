#ifndef ENGINE_MT_THREAD_H
#define ENGINE_MT_THREAD_H

#include "engine/MtObject.h"

// Only what the movie player, the sound system and MtFile call is declared.
class MtThread : public MtObject {
    MT_CLASS(MtThread)

    // Probably sets up a thread with a stack of this size, whose loop is given the argument.
    MtThread(u32 stackSize, MtObject* arg, const char* name);
    virtual ~MtThread();

    void FUN_0080c914();             // probably takes its lock
    void FUN_0080c9b4();             // probably leaves it
    void FUN_00806958();             // probably starts it
    void FUN_00806910(s32 priority); // probably sets its priority
    void FUN_0066ebb0();             // probably waits for it to end

    char unk04[0x74];
};

#endif
