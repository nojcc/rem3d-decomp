#ifndef ENGINE_S_LT_PRIMITIVE_H
#define ENGINE_S_LT_PRIMITIVE_H

#include "engine/MtSingleton.h"
#include "engine/cSystem.h"
#include "engine/cBlendState.h"
#include "engine/cPrim.h"
#include "engine/cPrimBufferManager.h"
#include "engine/cPrimTagManager.h"
#include "engine/cPrimTexHandleManager.h"
#include "engine/MtPropertyList.h"

class cDraw;

// The names of the members that no property gives are ours.
class sLtPrimitive : public cSystem {
    MT_CLASS(sLtPrimitive)

    MT_PLAIN_SINGLETON(sLtPrimitive)

    enum {
        PRIM_NUM = 1, // the name is ours
    };

    // What vf40 draws. The names of the members are ours.
    struct DrawList {
        u32 unk0;
        cPrimTagList::SortEntry* mpEntries;
        u32 mNum;
    };

    // The name is ours.
    void addSpriteOffset(MtPropertyList* list) {
        list->FUN_002234b8(MtProperty(this, "mSpriteOffsetX", &mSpriteOffsetX));
        list->FUN_002234b8(MtProperty(this, "mSpriteOffsetY", &mSpriteOffsetY));
    }

    sLtPrimitive() {
    }
    sLtPrimitive(u32 vertexSize, u32 indexSize, u32 tagNum);
    virtual ~sLtPrimitive();
    virtual void vf10(MtPropertyList* list);
    virtual void vf1C() {
    }
    virtual void vf20() {
    } // removed from the vtable
    virtual void vf24() {
    } // removed from the vtable
    virtual void vf28();
    virtual void vf2C() {
    }
    virtual cPrimTagList::Result vf30();
    virtual cPrimTagList::Result vf34(cDraw* context);
    virtual void vf38(u32 vertexSize, u32 indexSize, u32 tagNum);
    virtual void vf3C() {
    } // removed from the vtable
    virtual void vf40(cDraw* context, DrawList* list);
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();

    cPrim* FUN_001f7714(cDraw* context, u32 type, const void* owner);
    cPrim* FUN_001f774c(cDraw* context, u32 type, const void* owner);

    u32 unk14; // probably the state: 0 made, 1 set up, 2 destroyed
    u32 unk18[3];
    cPrim* mpPrim[PRIM_NUM];
    u32 unk28[4];
    u32 unk38; // the number of cPrim objects
    cPrimTexHandleManager* mpTexHandleManager;
    cPrimBufferManager* mpBufferManager;
    cPrimTagManager* mpTagManager;
    cBlendState unk48;
    u32 mPrimModelLtNum;
    f32 mPrimAlphaClip;
    u32 unkD4;
    f32 mSpriteOffsetX;
    f32 mSpriteOffsetY;
    bool mDrawPrimitive;
    f32 mLineWidth;
    f32 mZOffsetScale;
    u32 mDepthDiv;
    char unkF0[0x4410]; // probably 132 render states of 0x84 bytes
    bool mHDRLegacy;
};

#endif
