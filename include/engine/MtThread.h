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

    char unk04[0x74];
};

#endif
