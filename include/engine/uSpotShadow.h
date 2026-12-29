#ifndef ENGINE_U_SPOT_SHADOW_H
#define ENGINE_U_SPOT_SHADOW_H

#include "engine/uShadow.h"

class cDraw;

class uSpotShadow : public uShadow {
    MT_CLASS(uSpotShadow)

    uSpotShadow();
    virtual void vf10(MtPropertyList* list);
    virtual void vf24();
    virtual void vf40(cDraw* context);
    virtual void vf44(cDraw* context);

    void FUN_001dbefc(cDraw* context, u32 arg1);

    MtVector3 mLightPos;
    MtVector3 mLightDir;
    f32 mLightCone;
    f32 mLightSpread;
};

#endif
