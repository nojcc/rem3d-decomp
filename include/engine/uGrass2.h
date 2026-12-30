#ifndef ENGINE_U_GRASS2_H
#define ENGINE_U_GRASS2_H

#include "engine/MtVector.h"
#include "engine/cUnit.h"
#include "engine/rGrass2.h"

// Draws the grass of an rGrass2. The names of the members that are not properties are ours.
class uGrass2 : public cUnit {
    MT_CLASS(uGrass2)

    // A patch of grass and what it is in use for. The name is ours.
    struct Unk5A8 {
        rGrass2::Unk00657ac0 mPatch;
        u32 unk5A0;
        u32 unk5A4;
    };

    // The patches the unit has for the clusters near the view, and a pointer to each. The name is ours.
    struct PatchPool {
        PatchPool() {
            unk4 = 1;
            for (u32 i = 0; i < 24; i++) {
                mpSlots[i] = &mSlots[i];
                mpSlots[i]->unk5A0 = 0;
                mpSlots[i]->unk5A4 = 0;
            }
        }
        ~PatchPool() {
            for (u32 i = 0; i < 24; i++) {
                mSlots[i].mPatch.FUN_006579e8();
                mSlots[i].unk5A0 = 0;
                mSlots[i].unk5A4 = 0;
            }
        }

        u32 unk0;
        u32 unk4;
        Unk5A8 mSlots[24];
        Unk5A8* mpSlots[24];
    };

    uGrass2();
    virtual ~uGrass2();
    virtual void vf10(MtPropertyList* list);
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf2C(cDraw* context);

    // The accessors of the property mpGrass.
    rGrass2* FUN_00668c7c();
    void FUN_00668c84(rGrass2* grass);

    u32 mOneFrameTrial;
    f32 mCacheBeginDistance;
    bool mDebug;
    bool mPopping;
    bool unk3A;
    bool mForcedFade;
    bool mSH;
    f32 mFadeBeginDistance;
    f32 mFadeEndDistance;
    u32 mMaxLightNum;
    u32 mLightGroup;
    u32 mWindGroup;
    u32 mTextureQuality;
    f32 mVisiblePercent;
    f32 mNearClipDistance;
    MtVector2 mAmbientOcclusion; // the scale and the offset
    MtVector2 mLightMap;         // the scale and the offset
    MtVector4 unk70;             // probably what the fade is worked out with
    MtVector4 mColorTweak;
    char unk90[0x40]; // nothing is known of these
    u32 mRenderMode;
    u32 mPCFType;
    rGrass2* mpGrass;
    MtVector3 unkE0;
    PatchPool mPool;
    u8* unk8918[3][8]; // probably the constants to draw with, eight for each setting
};

#endif
