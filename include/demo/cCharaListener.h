#ifndef DEMO_C_CHARA_LISTENER_H
#define DEMO_C_CHARA_LISTENER_H

#include "engine/MtVector.h"
#include "engine/cZoneListener.h"
#include "engine/uCoord.h"

namespace app {

class cCharaListener : public cZoneListener {
    MT_CLASS(cCharaListener)

    virtual ~cCharaListener();
    // Probably the place of what it listens for.
    virtual MtVector3 vf1C();

    uCoord* unk10;
    char unk14[0x18];
};

} // namespace app

#endif
