#ifndef ENGINE_R_GRASS_WIND_H
#define ENGINE_R_GRASS_WIND_H

#include "engine/cResource.h"

class rGrassWind : public cResource {
    MT_CLASS(rGrassWind)

    class cParamSet : public MtObject {
        MT_CLASS(cParamSet)

        cParamSet(u32 unk);

        char unk04[0x14];
    };

    char unk60[0x28];
};

#endif
