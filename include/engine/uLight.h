#ifndef ENGINE_U_LIGHT_H
#define ENGINE_U_LIGHT_H

#include "engine/cUnit.h"

class uLight : public cUnit {
    MT_CLASS(uLight)

    char unk30[0xb0];
};

class uCuboidLight : public uLight {
    MT_CLASS(uCuboidLight)

    uCuboidLight();

    char unkE0[0x90];
};

#endif
