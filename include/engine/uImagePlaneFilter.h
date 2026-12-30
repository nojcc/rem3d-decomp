#ifndef ENGINE_U_IMAGE_PLANE_FILTER_H
#define ENGINE_U_IMAGE_PLANE_FILTER_H

#include "engine/MtVector.h"
#include "engine/uFilter.h"

class rTexture;

class uImagePlaneFilter : public uFilter {
    MT_CLASS(uImagePlaneFilter)

    // Probably a corner of the part of the texture that is drawn. An assignment copies it as a whole, where one of
    // MtVector2 goes component by component. The name is ours.
    struct Corner {
        f32 x, y;

        Corner() {
        }
        Corner(f32 x, f32 y) : x(x), y(y) {
        }
    };

    uImagePlaneFilter();
    virtual ~uImagePlaneFilter();
    virtual void vf10(MtPropertyList* list);
    virtual void vf20();
    virtual void vf2C(cDraw* draw);

    // Probably stores a colour as bytes.
    void FUN_0026d858(const MtVector4& color);
    // Probably sets the texture that is drawn.
    void FUN_0026b318(rTexture* texture);
    // The names are ours.
    void setUnk4C(const Corner& v) {
        unk4C = v;
        unk84 = true;
    }
    void setUnk54(const Corner& v) {
        unk54 = v;
        unk84 = true;
    }

    MtVector4 unk38; // probably the colour
    rTexture* unk48;
    Corner unk4C;
    Corner unk54;
    char unk5C[0x28];
    bool unk84; // probably set when the values above have changed
    char unk85[0x1b];
    u8 unkA0[4]; // probably red, green, blue, alpha
    char unkA4[0x68];
    u32 unk10C;
};

#endif
