#ifndef GAME_UNK_CALLBACK_H
#define GAME_UNK_CALLBACK_H

#include "types.h"

namespace mercs {

void FUN_005f2150(); // what the function pointer holds until it is set

// Probably something that is called later, with two times; the name and the meaning are guesses.
struct UnkCallback {
    f32 unk00;
    f32 unk04;
    void (*unk08)();

    UnkCallback() : unk00(0.0f), unk04(0.0f), unk08(FUN_005f2150) {
    }
    ~UnkCallback() {
    }
};

} // namespace mercs

#endif
