#ifndef ENGINE_U_SOUND_MOTION_SE_H
#define ENGINE_U_SOUND_MOTION_SE_H

#include "engine/cUnit.h"

// Probably plays the sounds of a model's motions. Its members are unknown.
class uSoundMotionSe : public cUnit {
    MT_CLASS(uSoundMotionSe)

    char unk30[0x88];
};

#endif
