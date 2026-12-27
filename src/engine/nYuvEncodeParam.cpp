#include "engine/nYuv.h"
#include "engine/MtPropertyList.h"

namespace nYuv {

void EncodeParam::FUN_0046e3d8(u32 outputFormat, u32 inputFormat) {
    mOutputFormat = outputFormat;
    mInputFormat = inputFormat;
    mRotation = 0;
    mBlockAlignment = 1;
    mStandardCoefficient = 0;
    mAlpha = 255;
}

void EncodeParam::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mInputFormat", &mInputFormat));
    list->FUN_002234b8(MtProperty(this, "mOutputFormat", &mOutputFormat));
    list->FUN_002234b8(MtProperty(this, "mRotation", &mRotation));
    list->FUN_002234b8(MtProperty(this, "mBlockAlignment", &mBlockAlignment));
    list->FUN_002234b8(MtProperty(this, "mStandardCoefficient", &mStandardCoefficient));
    list->FUN_002234b8(MtProperty(this, "mAlpha", &mAlpha));
}

EncodeParam::EncodeParam() {
}

EncodeParam::~EncodeParam() {
}

MT_NEW_INSTANCE(EncodeParam)

} // namespace nYuv
