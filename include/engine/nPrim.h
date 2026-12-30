#ifndef ENGINE_N_PRIM_H
#define ENGINE_N_PRIM_H

#include "engine/MtColor.h"
#include "engine/MtObject.h"
#include "engine/MtVector.h"

namespace nPrim {

// A rectangle of a texture, in its texels. The names are ours.
struct TexRect {
    TexRect(u32 x, u32 y, u32 w, u32 h) : x(x), y(y), w(w), h(h) {
    }
    u32 x : 16;
    u32 y : 16;
    u32 w : 16;
    u32 h : 16;
};

// Probably a vertex of a primitive. The member names are the property names.
class PrimVertex : public MtObject {
    MT_CLASS(PrimVertex)

    // Which of the members are properties. The names are ours.
    enum Elements {
        ELEMENT_POS = 0x01,
        ELEMENT_COLOR = 0x02,
        ELEMENT_SCALE = 0x04,
        ELEMENT_HDR_INTENSITY = 0x08,
        ELEMENT_BINORMAL = 0x10,
        ELEMENT_TEX_COORD = 0x20,
        ELEMENT_NORMAL = 0x40,
        ELEMENT_TANGENT = 0x80
    };

    PrimVertex()
        : mPos(DAT_008edab0), mColor(0u), mScale(1.0f), mHdrIntensity(0x100), mBinormal(0), unk20(0), mTexCoordU(0.0f),
          mTexCoordV(0.0f), mNormal(DAT_008edab0), mTangent(DAT_008edab0), unk50(-1) {
    }
    virtual ~PrimVertex() {
    }
    virtual void vf10(MtPropertyList* list);

    MtFloat3 mPos;
    MtColor mColor;
    f32 mScale;
    u32 mHdrIntensity;
    u32 mBinormal;
    u32 unk20;
    f32 mTexCoordU;
    f32 mTexCoordV;
    MtVector3 mNormal;
    MtVector3 mTangent;
    u32 unk50; // the Elements
};

// Probably the sort key of a position: how far it is from the plane, scaled, and no more than 0x7ffd.
s32 FUN_00602adc(const MtVector3& position, const MtVector4& plane, f32 scale);

} // namespace nPrim

#endif
