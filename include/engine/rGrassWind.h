#ifndef ENGINE_R_GRASS_WIND_H
#define ENGINE_R_GRASS_WIND_H

#include "engine/cResource.h"

class rGrassWind;

// Probably what plays a grass wind on the unit that holds it.
class Unk0014b490 {
  public:
    Unk0014b490();
    ~Unk0014b490();
    void FUN_0014b1a0(MtObject* owner, rGrassWind* resource); // probably starts the resource on its owner
    void FUN_0014b354(f32 frames);                            // probably a step

    char unk00[0x790];
};

class rGrassWind : public cResource {
    MT_CLASS(rGrassWind)

    class cParamSet : public MtObject {
        MT_CLASS(cParamSet)

        cParamSet(u32 unk);

        char unk04[0x14];
    };

    char unk60[0x20];
    u32 unk80; // probably the priority of the units that hold the resource
    char unk84[4];
};

#endif
