#ifndef ENGINE_U_BASE_MODEL_H
#define ENGINE_U_BASE_MODEL_H

#include "engine/uCoord.h"

// Only its place in the hierarchy and its size are declared so far.
class uBaseModel : public uCoord {
    MT_CLASS(uBaseModel)

    char unkF0[0x238 - 0xf0];
};

#endif
