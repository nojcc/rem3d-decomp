#include "engine/nYuv.h"
#include "engine/MtPropertyList.h"

// Where it lies, FUN_003ada8c cannot be a free function: its class is unknown.
class Unk003ada8c {
  public:
    static u32 FUN_003ada8c(s16 width, s16 height); // Probably the transfer size for a picture
};

namespace nYuv {

// 0046ec4c. The original's file holds more property lists: its constants lie 0x10 further into the table, and there
// the list's add is called where here it is inlined.
#ifdef NON_MATCHING
void YuvBuffer::vf10(MtPropertyList* list) {
    const u16 attr = MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP;
    list->FUN_002234b8(MtProperty(this, "mSize", &mSize, attr));
    list->FUN_002234b8(MtProperty(this, "mFormat", &mFormat, attr));
    list->FUN_002234b8(MtProperty(this, "mWidth", &mWidth, attr));
    list->FUN_002234b8(MtProperty(this, "mHeight", &mHeight, attr));
    list->FUN_002234b8(MtProperty(this, "mTransferSize", &mTransferSize, attr));
    list->FUN_002234b8(MtProperty(this, "mSendSize", &mSendSize, attr));
    list->FUN_002234b8(MtProperty(this, "mEncode", &mEncode, attr));
}
#endif

void YuvBuffer::FUN_0046eed8() {
    clear();
}

// 0046ef38. The original extends width and height again for the last call; here they are kept in two more registers.
#ifdef NON_MATCHING
void YuvBuffer::FUN_0046ef38(u32 format, u32 width, u32 height) {
    if (mpData && mFormat == format && mWidth == width && mHeight == height) {
        return;
    }
    clear();
    u32 stride = static_cast<s16>(width) * 2;
    mSize = stride * static_cast<s16>(height);
    mpData = DTI.getAllocator()->memAlloc(mSize, 64);
    mFormat = format;
    mWidth = width;
    mHeight = height;
    mSendSize = stride;
    mTransferSize = Unk003ada8c::FUN_003ada8c(mWidth, mHeight);
}
#endif

YuvBuffer::YuvBuffer()
    : mpData(0), mFormat(0), mWidth(0), mHeight(0), mSize(0), mTransferSize(0), mSendSize(0), mEncode(false),
      unk21(true) {
}

YuvBuffer::~YuvBuffer() {
    clear();
}

MT_NEW_INSTANCE(YuvBuffer)

} // namespace nYuv
