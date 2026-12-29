#ifndef ENGINE_C_GUI_OBJ_2D_H
#define ENGINE_C_GUI_OBJ_2D_H

#include "engine/MtVector.h"
#include "engine/cGUIObject.h"

// Probably an element placed in two dimensions. Where a property's label lacks the m, the member's name adds it; the
// names that no property gives are ours.
class cGUIObj2D : public cGUIObject {
    MT_CLASS(cGUIObj2D)

    cGUIObj2D();
    virtual void vf10(MtPropertyList* list);
    virtual void vf30(const MtMatrix& matrix);

    // The accessors of the position: the link order rules out names such as getPosX.
    void FUN_00696ca0(f32 x); // PosX
    f32 FUN_0071f560() const;
    void FUN_00696cd4(f32 y); // PosY
    f32 FUN_0071f568() const;
    void FUN_00696d08(f32 z); // PosZ
    f32 FUN_0071f570() const;
    void setRotationX(f32 degrees);
    f32 getRotationX() const;
    void setRotationY(f32 degrees);
    f32 getRotationY() const;
    void setRotationZ(f32 degrees);
    f32 getRotationZ() const;
    void setControlPoint(u32 point);
    u32 getControlPoint() const;

    // The edges of a rectangle of the size around the control point: left, top, right, bottom.
    void FUN_0071f5c0(f32* edges, const f32* size) const;
    // Its four corners in the space the matrix leads to.
    void FUN_0071f690(MtVector4* corners, const f32* size) const;

    MtVector4 mPos;
    MtVector4 mRotation;   // in radians; the last value is not used
    u32 mControlPoint : 4; // two bits for each direction: at the start, the middle or the end
    u32 unkA0_4 : 28;
};

#endif
