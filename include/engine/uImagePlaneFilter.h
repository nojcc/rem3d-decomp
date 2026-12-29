#ifndef ENGINE_U_IMAGE_PLANE_FILTER_H
#define ENGINE_U_IMAGE_PLANE_FILTER_H

#include "engine/MtVector.h"
#include "engine/uFilter.h"

class rTexture;

class uImagePlaneFilter : public uFilter {
    MT_CLASS(uImagePlaneFilter)

    uImagePlaneFilter();
    virtual ~uImagePlaneFilter();
    virtual void vf10(MtPropertyList* list);
    virtual void vf20();
    virtual void vf2C(cDraw* draw);

    // Probably stores a colour as bytes.
    void FUN_0026d858(const MtVector4& color);
    // Probably sets the texture that is drawn.
    void FUN_0026b318(rTexture* texture);
    // Probably the corners of the part of the texture that is drawn. The names are ours.
    void setUnk4C(const MtVector2& v) {
        unk4C = v;
        unk84 = true;
    }
    void setUnk54(const MtVector2& v) {
        unk54 = v;
        unk84 = true;
    }

    MtVector4 unk38; // probably the colour
    rTexture* unk48;
    MtVector2 unk4C;
    MtVector2 unk54;
    char unk5C[0x28];
    bool unk84; // probably set when the values above have changed
    char unk85[0x1b];
    u8 unkA0[4]; // probably red, green, blue, alpha
    char unkA4[0x68];
    u32 unk10C;
};

#endif
