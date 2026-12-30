#ifndef ENGINE_C_GUI_OBJ_POLYGON_H
#define ENGINE_C_GUI_OBJ_POLYGON_H

#include "engine/MtColor.h"
#include "engine/MtFloat2.h"
#include "engine/cGUIObj2D.h"
#include "engine/sGUI.h"

// Probably a rectangle of one polygon with a colour at each corner. Where a property's label lacks the m, the member's
// name adds it; the names that no property gives are ours.
class cGUIObjPolygon : public cGUIObj2D {
    MT_CLASS(cGUIObjPolygon)

    cGUIObjPolygon();
    // The destructors of the classes derived from this one hold its body.
    virtual ~cGUIObjPolygon() {
        sGUI::getInstance()->FUN_00471670(mPolygon);
    }
    virtual void vf24(Draw* context); // declared first: the table of virtual functions goes with it
    virtual void vf10(MtPropertyList* list);
    virtual void vf28(Draw* context);
    virtual void vf2C(Draw* context);
    virtual bool vf34(s32 x, s32 y) const;

    // Behind the properties, from Mask to VertexColorRight.
    u32 FUN_006c4128() const; // Mask
    void FUN_00227cd4(u32 mask);
    u32 FUN_006c4134() const; // BlendState
    void FUN_00227cec(u32 state);
    MtFloat2 FUN_006c420c() const; // Size
    void FUN_00228e88(const MtFloat2& size);
    u32 FUN_006c41a4() const; // Reverse
    void FUN_00228564(bool reverse);
    MtColor FUN_006c415c() const; // VertexColorLT
    void FUN_00228468(const MtColor& color);
    MtColor FUN_006c4174() const; // VertexColorRT
    void FUN_002284b8(const MtColor& color);
    MtColor FUN_006c4150() const; // VertexColorLB
    void FUN_00228440(const MtColor& color);
    MtColor FUN_006c4168() const; // VertexColorRB
    void FUN_00228490(const MtColor& color);
    MtColor FUN_006c4180() const; // VertexColorUp
    void FUN_002284e0(const MtColor& color);
    MtColor FUN_006c418c() const; // VertexColorDown
    void FUN_0022850c(const MtColor& color);
    MtColor FUN_006c4198() const; // VertexColorLeft
    void FUN_00228538(const MtColor& color);
    MtColor FUN_006c41b4() const; // VertexColorRight
    void FUN_0022858c(const MtColor& color);
    MtColor FUN_006c4144() const; // VertexColor
    void FUN_0022840c(const MtColor& color);

    MtColor mVertexColorLT;
    MtColor mVertexColorRT;
    MtColor mVertexColorLB;
    MtColor mVertexColorRB;
    MtFloat2 mSize;
    u32 mPolygon : 16; // of sGUI's polygons
    u32 unkBC_16 : 16;
    u32 mMask : 4;
    u32 mBlendState : 8;
    u32 mReverse : 1;
};

#endif
