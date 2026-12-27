#ifndef GAME_OM_NET_PARAM_H
#define GAME_OM_NET_PARAM_H

#include "engine/MtObject.h"

namespace mercs {

// The base of the values a state of a character sends with its request.
class OM_NetParam : public MtObject {
    MT_CLASS(OM_NetParam)

    OM_NetParam();
    virtual ~OM_NetParam();
};

} // namespace mercs

#endif
