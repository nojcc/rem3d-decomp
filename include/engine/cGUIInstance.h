#ifndef ENGINE_C_GUI_INSTANCE_H
#define ENGINE_C_GUI_INSTANCE_H

#include "engine/MtMatrix.h"
#include "engine/MtObject.h"
#include "engine/MtRect.h"
#include "engine/cGUIObject.h"

class Unk006f0944;
class rGUI;
class Draw;

// Probably an object a GUI shows: it has a parent, a list of children and a matrix. Where a property's label lacks the
// m, the member's name adds it; the names that no property gives are ours.
class cGUIInstance : public MtObject {
    MT_CLASS(cGUIInstance)

    cGUIInstance();
    virtual ~cGUIInstance() {
        cGUIInstance* next = mpChild;
        while (next) {
            cGUIInstance* child = next;
            next = child->mpNext;
            delete child;
        }
    }
    virtual void vf10(MtPropertyList* list);
    virtual void vf18();
    virtual void vf1C(MtPropertyList* list); // probably declares the events
    virtual void vf20();
    // The original has zero in the slot of vf24: nothing is known of its body.
    virtual void vf24();
    virtual void vf28(f32 delta) = 0;
    virtual void vf2C(Draw* context);
    virtual void vf30(Draw* context) = 0;
    virtual void vf34(Draw* context);
    virtual void vf38(const MtMatrix& matrix, const MtRect& rect) = 0;
    virtual void vf3C() const;              // const, as the link order of cGUIInstMessage's shows
    virtual void* vf40(u32 size);           // allocates
    virtual void vf44(void* p);             // frees
    virtual void vf48(const void* data);    // probably reads what a layout holds for it
    virtual void vf4C(cGUIInstance* other); // probably gives that to a copy

    // Behind the properties Visible, DrawUpper, DrawLower, Play, Mouse Reaction and Priority, in that order.
    bool FUN_006c062c() const;
    void FUN_001ef210(bool value);
    bool FUN_006bfc58() const;
    void FUN_001ef48c(bool value);
    bool FUN_006bfc48() const;
    void FUN_001ef474(bool value);
    bool FUN_006c0604() const;
    void FUN_001eff4c(bool value);
    bool FUN_006bfc68() const;
    void FUN_001ef9a4(bool value);
    u32 FUN_006bfc40() const;
    void FUN_001ef40c(u32 value);

    bool FUN_006c061c() const;                                     // mFlag's bit 3
    void FUN_001ef444();                                           // sets the parents of all descendants
    cGUIInstance* FUN_001ef9bc(u32 id);                            // this instance or a descendant with the id
    void FUN_001eff64(cGUIInstance* child);                        // adds a child
    void FUN_001ef4a4(const MtMatrix& matrix, const MtRect& rect); // vf38 on this and its descendants
    void FUN_001efe7c(f32 delta);                                  // vf28 likewise

    // A helper; the name is ours. Bit 19 is set while a walk over the tree is inside this instance.
    bool isVisited() const {
        return (mFlag & 0x80000) != 0;
    }
    void setVisited(bool value);
    void setDirty(bool value);

    enum {
        FLAG_DIRTY = 0x10000, // probably: the matrix has to be made again
        FLAG_20 = 0x100000
    };

    u32 unk04;
    MtMatrix mMatrix;
    Unk006f0944* unk48; // probably the GUI this belongs to
    rGUI* unk4C;        // only ever set from uGUI::mpResource
    u32 mId;
    s32 unk54;
    u32 mFlag;
    u32 mPriority;
    u32 unk60 : 16;
    u32 unk62 : 16;
    const cGUIObject::Unk60* unk64; // unk62 values given to properties when the instance starts, in the resource
    cGUIInstance* mpChild;
    cGUIInstance* mpNext;
    cGUIInstance* mpParent;
};

#endif
