#include "engine/cGUIObjTexture.h"

MT_NEW_INSTANCE(cGUIObjTexture)

void cGUIObjTexture::FUN_00228fbc(u32 no) {
    if (!unk78) {
        mTexture = -1;
        unkC8 = 0;
    } else if (mTexture != no) {
        mTexture = no;
        unkC8 = unk78->FUN_006f0390(no);
        if (unkC8 && !unkC8->unk0C) {
            unkC8 = 0;
        }
    }
}

void cGUIObjTexture::FUN_00229240(const MtFloat4& rect) {
    if (mTextureRect.x != rect.x || mTextureRect.y != rect.y || mTextureRect.z != rect.z || mTextureRect.w != rect.w) {
        mTextureRect = rect;
        setUnk5E(6, 3);
    }
}

void cGUIObjTexture::FUN_002292b0(u32 state) {
    if (mSamplerState != state) {
        mSamplerState = state;
        setUnk5E(6, 3);
    }
}

u32 cGUIObjTexture::FUN_006c4a94() const {
    return mTexture;
}

MtFloat4 cGUIObjTexture::FUN_006c4a9c() const {
    return mTextureRect;
}

u32 cGUIObjTexture::FUN_006c4ab0() const {
    return mSamplerState;
}
