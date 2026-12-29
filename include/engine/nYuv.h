#ifndef ENGINE_N_YUV_H
#define ENGINE_N_YUV_H

#include "engine/MtAllocator.h"
#include "engine/MtObject.h"
#include "engine/nDrawTexture.h"

namespace nYuv {

class EncodeParam : public MtObject {
    MT_CLASS(EncodeParam)

    EncodeParam();
    virtual ~EncodeParam();
    virtual void vf10(MtPropertyList* list);

    void FUN_0046e3d8(u32 outputFormat, u32 inputFormat);

    u32 mInputFormat;
    u32 mOutputFormat;
    u32 mRotation;
    u32 mBlockAlignment;
    u32 mStandardCoefficient;
    u8 mAlpha;
};

class RgbBuffer : public MtObject {
    MT_CLASS(RgbBuffer)

    RgbBuffer();
    virtual ~RgbBuffer();
    virtual void vf10(MtPropertyList* list);

    void FUN_0046e9f0();
    void FUN_0046ea2c(u32 format, u32 width, u32 height); // Probably creates the texture; not written

    // Releases the texture and clears its description. The name is ours.
    void clear() {
        if (mpTexture) {
            mpTexture->FUN_006024dc();
            mpTexture = 0;
        }
        mFormat = 0;
        mTransferSize = 0;
        mEncode = true;
        unk11 = false;
        unk12 = true;
    }

    nDraw::Texture* mpTexture;
    u32 mFormat;
    u32 mTransferSize;
    bool mEncode;
    bool unk11;
    bool unk12;
};

class YuvBuffer : public MtObject {
    MT_CLASS(YuvBuffer)

    YuvBuffer();
    virtual ~YuvBuffer();
    virtual void vf10(MtPropertyList* list);

    void FUN_0046eed8();
    void FUN_0046ef38(u32 format, u32 width, u32 height); // Probably allocates the buffer for this size

    // Frees the buffer and clears its description. The name is ours.
    void clear() {
        if (mpData) {
            DTI.getAllocator()->memFree(mpData);
            mpData = 0;
        }
        mFormat = 0;
        mWight = 0;
        mHeight = 0;
        mSize = 0;
        mTransferSize = 0;
        mSendSize = 0;
        mEncode = false;
        unk21 = true;
    }

    void* mpData;
    u32 mFormat;
    u32 mWight; // the width, as its property spells it
    u32 mHeight;
    u32 mSize;
    u32 mTransferSize;
    u32 mSendSize;
    bool mEncode;
    bool unk21;
};

} // namespace nYuv

#endif
