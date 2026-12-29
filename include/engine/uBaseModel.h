#ifndef ENGINE_U_BASE_MODEL_H
#define ENGINE_U_BASE_MODEL_H

#include "engine/MtPropertyList.h"
#include "engine/MtSphere.h"
#include "engine/nDrawResource.h"
#include "engine/rModel.h"
#include "engine/uCoord.h"

class cDraw;

// A model in the world, drawn from an rModel.
class uBaseModel : public uCoord {
    MT_CLASS(uBaseModel)

    uBaseModel();
    virtual ~uBaseModel();
    virtual void vf10(MtPropertyList* list);
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C(cDraw* context);
    virtual bool vf30(MtSphere* sphere);
    virtual const char* getName(); // the file name of the model
    virtual void vf48();
    virtual void vf50(rModel* model); // sets mpModel
    virtual void vf54();
    virtual void vf58(cDraw* context);
    virtual void vf5C(cDraw* context, rModel* model, nDraw::Resource** materials, const MtVector3& offset, u32 unk1,
                      u32 unk2);

    // The accessors of the properties.
    u32 FUN_00182e44();                                   // the number of parts
    void FUN_00182ecc(u32 num);                           // does nothing
    nDraw::Resource* FUN_00182e38(u32 no);                // mpMaterials
    void FUN_00182e4c(nDraw::Resource* material, u32 no); // sets one of mpMaterials
    void FUN_00182de4(s32 type);                          // mLODType
    u32 FUN_00182fac();                                   // mCacheMode
    void FUN_00182fd4(u32 mode);
    void FUN_00183024(bool disp, u32 no); // PartsDisp
    void FUN_001830a4(u32 flags);         // mDebugFlags
    s32 FUN_00183ae0();                   // mMaxLightNum
    void FUN_00183d6c(u32 num);           // does nothing
    void FUN_00183d70(s32 num);
    void FUN_00183d8c(s32 level);    // mVFCullLevel
    void FUN_00184104(u32 disp);     // shows or hides every part
    void FUN_00184144(s32 bias);     // mPriorityBias
    void FUN_00184178(s32 distance); // mZPrepassDist
    void FUN_00184180();             // takes every material from the model again
    void FUN_00184230(s32 quality);  // mShaderQuality

    bool FUN_006bc768(u32 no) const {
        return (unk108[no >> 5] & (1 << (no & 31))) != 0;
    }
    s32 FUN_006bc758() const {
        return mLODType;
    }
    u32 FUN_006bc788() const {
        return mDebugFlags;
    }
    u32 FUN_006bc798() const {
        return unkF8;
    }
    s32 FUN_006bc7a0() const {
        return mVFCullLevel;
    }
    s32 FUN_006bc7b0() const {
        return mPriorityBias;
    }
    s32 FUN_006bc7b8() const {
        return mZPrepassDist;
    }
    s32 FUN_006bc7c0() const {
        return mShaderQuality;
    }
    rModel* FUN_006bc81c() const {
        return mpModel;
    }

    // Takes the holder off everything in unk1D0. The name is ours.
    void releaseUnk1D0() {
        for (u32 i = 0; i < 3; i++) {
            if (unk1D0[i]) {
                unk1D0[i]->FUN_006024dc();
                unk1D0[i] = 0;
            }
        }
    }

    rModel* mpModel;
    nDraw::Resource** mpMaterials;
    u32 unkF8; // the number of mpMaterials
    u32 mLightGroup;
    u32 mLightAttr;
    s32 mVFCullLevel : 6;
    u32 unk104_6 : 3;
    s32 mLODType : 4;
    u32 mDebugFlags : 8;
    s32 mShaderQuality : 4;
    s32 mMaxLightNum : 5;
    u32 mCacheMode : 2;
    u32 unk108[16]; // a bit for each part: property PartsDisp
    s32 mZPrepassDist;
    s32 mPriorityBias;
    f32 mTransparency;
    u32 unk154;
    MtSphere unk158; // what vf30 gives
    char unk168[0x40];
    MtVector3 unk1A8;
    MtSphere unk1B8; // property LightReciver is its radius
    s32 unk1C8;
    s32 unk1CC;
    nDraw::Resource* unk1D0[3];
    u32 unk1DC[3];
    u32 unk1E8;
    u32 unk1EC[16]; // of the size of unk108
    u32 unk22C;     // from the model; probably the bytes of unk108 in use
    char unk230[8];
};

#endif
