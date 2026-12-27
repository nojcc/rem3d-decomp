#ifndef ENGINE_U_SHADOW_H
#define ENGINE_U_SHADOW_H

#include "engine/cUnit.h"

class uShadow : public cUnit {
    MT_CLASS(uShadow)

    virtual void vf40(void* context); // probably draws the shadows

    u32 unk30;
    void* unk34; // probably what the shadow is of
    char unk38[0x48];
};

#endif
