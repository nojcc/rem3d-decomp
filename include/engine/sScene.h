#ifndef ENGINE_S_SCENE_H
#define ENGINE_S_SCENE_H

#include "engine/MtSingleton.h"
#include "engine/MtVector.h"
#include "engine/cSystem.h"
#include "engine/MtVector.h"
#include "engine/cUnit.h"

namespace nDraw {
class Texture;
}

// What the searches of the scene are given; its class is unknown. Probably the state of a view being drawn.
// The names are ours.
struct Unk00620178 {
    struct Unk10 {
        char unk00[0x7e0];
        u32 unk7E0;
    };

    // Called by the uniform shadow: probably the direction the view looks in, and where it is.
    const MtVector3& FUN_0048dd54() const;
    const MtVector3& FUN_0048dd64() const;

    char unk00[0x10];
    Unk10* unk10;
    char unk14[0xcc];
    MtVector3 unkE0; // added to the positions of the lights of shadows
    char unkF0[0xb0];
    u32 unk1A0;
    char unk1A4[0x30];
    u32 unk1D4_0 : 1;
    u32 unk1D4_1 : 5; // probably the number of the view
    u32 unk1D4_6 : 10;
    u32 unk1D4_16 : 16; // compared with the units' draw modes
    char unk1D8[0x43c];
    void* unk614; // probably the sampler of the shadow map
    u32 unk618;
    char unk61C[0x1d4];
    u32 unk7F0;
};

// The system that keeps the units of a scene. The members' names are the engine's where it declares them as
// properties.
class sScene : public cSystem {
    MT_CLASS(sScene)
  public:
    static sScene* mpInstance; // the only one; unlike most such pointers, not volatile
    static sScene* getInstance() {
        return mpInstance;
    }

    // The units of one kind in the sorted array. The names are ours.
    struct Range {
        u32 mStart;
        u32 mNum;
    };

    // An element of the tree of the entities. The names are ours.
    struct Node {
        u32 unk0;
        u32 unk4;
    };

    // The kinds of units, in the order in which they are sorted. The names are ours.
    enum {
        KIND_LIGHT_FLAGGED,
        KIND_LIGHT,
        KIND_AMBIENT_LIGHT = 3,
        KIND_SHADOW,
        KIND_FOG,
        KIND_GRASS_WIND = 7,
        KIND_GRASS_WIND_DIRECTION,
        KIND_FILTER,
        KIND_GAS,
        KIND_OTHER,
        KIND_NUM
    };

    sScene(u32 unitNum, u32 entityNum);
    virtual ~sScene();
    virtual void vf10(MtPropertyList* list);
    virtual void vf18(); // forgets the units
    virtual void vf1C(); // probably sorts the units by kind, once a frame
    virtual void vf20() {
    } // removed from every vtable in the image
    virtual void vf24() {
    } // removed from every vtable in the image
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30(); // does nothing
    virtual void vf34() {
    } // removed from every vtable in the image
    virtual void vf38() {
    } // removed from every vtable in the image
    virtual void vf3C() {
    } // removed from every vtable in the image
    virtual void vf40() {
    } // removed from every vtable in the image
    virtual void vf44() {
    } // removed from every vtable in the image
    virtual void vf48() {
    } // removed from every vtable in the image

    void FUN_00620258(u32 range);
    void FUN_006212e8(cUnit* unit); // probably adds a unit
    void FUN_0062133c(cUnit* unit); // probably takes the unit out again
    bool FUN_00620178(Unk00620178* view, u32 group);
    bool FUN_00621020(Unk00620178* view);
    void* FUN_006210b0(Unk00620178* view, bool second);
    static int FUN_00621404(const void* a, const void* b);
    static u32 FUN_0062143c(cUnit* unit); // the key by which the units are sorted
    void FUN_0061f974();                  // probably loads the textures the scene draws with
    nDraw::Texture* FUN_0061dc44(u32 size, u32 arg1);
    nDraw::Texture* FUN_0061ce78(u32 size, u32 arg1);

    Node* mpNode; // probably the tree of the entities
    u32 mKdEntityPt;
    u32 mKdEntityMax;
    cUnit** mpUnit;
    u32 mUnitNum;
    u32 mUnitPoolPt;
    u32 mUnitMax;
    char unk30[0xc];
    Range mRange[KIND_NUM];
    bool mShowLightTree;
    bool mShowShadowTree;
    bool mShowWindTree;
    u32 mLightSearchNum;
    u32 unkA4;
    u32 mLightSearchAvg;
    u32 unkAC;
    MtAABB unkB0; // Probably the boxes of the three trees
    MtAABB unkD0;
    MtAABB unkF0;
    u32 mTextureDetail;
    u32 mTextureMipLimit;
    void* unk118[2];
    void* unk120[1];
    u32 unk124[0x80];
    s32 mDebugView;
    u32 mUseBit[0x80];
    u32 unk528;
    u32 unk52C;
    u32 unk530;
    nDraw::Texture* unk534[10];
    void* unk55C;
    void* unk560;
    void* unk564;
    nDraw::Texture* unk568[4];
    MtVector4 mTestParam;
    MtVector3 mTestPosition;
    MtVector3 mTestDirection;
    MtVector4 mTestColor;
    f32 mTestType;
    bool mTestFlag1;
    bool mTestFlag2;
    bool mTestFlag3;
    bool mTestFlag4;
    u32 unk5C0;
    u32 unk5C4;
    u32 unk5C8;
    void* mpTestTexture;
    u32 unk5D0;
    bool unk5D4;
};

#endif
