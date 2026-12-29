#ifndef GAME_C_ZONE_USER_H
#define GAME_C_ZONE_USER_H

#include "engine/MtObject.h"

namespace mercs {

// Nothing of it is declared yet but its registered size, 0x24.
class cZoneUser : public MtObject {
    MT_CLASS(cZoneUser)

    virtual ~cZoneUser();

    u8 unk04[0x20];
};

} // namespace mercs

#endif
