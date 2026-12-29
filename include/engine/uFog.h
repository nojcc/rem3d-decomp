#ifndef ENGINE_U_FOG_H
#define ENGINE_U_FOG_H

#include "engine/MtColor.h"
#include "engine/MtHermiteCurve.h"
#include "engine/MtMatrix.h"
#include "engine/MtVector.h"
#include "engine/cDraw.h"
#include "engine/cUnit.h"
#include "engine/sScene.h"

#include <string.h>

class uFog;

namespace nDraw {
class Texture;
}

class uFog : public cUnit {
    MT_CLASS(uFog)

    uFog() {
        sScene::getInstance()->FUN_006212e8(this);
        mDrawMode = 1;
        unk30 = 1;
    }
    virtual ~uFog();
    virtual void vf10(MtPropertyList* list);
    virtual void vf40(cDraw* context) {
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

// A fog of one color, denser with the distance. The names of the members that no property gives are ours.
class uColorFog : public uFog {
    MT_CLASS(uColorFog)

    uColorFog();
    virtual ~uColorFog();
    virtual void vf10(MtPropertyList* list);
    virtual void vf24(); // probably moves
    virtual void vf40(cDraw* context);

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
