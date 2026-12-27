#ifndef ENGINE_N_YUV_H
#define ENGINE_N_YUV_H

#include "engine/MtAllocator.h"
#include "engine/MtObject.h"

namespace nYuv {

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
        mWidth = 0;
        mHeight = 0;
        mSize = 0;
        mTransferSize = 0;
        mSendSize = 0;
        mEncode = false;
        unk21 = true;
    }

    void* mpData;
    u32 mFormat;
    u32 mWidth;
    u32 mHeight;
    u32 mSize;
    u32 mTransferSize;
    u32 mSendSize;
    bool mEncode;
    bool unk21;
};

} // namespace nYuv

#endif
