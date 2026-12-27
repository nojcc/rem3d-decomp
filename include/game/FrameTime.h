#ifndef GAME_FRAME_TIME_H
#define GAME_FRAME_TIME_H

#include "engine/sMain.h"

namespace mercs {

// Frames of the game's time in seconds. The name is ours.
inline f32 toSeconds(f32 frames) {
    f32 second = 1.0f / sMain::getInstance()->mFps;
    return frames * second;
}

} // namespace mercs

#endif
