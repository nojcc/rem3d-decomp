#ifndef ENGINE_U_SHADOW_H
#define ENGINE_U_SHADOW_H

#include "engine/MtVector.h"
#include "engine/cUnit.h"

struct MtMatrix;
class MtPropertyList;
struct MtRect;
class cDraw;

namespace nDraw {
class RasterizerState;
class SamplerState;
class Texture;
} // namespace nDraw

// The base of the units that make a shadow map. The names of the accessors are made from the property names. The names
// of the members that no property gives are ours.
class uShadow : public cUnit {
    MT_CLASS(uShadow)

    uShadow();
    virtual ~uShadow();
    virtual void vf18();
    virtual void vf2C(cDraw* context);
    virtual void vf40(cDraw* context); // hands the sampler of the map to what is drawn
    virtual void vf44(cDraw* context) {
    }
    virtual void vf48(); // probably makes the depth map

    void FUN_0066b430(MtPropertyList* list); // declares the properties that all shadows have

    // Draws what casts the shadow into the part of the map, or into one of its faces.
    void FUN_0066b12c(cDraw* context, const MtMatrix& view, const MtMatrix& proj, const MtRect& rect, u32 face);

    void updateRasterizerState(); // makes the state anew; the name is ours
    // Drops a light that is being removed. The name is ours.
    void checkTargetLight();

    u32 getMapSize() const {
        return mMapSize;
    }
    void setMapSize(u32 size);
    f32 getShadowViewDistance() const {
        return mShadowViewDistance;
    }
    void setShadowViewDistance(f32 distance);
    f32 getShadowDepthBias() const {
        return mShadowDepthBias;
    }
    void setShadowDepthBias(f32 bias);
    f32 getShadowDepthScale() const {
        return mShadowDepthScale;
    }
    void setShadowDepthScale(f32 scale);
    f32 getBackforwardViewDistance() const {
        return mBackforwardViewDistance;
    }
    void setBackforwardViewDistance(f32 distance);
    s8 isStandBy() const {
        return mStandBy;
    }
    void setStandBy(bool standBy);

    nDraw::Texture* mpDepthMap;
    u32 mShadowGroup;
    f32 mShadowDepthBias;
    f32 mShadowDepthScale;
    f32 mShadowViewDistance;
    MtVector4 mShadowViewSize;
    f32 mBackforwardViewDistance;
    f32 mAlphaThreshold;
    u32 unk60; // the kind of shadow: 1, 2 or 3
    u32 unk64; // set to the same
    MtObject* mpTargetLight;
    u32 mMapSize;
    bool mTargetLightEnable;
    s8 mStandBy;
    bool unk72;                                // probably set once the unit has started
    nDraw::RasterizerState* mpRasterizerState; // the names of the two states are ours
    nDraw::SamplerState* mpSamplerState;
    bool unk7C; // set when a setting changes
    bool unk7D;
};

#endif
