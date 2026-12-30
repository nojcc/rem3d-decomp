#ifndef ENGINE_C_SYSTEM_H
#define ENGINE_C_SYSTEM_H

#include "engine/MtObject.h"
#include "engine/Unk00267658.h"

extern s8 DAT_008be744; // probably set when every system is shared between threads

// Not MT_CLASS: operator delete is not inline here. The systems that declare none of their own call it. The names of
// the members are ours.
class cSystem : public MtObject {
    MT_CLASS_COMMON;
    static MyDTI DTI;
    static void operator delete(void* p);

    cSystem();
    virtual ~cSystem();
    virtual void vf10(MtPropertyList* list);
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20(); // arguments not known
    virtual void vf24(); // arguments not known

    // Probably enter and leave the critical section, if this system or every system is shared between threads.
    void FUN_0064eee4();
    // Probably a weak symbol: 20 functions end with a call to it and nothing branches to it.
    __attribute__((weak)) void FUN_0064ef7c();
    // Whether those two use the critical section. The name is ours.
    bool isShared() {
        return unk10 | DAT_008be744;
    }

    Unk00267658 mCriticalSection;
    s8 unk10; // probably set for a system that several threads use
};

#endif
