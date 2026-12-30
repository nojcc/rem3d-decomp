#ifndef ENGINE_S_LT_RENDER_H
#define ENGINE_S_LT_RENDER_H

#include "engine/MtPerformanceCounter.h"
#include "engine/MtRect.h"
#include "engine/MtSingleton.h"
#include "engine/cDrawCommand.h"
#include "engine/cSystem.h"

class cDraw;

namespace nDraw {
class Resource;
class Scene;
} // namespace nDraw

// The renderer's system. The members' names are the engine's where it declares them as properties;
// the others are ours.
class sLtRender : public cSystem {
    MT_CLASS(sLtRender)
    MT_PLAIN_SINGLETON(sLtRender)

    // The settings. There are two: the one in use and the one that is edited. The names are ours.
    struct Settings {
        u32 mVSync : 1;
        u32 mTripleBuffer : 1;
        u32 mTripleBufferRenderWait : 1;
        u32 mUpsideToTop : 1;
        u32 mYFlip : 1;
        u32 mHDREnable : 1;
        u32 mULCDEnable : 1;
        u32 unk7 : 1;
        u32 mParallelRendering : 1;
        u32 mRenderSkip : 1;
        u32 unk10 : 10;
        u32 mDitherDisplay0 : 1;
        u32 mDitherDisplay1 : 1;
        u32 mProfileRFPS : 1;
        u32 unk23 : 5;
        u32 unk28 : 1;
    };

    virtual ~sLtRender();
    virtual void vf10(MtPropertyList* list);
    virtual void vf18(); // probably empties the frame's lists
    virtual void vf1C();
    virtual void vf28();
    virtual void vf2C();

    void setRenderFps(f32 fps);
    void FUN_0069bc08(nDraw::Resource* object); // probably keeps an object until the frame has been drawn
    bool FUN_0069bc48();
    void FUN_0069bc68(bool enable); // the setter of the property mRenderSkipEdit
    void FUN_0069bcf0(bool enable); // the setter of the property mULCDEnableEdit
    static void FUN_0069bd0c(u32 id);
    void setProfileRFPS(bool enable);
    void FUN_0069e124(bool enable); // the setter of the property mUpsideToTopEdit
    u8* FUN_0069e140(u32 num, u32* got);
    u16* FUN_0069e310(u32 num, u32* got);
    bool FUN_0069e434();
    u8* FUN_0069e94c(u32 num, u32* got);
    void setDitherDisplay0(bool enable);
    void setDitherDisplay1(bool enable);
    void FUN_0069e9e8(u32 value);
    void FUN_0069e9fc(MtObject* object);
    void FUN_0069ee94(MtObject* object); // probably forgets an object that it kept
    bool FUN_0069ea34(u32 display);
    static void FUN_0069ec6c();
    // Probably draws one area into another.
    void FUN_0071fcec(cDraw* context, const MtRect& dest, const MtRect& source, const MtSize& size) const;
    void FUN_0069efa0(bool enable); // the setter of the property mParallelRenderingEdit
    void FUN_0069fa90(bool enable); // the setter of the property mTripleBufferRenderWaitEdit
    void FUN_0069faac(u32 value);
    void FUN_006a1698(bool enable); // the setter of the property mVSyncEdit
    void FUN_006a16b4(bool enable); // the setter of the property mYFlipEdit
    void FUN_006a1830(bool enable); // does nothing: the setter of the settings that are only shown

    // The settings that the properties show. These are inline in the original too.
    bool FUN_0071fe50() const {
        return mEditSettings.mVSync;
    }
    bool FUN_0071fe60() const {
        return mEditSettings.mYFlip;
    }
    bool FUN_0071fe74() const {
        return mSettings.mHDREnable;
    }
    f32 FUN_0071fe88() const;
    bool FUN_0071ff18() const {
        return mSettings.mRenderSkip;
    }
    bool FUN_0071ff2c() const {
        return mSettings.mULCDEnable;
    }
    bool FUN_0071ff40() const {
        return mSettings.mProfileRFPS;
    }
    bool FUN_0071ff54() const {
        return mSettings.mTripleBuffer;
    }
    bool FUN_0071ff68() const {
        return mEditSettings.mRenderSkip;
    }
    bool FUN_0071ff7c() const {
        return mEditSettings.mULCDEnable;
    }
    bool FUN_0071ff90() const {
        return mSettings.mDitherDisplay0;
    }
    bool FUN_0071ffa4() const {
        return mSettings.mDitherDisplay1;
    }
    bool FUN_0071ffb8() const {
        return mSettings.mParallelRendering;
    }
    bool FUN_0071ffcc() const {
        return mEditSettings.mParallelRendering;
    }
    bool FUN_0071ffe0() const {
        return mSettings.mTripleBufferRenderWait;
    }
    bool FUN_0071fff4() const {
        return mEditSettings.mTripleBufferRenderWait;
    }
    bool FUN_007200dc() const {
        return mSettings.mVSync;
    }
    bool isUpsideToTop() const { // the name is ours
        return mSettings.mUpsideToTop;
    }
    bool FUN_007200ec() const {
        return mSettings.mYFlip;
    }

    char unk11[0x6b98 - 0x11];
    u32 unk6b98;
    u32 mFrameCount; // the name is ours
    u32 unk6ba0;
    u8* mpBuffer6ba4;
    u32 mUsed6ba8;
    u32 mSize6bac;
    Settings mSettings; // the names of the two are ours
    Settings mEditSettings;
    cDrawCommand* unk6bb8; // the memory of the commands, handed to the draw context
    u32 unk6bbc;
    u32 unk6bc0;
    char unk6bc4[0x14];
    u8* mpBuffer6bd8;
    u16* mpBuffer6bdc;
    u32 mSize6be0;
    u32 mSize6be4;
    u32 mUsed6be8;
    u32 mUsed6bec;
    char unk6bf0[0x8];
    MtObject** mpList6bf8;
    u32 mNum6bfc;
    char unk6c00[0x28];
    u32 unk6c28; // probably the width of the screen
    u32 unk6c2c; // probably its height
    nDraw::Scene* unk6c30;
    char unk6c34[0x68];
    bool mDithering;
    char unk6c9d[0x3];
    s64 unk6ca0;     // when the frame's rendering began
    s64 mRenderTime; // the name is ours
    char unk6cb0[0x20];
    u32 unk6cd0;
    u32 unk6cd4;
    u32 unk6cd8;
    u32 unk6cdc;
    u32 unk6ce0;
    char unk6ce4[0x4];
    nDraw::Resource** mpObjects6ce8;
    u32 mObjectNum6cec;
    char unk6cf0[0x18];
    u32 unk6d08;
    u32 mRenderSkipFrame;
    bool unk6d10;
    bool unk6d11;
    bool mActiveDisplay[2];
    char unk6d14[0x4];
};

#endif
