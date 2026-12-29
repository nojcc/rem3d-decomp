#ifndef ENGINE_U_POINT_SHADOW_H
#define ENGINE_U_POINT_SHADOW_H

#include "engine/uShadow.h"

class cDraw;

class uPointShadow : public uShadow {
    MT_CLASS(uPointShadow)

    uPointShadow() {
        unk60 = 3;
        unk64 = 3;
        mMapSize = 0x200;
        mLightPos = DAT_008edab0;
    }
    virtual void vf10(MtPropertyList* list);
    virtual void vf24();
    virtual void vf40(cDraw* context);
    virtual void vf44(cDraw* context);
    virtual void vf48();

    void FUN_001fa9a8(cDraw* context, u32 arg1);

    MtVector3 mLightPos;
};

#endif
