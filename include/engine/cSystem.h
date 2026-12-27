#ifndef ENGINE_C_SYSTEM_H
#define ENGINE_C_SYSTEM_H

#include "engine/MtObject.h"

class cSystem : public MtObject {
    MT_CLASS(cSystem)

    cSystem();
    virtual ~cSystem();
    virtual void vf10(MtPropertyList* list);
    virtual void vf18();
    virtual void vf1C();

    void FUN_0064eee4(); // probably enters the critical section
    void FUN_0064ef7c(); // probably leaves it

    char unk04[0xc]; // probably a critical section
    bool unk10;
};

#endif
