#ifndef GAME_UNK_CALLBACK_H
#define GAME_UNK_CALLBACK_H

#include "types.h"

namespace mercs {

f32 FUN_005f2150(f32 t); // gives t back; what the function pointer holds until it is set
f32 FUN_005f2118(f32 t); // probably an easing curve

// Probably something that is called later, with two times; the name and the meaning are guesses.
struct UnkCallback {
    f32 unk00;
    f32 unk04;
    f32 (*unk08)(f32);

    UnkCallback() : unk00(0.0f), unk04(0.0f), unk08(FUN_005f2150) {
    }
    ~UnkCallback() {
    }
};

} // namespace mercs

#endif
