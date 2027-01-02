#include "game/uMajiniBigman.h"
#include "engine/MtNullptr.h"
#include "game/cCameraCumberControl.h"
#include "game/uBioSoundMotionSe.h"

namespace mercs {

// The resources that a uMajiniBigman loads.
extern Unk004e8b24Entry DAT_008abb00[19];

MT_NEW_INSTANCE(uMajiniBigman)

Unk004e8b24List uMajiniBigman::vf70() const {
    Unk004e8b24List list;
    list.set(DAT_008abb00);
    return list;
}

void uMajiniBigman::vf78() {
    uMajini::vf78();
    cCameraCumberControl* control = mCameraCumberControl.get();
    control->FUN_0052593c(80.0f, 0);
    control->FUN_0052594c(70.0f, 0);
    control->FUN_0052593c(45.0f, 1);
    control->FUN_0052594c(42.0f, 1);
}

void uMajiniBigman::vfB4(const Unk00498bf0& hit, cCharaEffect::Handle& effect) {
    if (hit.unk58 & 0x20000) {
        mCharaEffect->FUN_005c4e58(0, -1, nullptr);
        mCharaEffect->FUN_005c4e58(1, -1, nullptr);
        FUN_004faa68();
    }
    if (hit.unk58 & 0x1000) {
        mMotionSe->FUN_005ac85c(43, getPos());
    } else if (hit.unk58 & 0x7f) {
        mMotionSe->FUN_005ac85c(42, getPos());
    }
    if (!(hit.unk5C & 0x10)) {
        uCharaBase::vfB4(hit, effect);
    }
}

} // namespace mercs
