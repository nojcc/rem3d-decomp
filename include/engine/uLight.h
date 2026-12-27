#ifndef ENGINE_U_LIGHT_H
#define ENGINE_U_LIGHT_H

#include "engine/MtVector.h"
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

// Of the three lights below, only what the shadows copy is declared.
class uInfiniteLight : public uLight {
    MT_CLASS(uInfiniteLight)

    MtVector3 unkE0; // probably the direction
};

class uSpotLight : public uLight {
    MT_CLASS(uSpotLight)

    char unkE0[0x30];
    MtVector3 unk110; // probably the position
    MtVector3 unk120; // probably the direction
    char unk130[0x4];
    f32 unk134; // probably how far the light reaches
    f32 unk138; // probably the cone
    f32 unk13C; // probably the spread
    char unk140[0xa0];
};

class uPointLight : public uLight {
    MT_CLASS(uPointLight)

    char unkE0[0x10];
    MtVector3 unkF0; // probably the position
    char unk100[0xa0];
};

class uCuboidLight : public uLight {
    MT_CLASS(uCuboidLight)

    uCuboidLight();

    char unkE0[0x90];
};

#endif
