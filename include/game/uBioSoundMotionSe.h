#ifndef GAME_U_BIO_SOUND_MOTION_SE_H
#define GAME_U_BIO_SOUND_MOTION_SE_H

#include "engine/MtVector.h"
#include "engine/uSoundMotionSe.h"

class rLtSoundRequest;
class rSoundAttributeSe;

namespace mercs {

// What plays the sounds of a character. Its members are unknown.
class uBioSoundMotionSe : public uSoundMotionSe {
    MT_CLASS(uBioSoundMotionSe)

    void FUN_005ac7f8(u32 arg);
    void FUN_005ac8f4(rSoundAttributeSe* resource); // probably sets the resource
    void FUN_005ad0e0(rLtSoundRequest* resource);   // probably sets the resource
    void FUN_005ac85c(u32 request, const MtVector3& pos);
    void FUN_005ad1fc();                                  // probably stops what it plays
    void FUN_005acddc(u32 request);                       // probably plays it at the listener
    void FUN_005ace84(u32 request, const MtVector3& pos); // probably plays it at a place

    char unkB8[0x18];
};

} // namespace mercs

#endif
