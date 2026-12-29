#ifndef ENGINE_C_GUI_INST_NULL_H
#define ENGINE_C_GUI_INST_NULL_H

#include "engine/MtColor.h"
#include "engine/cGUIInstance.h"

// Probably a GUI instance with a position, scale, rotation and colours. Where a property's label lacks the m, the
// member's name adds it; the names that no property gives are ours.
class cGUIInstNull : public cGUIInstance {
    MT_CLASS(cGUIInstNull)

    cGUIInstNull();
    virtual ~cGUIInstNull();
    virtual void vf10(MtPropertyList* list);
    virtual void vf28(f32 delta);
    virtual void vf2C(Draw* context);
    virtual void vf30(Draw* context);
    virtual void vf34(Draw* context);
    virtual void vf38(const MtMatrix& matrix, const MtRect& rect);

    u32 getDrawPass() const;
    void setDrawPass(u32 pass);
    u32 getDepthState() const;
    void setDepthState(u32 state);
    u32 getAlignment() const;
    void setAlignment(u32 alignment);
    u32 getColorControl() const;
    void setColorControl(u32 control);
    MtColor getAmbientColor() const;
    void setAmbientColor(const MtColor& color);
    MtVector4 getColorScale() const;
    void setColorScale(const MtVector4& scale);
    void FUN_001ed28c(const MtVector4& pos);
    f32 FUN_006bfa44() const; // the next three read mPos
    f32 FUN_006bfa4c() const;
    f32 FUN_006bfa54() const;
    void FUN_001ed47c(f32 x);
    void FUN_001ed4a0(f32 y);
    void FUN_001ed4c4(f32 z);
    f32 FUN_006bfb34() const; // the next three read mScale
    f32 FUN_006bfb3c() const;
    f32 FUN_006bfb44() const;
    void FUN_001ee0cc(f32 x);
    void FUN_001ee10c(f32 y);
    void FUN_001ee14c(f32 z);
    f32 getRotationX() const; // degrees; the member is in radians
    f32 getRotationY() const;
    f32 getRotationZ() const;
    void setRotationX(f32 degrees);
    void setRotationY(f32 degrees);
    void setRotationZ(f32 degrees);
    void FUN_001ed338(Draw* context); // probably applies the draw state

    u32 mDrawPass : 4;
    u32 mDepthState : 4;
    u32 mAlignment : 4;
    u32 mColorControl : 4;
    u32 unk74_16 : 16;
    MtColor mAmbientColor;
    u32 unk7C;
    MtVector4 mColorScale;
    MtVector4 mPos;
    MtVector3 mScale;
    MtVector3 mRotation;
};

#endif
