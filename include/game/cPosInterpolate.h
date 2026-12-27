#ifndef GAME_C_POS_INTERPOLATE_H
#define GAME_C_POS_INTERPOLATE_H

#include "engine/MtObject.h"

namespace mercs {

// Probably moves a position to another over some frames.
class cPosInterpolate : public MtObject {
    MT_CLASS(cPosInterpolate)

    cPosInterpolate();
    virtual ~cPosInterpolate();

    char unk04[0x3c];
};

} // namespace mercs

#endif
