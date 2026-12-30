#ifndef ENGINE_R_SOUND_MOTION_SE_H
#define ENGINE_R_SOUND_MOTION_SE_H

#include "engine/cResource.h"

// Only its registered size is known.
class rSoundMotionSe : public cResource {
    MT_CLASS(rSoundMotionSe)

    char unk60[0x28];
};

#endif
