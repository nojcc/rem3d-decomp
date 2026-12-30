#ifndef ENGINE_MT_THREAD_H
#define ENGINE_MT_THREAD_H

#include "engine/MtObject.h"

// Only what the movie player calls is declared.
class MtThread : public MtObject {
    MT_CLASS(MtThread)

    virtual ~MtThread();

    void FUN_0080c914(); // probably takes its lock
    void FUN_0080c9b4(); // probably leaves it
    void FUN_00806958(); // probably starts it
    void FUN_0066ebb0(); // probably waits for it to end

    char unk04[0x74];
};

#endif
