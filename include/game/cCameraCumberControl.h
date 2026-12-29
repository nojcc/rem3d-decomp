#ifndef GAME_C_CAMERA_CUMBER_CONTROL_H
#define GAME_C_CAMERA_CUMBER_CONTROL_H

#include "engine/MtObject.h"

namespace mercs {

// Nothing of it is declared yet but its registered size, 0x2c.
class cCameraCumberControl : public MtObject {
    MT_CLASS(cCameraCumberControl)

    virtual ~cCameraCumberControl();

    u8 unk04[0x28];
};

} // namespace mercs

#endif
