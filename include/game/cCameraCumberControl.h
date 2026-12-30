#ifndef GAME_C_CAMERA_CUMBER_CONTROL_H
#define GAME_C_CAMERA_CUMBER_CONTROL_H

#include "engine/MtObject.h"

namespace mercs {

class uCharaBase;

// Only the members used are declared.
class cCameraCumberControl : public MtObject {
    MT_CLASS(cCameraCumberControl)

    virtual ~cCameraCumberControl();

    void FUN_00525960(uCharaBase* owner); // probably sets it up
    void FUN_00525f54(bool on);

    u8 unk04[0x28];
};

} // namespace mercs

#endif
