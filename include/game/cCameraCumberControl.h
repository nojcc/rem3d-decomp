#ifndef GAME_C_CAMERA_CUMBER_CONTROL_H
#define GAME_C_CAMERA_CUMBER_CONTROL_H

#include "engine/MtObject.h"

namespace mercs {

class uCharaBase;

// Only the members used are declared.
class cCameraCumberControl : public MtObject {
    MT_CLASS(cCameraCumberControl)

    virtual ~cCameraCumberControl();

    // Probably set the two values of one of its entries.
    void FUN_0052593c(f32 value, u32 no);
    void FUN_0052594c(f32 value, u32 no);
    void FUN_00525960(uCharaBase* owner); // probably sets it up
    void FUN_00525f54(bool on);

    u8 unk04[0x28];
};

} // namespace mercs

#endif
