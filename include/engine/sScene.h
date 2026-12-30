#ifndef ENGINE_S_SCENE_H
#define ENGINE_S_SCENE_H

#include "engine/MtSingleton.h"
#include "engine/MtVector.h"
#include "engine/cDraw.h"
#include "engine/cSystem.h"
#include "engine/cUnit.h"

class cResource;
class rTexture;

namespace nDraw {
class RasterizerState;
class Texture;
} // namespace nDraw

// The system that keeps the units of a scene. The members' names are the engine's where it declares them as
// properties; the others are ours.
class sScene : public cSystem {
    MT_CLASS(sScene)
    MT_PLAIN_SINGLETON(sScene)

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
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30(); // does nothing
    // The original has zero in the slots of vf34, vf38, vf3C, vf40, vf44 and vf48: nothing is known of their bodies.
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();

    void FUN_00620258(u32 range);
    u32 FUN_0061f0b0(u16 no);       // probably takes a range and returns its handle
    void FUN_006212e8(cUnit* unit); // probably adds a unit
    void FUN_0062133c(cUnit* unit); // probably takes the unit out again
    bool FUN_00620178(cDraw* view, u32 group);
    bool FUN_00621020(cDraw* view);
    nDraw::RasterizerState* FUN_006210b0(cDraw* view, bool second);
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
    rTexture* unk55C;
    rTexture* unk560;
    rTexture* unk564;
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
    cResource* mpTestTexture;
    u32 unk5D0;
    bool unk5D4;
};

#endif
