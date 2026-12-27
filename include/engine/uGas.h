#ifndef ENGINE_U_GAS_H
#define ENGINE_U_GAS_H

#include "engine/cUnit.h"

class uGas : public cUnit {
    MT_CLASS(uGas)

    char unk30[0x17c];
    void* unk1AC;
    void* unk1B0;
    char unk1B4[0x4];
};

#endif
