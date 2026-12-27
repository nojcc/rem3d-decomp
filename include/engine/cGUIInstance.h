#ifndef ENGINE_C_GUI_INSTANCE_H
#define ENGINE_C_GUI_INSTANCE_H

#include "engine/MtMatrix.h"
#include "engine/MtObject.h"

class Unk006f0944;
class Unk0046b3d0;

// Probably an object a GUI shows: it has a parent, a list of children and a matrix.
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
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24() {
    } // removed from every vtable in the image
    virtual void vf28(f32 delta) = 0;
    virtual void vf2C(Unk0046b3d0* context);
    virtual void vf30(Unk0046b3d0* context) = 0;
    virtual void vf34(Unk0046b3d0* context);
    virtual void vf38(const MtMatrix& matrix, const s32* rect) = 0;
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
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

    enum {
        FLAG_DIRTY = 0x10000, // probably: the matrix has to be made again
        FLAG_20 = 0x100000
    };

    u32 unk04;
    MtMatrix mMatrix;
    Unk006f0944* unk48; // probably the GUI this belongs to
    u32 unk4C;
    u32 mId;
    s32 unk54;
    u32 mFlag;
    u32 mPriority;
    u32 unk60 : 16;
    u32 unk62 : 16;
    u32 unk64;
    cGUIInstance* mpChild;
    cGUIInstance* mpNext;
    cGUIInstance* mpParent;
};

#endif
