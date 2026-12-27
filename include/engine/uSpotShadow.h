#ifndef ENGINE_U_SPOT_SHADOW_H
#define ENGINE_U_SPOT_SHADOW_H

#include "engine/uShadow.h"

class uSpotShadow : public uShadow {
    MT_CLASS(uSpotShadow)

    uSpotShadow() {
        unk60 = 2;
        unk64 = 2;
        mLightPos = MtVector3(0.0f, 0.0f, 0.0f);
        mLightDir = MtVector3(0.0f, 0.0f, 1.0f);
        mLightCone = 45.0f;
        mLightSpread = 15.0f;
    }
    virtual void vf10(MtPropertyList* list);
    virtual void vf24();
    virtual void vf40(void* context);
    virtual void vf44(void* context);

    void FUN_001dbefc(void* context, u32 arg1);

    MtVector3 mLightPos;
    MtVector3 mLightDir;
    f32 mLightCone;
    f32 mLightSpread;
};

#endif
