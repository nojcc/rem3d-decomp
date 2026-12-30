#ifndef ENGINE_C_GUI_OBJ_COLOR_ADJUST_H
#define ENGINE_C_GUI_OBJ_COLOR_ADJUST_H

#include "engine/MtColor.h"
#include "engine/MtVector.h"
#include "engine/cGUIObject.h"

// Probably changes the colours of what is drawn inside it. Where a property's label lacks the m, the member's name adds
// it.
class cGUIObjColorAdjust : public cGUIObject {
    MT_CLASS(cGUIObjColorAdjust)

    cGUIObjColorAdjust() : mColorControl(0), mAmbientColor(0, 0, 0, 0), mColorScale(1.0f, 1.0f, 1.0f, 1.0f) {
    }
    virtual ~cGUIObjColorAdjust();
    virtual void vf10(MtPropertyList* list);
    virtual void vf24(Draw* context);
    virtual void vf2C(Draw* context);

    // Behind the properties.
    u32 FUN_006cddb0() const; // ColorControl
    void FUN_00274a9c(u32 control);
    MtVector4 FUN_006cdd80() const; // ColorScale
    void FUN_002747f0(const MtVector4& scale);
    MtColor FUN_006cdda4() const; // AmbientColor
    void FUN_00274a90(const MtColor& color);

    u32 mColorControl : 4; // the colours change at 0
    u32 unk7C_4 : 28;
    MtColor mAmbientColor;
    MtVector4 mColorScale;
};

#endif
