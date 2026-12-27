#ifndef ENGINE_U_GRASS_WIND_H
#define ENGINE_U_GRASS_WIND_H

#include "engine/MtVector.h"
#include "engine/cUnit.h"

class uGrassEffect : public cUnit {
    MT_CLASS(uGrassEffect)

    u32 unk30_0 : 8;
    u32 unk30_8 : 24;
    char unk34[0x798];
};

class uGrassWind : public uGrassEffect {
    MT_CLASS(uGrassWind)

    uGrassWind(u32 unk, f32 x, f32 y, f32 z);

    u32 unk7CC;
    char unk7D0[0x18];
};

// The type of a member of uGrassWindDirection. Where its constructor lies, it cannot be nested in that class.
class Unk00189d38 {
  public:
    Unk00189d38();

    u32 unk00;
};

class uGrassWindDirection : public uGrassWind {
    MT_CLASS(uGrassWindDirection)

    virtual bool vf0C() const;

    uGrassWindDirection(MtFloat3 direction) : uGrassWind(100, 100.0f, 1.0f, 1.0f), unk7E8(direction) {
        unk7CC = 1;
    }

    MtFloat3 unk7E8;
    u32 unk7F4;
    Unk00189d38 unk7F8;
    char unk7FC[0x9c];
};

#endif
