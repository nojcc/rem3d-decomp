#ifndef GAME_UNK008D58C8_H
#define GAME_UNK008D58C8_H

#include "types.h"

namespace mercs {

// What it is is not known: the achievements read flags of it.
struct Unk008d58c8 {
    // Whether num of them from first on are all done. The name is ours.
    bool isDone(u32 first, u32 num) const {
        for (u32 i = first; i < num; i++) {
            if (!unk1C[i]) {
                return false;
            }
        }
        return true;
    }

    char FUN_005ce368(u32 no); // unk2C[no], or 0
    void FUN_005ce3e0(u32 no); // sets unk2C[no]

    char unk00[0x1c];
    char unk1C[16]; // probably for each of 16 things, whether it is done
    char unk2C[9];
};

extern Unk008d58c8* DAT_008d58c8;

} // namespace mercs

#endif
