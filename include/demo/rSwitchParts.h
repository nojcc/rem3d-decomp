#ifndef DEMO_R_SWITCH_PARTS_H
#define DEMO_R_SWITCH_PARTS_H

#include "engine/cResource.h"

namespace app {

// 120 bytes. Its members and functions are not written yet.
class rSwitchParts : public cResource {
    MT_CLASS(rSwitchParts)

    char unk60[0x18];
};

} // namespace app

#endif
