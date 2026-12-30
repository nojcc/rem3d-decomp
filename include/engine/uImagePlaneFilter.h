#ifndef ENGINE_U_IMAGE_PLANE_FILTER_H
#define ENGINE_U_IMAGE_PLANE_FILTER_H

#include "engine/MtVector.h"
#include "engine/uFilter.h"

class rTexture;

class uImagePlaneFilter : public uFilter {
    MT_CLASS(uImagePlaneFilter)

    // The position and the scale. An assignment copies it as a whole, where one of MtVector2 goes component by
    // component. The name is ours.
    struct Pair {
        f32 x, y;

        Pair() {
        }
        Pair(f32 x, f32 y) : x(x), y(y) {
        }
    };

    uImagePlaneFilter();
    virtual ~uImagePlaneFilter();
    virtual void vf10(MtPropertyList* list);
    virtual void vf20();
    virtual void vf2C(cDraw* draw);

    // The functions of the properties.
    MtVector4 FUN_0026d818() const;
    rTexture* FUN_0026b310() const;
    Pair FUN_0026d7f0() const;
    void FUN_0026d7fc(const Pair& v);
    Pair FUN_0026d83c() const;
    void FUN_0026d8e4(const Pair& v);
    f32 FUN_0026d810() const;
    void FUN_0026d848(f32 angle);
    // Probably stores a colour as bytes.
    void FUN_0026d858(const MtVector4& color);
    // Probably sets the texture that is drawn.
    void FUN_0026b318(rTexture* texture);
    // The names are ours.
    void setPos(const Pair& v) {
        mPos = v;
        unk84 = true;
    }
    void setScale(const Pair& v) {
        mScale = v;
        unk84 = true;
    }

    MtVector4 mColor;
    rTexture* mpTexture;
    Pair mPos;
    Pair mScale;
    char unk5C[0x24];
    f32 mAngle;
    bool unk84; // probably set when the values above have changed
    char unk85[0x1b];
    u8 unkA0[4]; // probably red, green, blue, alpha
    char unkA4[0x68];
    s32 mBlendType;
};

#endif
