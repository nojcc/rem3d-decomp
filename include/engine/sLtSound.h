#ifndef ENGINE_S_LT_SOUND_H
#define ENGINE_S_LT_SOUND_H

#include "engine/cSystem.h"

class sLtSound : public cSystem {
    MT_CLASS(sLtSound)

    class CategoryFilter : public MtObject {
        MT_CLASS(CategoryFilter)

        virtual ~CategoryFilter();

        char unk04[0x14];
    };

    char unk14[0xa1e4];
};

#endif
