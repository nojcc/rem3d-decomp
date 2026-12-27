#ifndef GAME_C_OPTION_MERCE_PARAMETER_H
#define GAME_C_OPTION_MERCE_PARAMETER_H

#include "engine/MtObject.h"

namespace mercs {

class cOptionMerceParameter : public MtObject {
    MT_CLASS(cOptionMerceParameter)

    // Probably puts the two settings into effect.
    void FUN_004ba620(bool slow);
    // Probably the first setting as a fraction.
    f32 getUnk0C() const {
        return unk0C * 0.05f;
    }

    u32 unk04;
    u32 unk08;
    u32 unk0C;
    u32 unk10;
};

} // namespace mercs

#endif
