#ifndef ENGINE_LT_SOUND_FILE_H
#define ENGINE_LT_SOUND_FILE_H

#include "types.h"
#include <string.h>

// In the tables that lead from a number to its place in a list, a number that nothing has. The name is ours.
static const u16 LT_SOUND_NO_ID = 0xffff;

// The start of the files of the reverbs and of the category filters. The names are ours.
struct SoundSettingHeader {
    SoundSettingHeader() {
        memset(this, 0, sizeof(*this));
    }

    u32 mMagic;
    u8 mVersion;
    u16 mNum; // how many settings follow
    u32 unk08;
};

#endif
