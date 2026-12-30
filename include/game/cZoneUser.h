#ifndef GAME_C_ZONE_USER_H
#define GAME_C_ZONE_USER_H

#include "engine/MtObject.h"

namespace mercs {

class uCharaBase;

// Only the members used are declared.
class cZoneUser : public MtObject {
    MT_CLASS(cZoneUser)

    virtual ~cZoneUser();
    virtual void vf18(uCharaBase* owner);

    void FUN_004eaf40(u32 kind); // probably sets what it is for the zones

    u8 unk04[0x20];
};

} // namespace mercs

#endif
