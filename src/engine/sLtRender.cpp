#include "engine/MtPerformanceCounter.h"
#include "engine/MtPropertyList.h"
#include "engine/sLtRender.h"

// Probably adds a reference to an object of the graphics library.
void FUN_006023ec(void* object);

void sLtRender::setRenderFps(f32 fps) {
}

bool sLtRender::FUN_0069bc48() {
    if (unk6c30) {
        return mSettings.mUpsideToTop;
    }
    return false;
}

void sLtRender::setRenderSkip(bool enable) {
    if (enable) {
        mEditSettings.mRenderSkip = 1;
    } else {
        mEditSettings.mRenderSkip = 0;
    }
}

void sLtRender::setULCDEnable(bool enable) {
    if (enable) {
        mEditSettings.mULCDEnable = 1;
    } else {
        mEditSettings.mULCDEnable = 0;
    }
}

void sLtRender::setProfileRFPS(bool enable) {
    if (enable) {
        mEditSettings.mProfileRFPS = 1;
    } else {
        mEditSettings.mProfileRFPS = 0;
    }
}

void sLtRender::setUpsideToTop(bool enable) {
    if (enable) {
        mEditSettings.mUpsideToTop = 1;
    } else {
        mEditSettings.mUpsideToTop = 0;
    }
}

u8* sLtRender::FUN_0069e140(u32 num, u32* got) {
    u8* p;
    u32 pos = mUsed6ba8;
    u32 max = mSize6bac;
    if (pos + num < max) {
        p = mpBuffer6ba4 + pos;
        mUsed6ba8 = pos + num;
        *got = num;
    } else if (pos >= max) {
        p = 0;
        *got = 0;
    } else {
        p = mpBuffer6ba4 + pos;
        *got = mSize6bac - pos;
        mUsed6ba8 = mSize6bac;
    }
    return p;
}

u16* sLtRender::FUN_0069e310(u32 num, u32* got) {
    u16* p;
    u32 pos = mUsed6bec;
    u32 max = mSize6be4;
    if (pos + num < max) {
        p = mpBuffer6bdc + pos;
        mUsed6bec = pos + num;
        *got = num;
    } else if (pos >= max) {
        p = 0;
        *got = 0;
    } else {
        p = mpBuffer6bdc + pos;
        *got = mSize6be4 - pos;
        mUsed6bec = mSize6be4;
    }
    return p;
}

bool sLtRender::FUN_0069e434() {
    return unk6c30 && mEditSettings.mUpsideToTop;
}

u8* sLtRender::FUN_0069e94c(u32 num, u32* got) {
    u8* p;
    u32 pos = mUsed6be8;
    u32 max = mSize6be0;
    if (pos + num < max) {
        p = mpBuffer6bd8 + pos;
        mUsed6be8 = pos + num;
        *got = num;
    } else if (pos >= max) {
        p = 0;
        *got = 0;
    } else {
        p = mpBuffer6bd8 + pos;
        *got = mSize6be0 - pos;
        mUsed6be8 = mSize6be0;
    }
    return p;
}

void sLtRender::setDitherDisplay0(bool enable) {
    if (enable) {
        mEditSettings.mDitherDisplay0 = 1;
    } else {
        mEditSettings.mDitherDisplay0 = 0;
    }
}

void sLtRender::setDitherDisplay1(bool enable) {
    if (enable) {
        mEditSettings.mDitherDisplay1 = 1;
    } else {
        mEditSettings.mDitherDisplay1 = 0;
    }
}

void sLtRender::FUN_0069e9e8(u32 value) {
    if (unk6d08 != value) {
        unk6d08 = value;
    }
}

bool sLtRender::FUN_0069ea34(u32 display) {
    if (mDithering) {
        if (display == 0) {
            if (mSettings.mDitherDisplay0) {
                return true;
            }
        } else if (mSettings.mDitherDisplay1) {
            return true;
        }
    }
    return false;
}

void sLtRender::setParallelRendering(bool enable) {
    if (enable) {
        mEditSettings.mParallelRendering = 1;
    } else {
        mEditSettings.mParallelRendering = 0;
    }
}

void sLtRender::setTripleBufferRenderWait(bool enable) {
    if (enable) {
        mEditSettings.mTripleBufferRenderWait = 1;
    } else {
        mEditSettings.mTripleBufferRenderWait = 0;
    }
}

void sLtRender::FUN_0069faac(u32 value) {
    unk6ce0 = value;
    mEditSettings.unk28 = 1;
}

void sLtRender::vf18() {
    unk6bc0 = 0;
    unk6bbc = 0;
}

void sLtRender::setVSync(bool enable) {
    if (enable) {
        mEditSettings.mVSync = 1;
    } else {
        mEditSettings.mVSync = 0;
    }
}

void sLtRender::setYFlip(bool enable) {
    if (enable) {
        mEditSettings.mYFlip = 1;
    } else {
        mEditSettings.mYFlip = 0;
    }
}

void sLtRender::FUN_006a1830(bool enable) {
}

void sLtRender::vf10(MtPropertyList* list) {
    cSystem::vf10(list);
    list->FUN_002234b8(MtProperty(this, "RenderFps", MtProperty::TYPE_F32, &sLtRender::FUN_0071fe88,
                                  &sLtRender::setRenderFps, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "RenderMode", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    // The settings that are only shown share one setter; the casts give their getters one type.
    list->FUN_002234b8(MtProperty(this, "mVSync", MtProperty::TYPE_BOOL,
                                  reinterpret_cast<MtProperty::Func>(&sLtRender::FUN_007200dc),
                                  &sLtRender::FUN_006a1830, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mUpsideToTop", MtProperty::TYPE_BOOL,
                                  reinterpret_cast<MtProperty::Func>(&sLtRender::FUN_0069bc48),
                                  &sLtRender::FUN_006a1830, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mYFlip", MtProperty::TYPE_BOOL,
                                  reinterpret_cast<MtProperty::Func>(&sLtRender::FUN_007200ec),
                                  &sLtRender::FUN_006a1830, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mParallelRendering", MtProperty::TYPE_BOOL,
                                  reinterpret_cast<MtProperty::Func>(&sLtRender::FUN_0071ffb8),
                                  &sLtRender::FUN_006a1830, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mHDREnable", MtProperty::TYPE_BOOL,
                                  reinterpret_cast<MtProperty::Func>(&sLtRender::FUN_0071fe74),
                                  &sLtRender::FUN_006a1830, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mTripleBuffer", MtProperty::TYPE_BOOL,
                                  reinterpret_cast<MtProperty::Func>(&sLtRender::FUN_0071ff54),
                                  &sLtRender::FUN_006a1830, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mTripleBufferRenderWait", MtProperty::TYPE_BOOL,
                                  reinterpret_cast<MtProperty::Func>(&sLtRender::FUN_0071ffe0),
                                  &sLtRender::FUN_006a1830, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mRenderSkip", MtProperty::TYPE_BOOL,
                                  reinterpret_cast<MtProperty::Func>(&sLtRender::FUN_0071ff18),
                                  &sLtRender::FUN_006a1830, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mULCDEnable", MtProperty::TYPE_BOOL,
                                  reinterpret_cast<MtProperty::Func>(&sLtRender::FUN_0071ff2c),
                                  &sLtRender::FUN_006a1830, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END, 0));
    list->FUN_002234b8(MtProperty(this, "Config", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(
        MtProperty(this, "mVSyncEdit", MtProperty::TYPE_BOOL, &sLtRender::FUN_0071fe50, &sLtRender::setVSync));
    list->FUN_002234b8(MtProperty(this, "mUpsideToTopEdit", MtProperty::TYPE_BOOL, &sLtRender::FUN_0069e434,
                                  &sLtRender::setUpsideToTop));
    list->FUN_002234b8(
        MtProperty(this, "mYFlipEdit", MtProperty::TYPE_BOOL, &sLtRender::FUN_0071fe60, &sLtRender::setYFlip));
    list->FUN_002234b8(MtProperty(this, "mParallelRenderingEdit", MtProperty::TYPE_BOOL, &sLtRender::FUN_0071ffcc,
                                  &sLtRender::setParallelRendering));
    list->FUN_002234b8(MtProperty(this, "mTripleBufferRenderWaitEdit", MtProperty::TYPE_BOOL, &sLtRender::FUN_0071fff4,
                                  &sLtRender::setTripleBufferRenderWait));
    list->FUN_002234b8(MtProperty(this, "mRenderSkipEdit", MtProperty::TYPE_BOOL, &sLtRender::FUN_0071ff68,
                                  &sLtRender::setRenderSkip));
    list->FUN_002234b8(MtProperty(this, "mULCDEnableEdit", MtProperty::TYPE_BOOL, &sLtRender::FUN_0071ff7c,
                                  &sLtRender::setULCDEnable));
    list->FUN_002234b8(MtProperty(this, "mDitherDisplay0", MtProperty::TYPE_BOOL, &sLtRender::FUN_0071ff90,
                                  &sLtRender::setDitherDisplay0));
    list->FUN_002234b8(MtProperty(this, "mDitherDisplay1", MtProperty::TYPE_BOOL, &sLtRender::FUN_0071ffa4,
                                  &sLtRender::setDitherDisplay1));
    list->FUN_002234b8(
        MtProperty(this, "mProfileRFPS", MtProperty::TYPE_BOOL, &sLtRender::FUN_0071ff40, &sLtRender::setProfileRFPS));
    list->FUN_002234b8(MtProperty(this, "mRenderSkipFrame", &mRenderSkipFrame));
    list->FUN_002234b8(MtProperty(this, "mDithering", &mDithering));
    list->FUN_002234b8(MtProperty(this, "mActiveDisplay", mActiveDisplay, MtProperty::ATTR_ARRAY, 2));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END, 0));
}

#ifdef NON_MATCHING
// 0069bc08. The original calls the unlock and returns; here it is a tail call.
void sLtRender::FUN_0069bc08(void* object) {
    FUN_0064eee4();
    mpObjects6ce8[mObjectNum6cec] = object;
    FUN_006023ec(object);
    mObjectNum6cec++;
    FUN_0064ef7c();
}

// 0069bd0c. The original computes the address of the four values once, before it looks at the number.
void sLtRender::FUN_0069bd0c(u32 id) {
    sLtRender* render = mpInstance;
    switch (id) {
        case 0x400:
            if (render->unk6cd0 != render->unk6cd8) {
                render->unk6cd0 = render->unk6cd8;
            }
            break;
        case 0x401:
            if (render->unk6cd4 != render->unk6cdc) {
                render->unk6cd4 = render->unk6cdc;
            }
            break;
    }
}

// 0069e9fc. The original calls the unlock and returns; here it is a tail call.
void sLtRender::FUN_0069e9fc(MtObject* object) {
    FUN_0064eee4();
    mpList6bf8[mNum6bfc++] = object;
    FUN_0064ef7c();
}

// 0069ec6c. The original computes the addresses of the two times before it reads either; 10 words differ.
void sLtRender::FUN_0069ec6c() {
    bool profile = mpInstance->mSettings.mProfileRFPS;
    if (profile) {
        s64 now;
        FUN_001254cc(&now);
        sLtRender* render = mpInstance;
        render->mRenderTime = now - render->unk6ca0;
    }
}

// 0071fe88. The original keeps the flag in another register: 2 words differ.
f32 sLtRender::FUN_0071fe88() const {
    bool profile = mSettings.mProfileRFPS;
    if (profile && mRenderTime != 0) {
        s64 frequency;
        FUN_001254e4(&frequency);
        return 1.0f / ((f32)mRenderTime / (f32)frequency);
    }
    return 0.0f;
}
#endif
