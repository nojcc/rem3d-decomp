#ifndef ENGINE_R_LT_SOUND_REQUEST_H
#define ENGINE_R_LT_SOUND_REQUEST_H

#include "engine/cResource.h"

// Only its registered size is known.
class rLtSoundRequest : public cResource {
    MT_CLASS(rLtSoundRequest)

    char unk60[0x28];
};

#endif
