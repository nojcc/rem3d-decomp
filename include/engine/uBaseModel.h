#ifndef ENGINE_U_BASE_MODEL_H
#define ENGINE_U_BASE_MODEL_H

#include "engine/uCoord.h"

// Only its place in the hierarchy and its size are declared so far.
class uBaseModel : public uCoord {
    MT_CLASS(uBaseModel)

    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();

    char unkF0[0x238 - 0xf0];
};

#endif
