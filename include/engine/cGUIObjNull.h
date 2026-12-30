#ifndef ENGINE_C_GUI_OBJ_NULL_H
#define ENGINE_C_GUI_OBJ_NULL_H

#include "engine/cGUIObj2D.h"

// Probably an element that only places its children. Where a property's label lacks the m, the member's name adds it.
class cGUIObjNull : public cGUIObj2D {
    MT_CLASS(cGUIObjNull)

    cGUIObjNull() : mScale(1.0f, 1.0f, 1.0f, 0.0f) {
    }
    virtual ~cGUIObjNull();
    virtual void vf10(MtPropertyList* list);
    virtual void vf30(const MtMatrix& matrix);

    // Behind the properties SclX, SclY and SclZ.
    f32 FUN_006bd7a4() const;
    void FUN_001c9808(f32 scale);
    f32 FUN_006bd7ac() const;
    void FUN_001c9848(f32 scale);
    f32 FUN_006bd7b4() const;
    void FUN_001c9888(f32 scale);

    MtVector4 mScale; // the last value is not used, probably
};

// Probably the root of the animations of its children, which are run apart from its own.
class cGUIObjChildAnimationRoot : public cGUIObjNull {
    MT_CLASS(cGUIObjChildAnimationRoot)

    cGUIObjChildAnimationRoot() {
        mChildAnimPlay = 1;
        mFlag |= FLAG_400000;
    }
    virtual ~cGUIObjChildAnimationRoot();
    virtual void vf10(MtPropertyList* list);
    virtual cGUIObject* vf18(u32 id);

    bool FUN_006d5988() const; // ChildAnimPlay
    void FUN_0031eefc(bool value);
    void FUN_0031ef14(s32 frame); // ChildAnimFrame: moves every descendant to a frame
    void FUN_0031ef84(cGUIObject* object, f32 frame);

    u32 mChildAnimPlay : 1;
    u32 unkB8_1 : 31;
};

#endif
