#ifndef ENGINE_U_UNIFORM_SHADOW_H
#define ENGINE_U_UNIFORM_SHADOW_H

#include "engine/uShadow.h"

struct MtMatrix;
class cDraw;

class uUniformShadow : public uShadow {
    MT_CLASS(uUniformShadow)

    uUniformShadow() {
        unk60 = 1;
        unk64 = 1;
        mLightDir = DAT_008edaf0;
        mShadowViewSize = MtVector4(1000.0f, 10.0f, 0.0f, 0.0f);
    }
    virtual void vf10(MtPropertyList* list);
    virtual void vf24();
    virtual void vf40(cDraw* context);
    virtual void vf44(cDraw* context);

    void FUN_0023e3d8(cDraw* context, MtMatrix* view, MtMatrix* proj); // probably makes the light's two matrices

    MtVector3 mLightDir;
};

#endif
