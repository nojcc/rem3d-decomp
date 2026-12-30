#ifndef ENGINE_U_SOUND_MOTION_SE_H
#define ENGINE_U_SOUND_MOTION_SE_H

#include "engine/cUnit.h"

class rSoundMotionSe;

// Probably plays the sounds of a model's motions. Its members are unknown.
class uSoundMotionSe : public cUnit {
    MT_CLASS(uSoundMotionSe)

    void FUN_0023a5c4(rSoundMotionSe* resource); // probably sets the resource

    char unk30[0x88];
};

#endif
