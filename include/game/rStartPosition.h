#ifndef GAME_R_START_POSITION_H
#define GAME_R_START_POSITION_H

#include "engine/MtArray.h"
#include "engine/cResource.h"

namespace mercs {

class rStartPosition : public cResource {
    MT_CLASS(rStartPosition)

    rStartPosition() {
        mAttr = 22;
    }
    virtual ~rStartPosition();

    MtArray mPointArray;
};

} // namespace mercs

#endif
