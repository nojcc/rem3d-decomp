#ifndef GAME_S_GAME_AREA_H
#define GAME_S_GAME_AREA_H

#include "engine/sArea.h"

namespace mercs {

// The program's sArea. Only the member used is declared.
class sGameArea : public sArea {
    MT_CLASS(sGameArea)

    u32 unk3840; // bit 0 keeps the mission's systems when the area goes
    char unk3844[0x10];
};

} // namespace mercs

#endif
