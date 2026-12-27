#ifndef ENGINE_U_FOG_H
#define ENGINE_U_FOG_H

#include "engine/MtColor.h"
#include "engine/MtHermiteCurve.h"
#include "engine/MtMatrix.h"
#include "engine/MtVector.h"
#include "engine/cUnit.h"

#include <string.h>

class uFog;

namespace nDraw {
class Texture;
}

// Probably the list of the fogs that exist.
class Unk008be824 {
  public:
    static Unk008be824* mpInstance; // the only one; unlike most such pointers, not volatile
    static Unk008be824* getInstance() {
        return mpInstance;
    }

    void FUN_006212e8(uFog* fog); // probably adds
    void FUN_0062133c(uFog* fog); // probably removes
};

// Probably the state of a draw context. Only what a fog sets is known.
struct Unk006ab550 {
    u8 unk00[0x1a0];
    u32 unk1A0; // bit 0: unk1A4 changed
    const void* unk1A4;
    u8 unk1A8[0x5c];
    const void* unk204;

    void set(const void* p) {
        unk204 = p;
        if (unk1A4 != p) {
            unk1A4 = p;
            unk1A0 |= 1;
        }
    }
};

class uFog : public cUnit {
    MT_CLASS(uFog)

    uFog() {
        Unk008be824::getInstance()->FUN_006212e8(this);
        mDrawMode = 1;
        unk30 = 1;
    }
    virtual ~uFog();
    virtual void vf10(MtPropertyList* list);
    virtual void vf40(Unk006ab550* context) {
    } // gives the fog to what is drawn

    u32 unk30;
};

// Probably what a fog looks like to the draw context. Only what a fog sets is known.
struct Unk006ab59c {
    u32 unk00_0 : 3;
    u32 unk00_3 : 13;
    u32 unk00_16 : 1;
    u32 unk00_17 : 15;
    MtColor unk04;
    u32 unk08[5];
    nDraw::Texture* unk1C;
    u32 unk20[3];
};

extern const Unk006ab59c DAT_00840058; // what is given for no fog

// A fog of one color, denser with the distance.
class uColorFog : public uFog {
    MT_CLASS(uColorFog)

    uColorFog();
    virtual ~uColorFog();
    virtual void vf10(MtPropertyList* list);
    virtual void vf24(); // probably moves
    virtual void vf40(Unk006ab550* context);

    u32 getDistanceType() const {
        return mDistanceType;
    }
    void setDistanceType(u32 type);
    f32 getDensity() const {
        return mDensity;
    }
    void setDensity(f32 density);
    f32 getExponentDensity() const {
        return mExponentDensity;
    }
    void setExponentDensity(f32 density);
    f32 getStart() const {
        return mStart;
    }
    void setStart(f32 start);
    f32 getEnd() const {
        return mEnd;
    }
    void setEnd(f32 end);
    MtHermiteCurve FUN_007206f8() const {
        return mCurve;
    }
    void FUN_006ab4a4(const MtHermiteCurve& curve);
    MtVector3 getColor() const {
        return mColor;
    }
    void setColor(const MtVector3& color);

    u32 mDistanceType; // picks the curve; 0 is no fog
    MtVector3 mColor;
    f32 mStart;
    f32 mEnd;
    f32 mDensity;
    f32 mExponentDensity;
    MtHermiteCurve mCurve;
    nDraw::Texture* mpTexture; // the curve, sampled
    bool mDirty;               // mpTexture has to be made again
    MtMatrix unkA0;            // the projection mpTexture was made for
    Unk006ab59c unkE0;
};

#endif
