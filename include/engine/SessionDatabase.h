#ifndef ENGINE_SESSION_DATABASE_H
#define ENGINE_SESSION_DATABASE_H

#include "engine/MtDTI.h"

namespace nNetwork {

class SessionDatabase : public MtObject {
    MT_CLASS(SessionDatabase)

    u8 unk0004[0x7a18];
    u32 unk7A1C; // probably a player's number
    u32 unk7A20;
};

} // namespace nNetwork

#endif
