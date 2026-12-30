#include "engine/nPrim.h"

#include "engine/MtMath.h"
#include "engine/MtPropertyList.h"

namespace nPrim {

MT_NEW_INSTANCE(PrimVertex)

void PrimVertex::vf10(MtPropertyList* list) {
    if (unk50 & ELEMENT_POS) {
        list->FUN_002234b8(MtProperty(this, "mPos", &mPos));
    }
    if (unk50 & ELEMENT_COLOR) {
        list->FUN_002234b8(MtProperty(this, "mColor", &mColor));
    }
    if (unk50 & ELEMENT_SCALE) {
        list->FUN_002234b8(MtProperty(this, "mScale", &mScale));
    }
    if (unk50 & ELEMENT_HDR_INTENSITY) {
        list->FUN_002234b8(MtProperty(this, "mHdrIntensity", &mHdrIntensity));
    }
    if (unk50 & ELEMENT_BINORMAL) {
        list->FUN_002234b8(MtProperty(this, "mBinormal", &mBinormal));
    }
    if (unk50 & ELEMENT_TEX_COORD) {
        list->FUN_002234b8(MtProperty(this, "mTexCoordU", &mTexCoordU));
        list->FUN_002234b8(MtProperty(this, "mTexCoordV", &mTexCoordV));
    }
    if (unk50 & ELEMENT_NORMAL) {
        list->FUN_002234b8(MtProperty(this, "mNormal", &mNormal));
    }
    if (unk50 & ELEMENT_TANGENT) {
        list->FUN_002234b8(MtProperty(this, "mTangent", &mTangent));
    }
}

s32 FUN_00602adc(const MtVector3& position, const MtVector4& plane, f32 scale) {
    s32 depth = static_cast<u32>((MtDot(MtVector3(plane), position) + plane.w) * scale);
    return MtMin(depth, 0x7ffd);
}

} // namespace nPrim
