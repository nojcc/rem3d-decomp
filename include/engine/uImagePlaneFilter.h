#ifndef ENGINE_U_IMAGE_PLANE_FILTER_H
#define ENGINE_U_IMAGE_PLANE_FILTER_H

#include "engine/MtVector.h"
#include "engine/uFilter.h"

class uImagePlaneFilter : public uFilter {
    MT_CLASS(uImagePlaneFilter)

    // Probably stores a colour as bytes.
    void FUN_0026d858(const MtVector4& color);

    char unk38[0x68];
    u8 unkA0[4]; // probably red, green, blue, alpha
    char unkA4[0x6c];
};

#endif
