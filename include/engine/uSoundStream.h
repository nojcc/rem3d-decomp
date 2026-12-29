#ifndef ENGINE_U_SOUND_STREAM_H
#define ENGINE_U_SOUND_STREAM_H

#include "engine/cUnit.h"

// Nothing of it is declared yet but its registered size, 0x78.
class uSoundStream : public cUnit {
    MT_CLASS(uSoundStream)

    virtual ~uSoundStream();

    u8 unk30[0x48];
};

#endif
