#ifndef ENGINE_R_SOUND_ATTRIBUTE_SE_H
#define ENGINE_R_SOUND_ATTRIBUTE_SE_H

#include "engine/cResource.h"

// Only its registered size is known.
class rSoundAttributeSe : public cResource {
    MT_CLASS(rSoundAttributeSe)

    char unk60[0x8];
};

#endif
