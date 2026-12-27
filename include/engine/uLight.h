#ifndef ENGINE_U_LIGHT_H
#define ENGINE_U_LIGHT_H

#include "engine/cUnit.h"

class uLight : public cUnit {
    MT_CLASS(uLight)

    u32 unk30_0 : 14;
    u32 unk30_14 : 1;
    u32 unk30_15 : 1;
    u32 unk30_16 : 8;
    u32 unk30_24 : 8;
    char unk34[0xac];
};

class uAmbientLight : public uLight {
    MT_CLASS(uAmbientLight)

    char unkE0[0x8];
};

class uCuboidLight : public uLight {
    MT_CLASS(uCuboidLight)

    uCuboidLight();

    char unkE0[0x90];
};

#endif
