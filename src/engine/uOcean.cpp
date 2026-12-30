#include "engine/uOcean.h"

#include <math.h>

#include "engine/MtPropertyList.h"
#include "engine/nDrawBuffer.h"
#include "engine/nDrawTexture.h"
#include "engine/rModel.h"
#include "engine/rTexture.h"
#include "engine/sMain.h"

uOcean::MyDTI uOcean::DTI("uOcean", dtiOf<cUnit>(), sizeof(uOcean));
MT_NEW_INSTANCE(uOcean)

u32 uOcean::FUN_0064b6f0() {
    return mGridX;
}

u32 uOcean::FUN_0064b6f8() {
    return mGridZ;
}

void uOcean::FUN_0064b700(u32 x) {
    if (mGridX != x) {
        mGridX = x;
        FUN_0064b29c();
    }
}

void uOcean::FUN_0064b718(u32 z) {
    if (mGridZ != z) {
        mGridZ = z;
        FUN_0064b29c();
    }
}

MtVector2 uOcean::FUN_0064b730() {
    return MtVector2(mOffset.x, mOffset.y);
}

void uOcean::FUN_0064b73c(const MtVector2& offset) {
    mOffset.x = offset.x;
    mOffset.y = offset.y;
}

void uOcean::vf10(MtPropertyList* list) {
    cUnit::vf10(list);
    list->FUN_002234b8(MtProperty(this, "Model", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mpModel", "resource", &mpModel, 0, 0));
    list->FUN_002234b8(MtProperty(this, "mUseModelTexcoord", &mUseModelTexcoord));
    list->FUN_002234b8(MtProperty(this, "Mesh", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "X", MtProperty::TYPE_U32, &uOcean::FUN_0064b6f0, &uOcean::FUN_0064b700));
    list->FUN_002234b8(MtProperty(this, "Z", MtProperty::TYPE_U32, &uOcean::FUN_0064b6f8, &uOcean::FUN_0064b718));
    list->FUN_002234b8(MtProperty(this, "Coord", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mPosition", &mPosition));
    list->FUN_002234b8(MtProperty(this, "mScale", &mScale));
    list->FUN_002234b8(MtProperty(this, "Deform", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mFrequencyFactor", &mFrequencyFactor));
    list->FUN_002234b8(MtProperty(this, "mPeakFactor", &mPeakFactor));
    list->FUN_002234b8(MtProperty(this, "mWeight", &mWeight));
    list->FUN_002234b8(MtProperty(this, "Material", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mDeepColor", &mDeepColor));
    list->FUN_002234b8(MtProperty(this, "mSurfaceColor", &mSurfaceColor));
    list->FUN_002234b8(
        MtProperty(this, "mFresnelFactor", MtProperty::TYPE_F32, &uOcean::FUN_0064c448, &uOcean::FUN_0064c458));
    list->FUN_002234b8(
        MtProperty(this, "mSpecularPower", MtProperty::TYPE_F32, &uOcean::FUN_0064c450, &uOcean::FUN_0064c56c));
    list->FUN_002234b8(MtProperty(this, "BaseMap", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mBaseDiffuse", &mBaseDiffuse));
    list->FUN_002234b8(MtProperty(this, "mBaseAmbient", &mBaseAmbient));
    list->FUN_002234b8(
        MtProperty(this, "BaseOffset", MtProperty::TYPE_FLOAT2, &uOcean::FUN_0064b730, &uOcean::FUN_0064b73c));
    list->FUN_002234b8(
        MtProperty(this, "BaseOffsetSpeed", MtProperty::TYPE_FLOAT2, &uOcean::FUN_0064c680, &uOcean::FUN_0064c68c));
    list->FUN_002234b8(MtProperty(this, "BaseMapRepeatFactor", &mBaseMapRepeatFactor));
    list->FUN_002234b8(MtProperty(this, "mpTexture", "resource", &mpTexture, 0, 0));
    list->FUN_002234b8(MtProperty(this, "NormalMap", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(
        MtProperty(this, "NormalOffset", MtProperty::TYPE_FLOAT2, &uOcean::FUN_0064c428, &uOcean::FUN_0064c434));
    list->FUN_002234b8(
        MtProperty(this, "NormalOffsetSpeed", MtProperty::TYPE_FLOAT2, &uOcean::FUN_0064c6a0, &uOcean::FUN_0064c6ac));
    list->FUN_002234b8(MtProperty(this, "NormalMapRepeatFactor", &mNormalMapRepeatFactor));
    list->FUN_002234b8(MtProperty(this, "mpNormalTexture", "resource", &mpNormalTexture, 0, 0));
    list->FUN_002234b8(MtProperty(this, "Dynamic Lighting", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mLightGroup", &mLightGroup, MtProperty::ATTR_800));
    list->FUN_002234b8(MtProperty(this, "Dynamic Wind", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mWindGroup", &mWindGroup, MtProperty::ATTR_800));
}

MtVector2 uOcean::FUN_0064c428() {
    return MtVector2(mOffset.z, mOffset.w);
}

void uOcean::FUN_0064c434(const MtVector2& offset) {
    mOffset.z = offset.x;
    mOffset.w = offset.y;
}

f32 uOcean::FUN_0064c448() {
    return mFresnelFactor;
}

f32 uOcean::FUN_0064c450() {
    return mSpecularPower;
}

#ifdef NON_MATCHING
// The original returns before it saves any register and also stores the nine values of the description that are
// never set; this does neither.
void uOcean::FUN_0064c458(f32 factor) {
    if (mFresnelFactor != factor) {
        mFresnelFactor = factor;
        releaseDrawResource(mpFresnelMap);
        Unk0069a71c table;
        Unk0069a71c::Desc desc(4, factor);
        table.FUN_0069a71c(desc);
        mpFresnelMap = new nDraw::Texture(desc.mWidth, desc.mHeight, 1, static_cast<u8>(desc.mFormat), 0, 0, 1, 0, 0,
                                          table.mTexels);
    }
}
#endif

#ifdef NON_MATCHING
// The same two differences as in FUN_0064c458.
void uOcean::FUN_0064c56c(f32 power) {
    if (mSpecularPower != power) {
        mSpecularPower = power;
        releaseDrawResource(mpSpecularMap);
        Unk0069a71c table;
        Unk0069a71c::Desc desc(2, power);
        table.FUN_0069a71c(desc);
        mpSpecularMap = new nDraw::Texture(desc.mWidth, desc.mHeight, 1, static_cast<u8>(desc.mFormat), 0, 0, 1, 0, 0,
                                           table.mTexels);
    }
}
#endif

MtVector2 uOcean::FUN_0064c680() {
    return MtVector2(mOffsetSpeed.x, mOffsetSpeed.y);
}

void uOcean::FUN_0064c68c(const MtVector2& speed) {
    mOffsetSpeed.x = speed.x;
    mOffsetSpeed.y = speed.y;
}

MtVector2 uOcean::FUN_0064c6a0() {
    return MtVector2(mOffsetSpeed.z, mOffsetSpeed.w);
}

void uOcean::FUN_0064c6ac(const MtVector2& speed) {
    mOffsetSpeed.z = speed.x;
    mOffsetSpeed.w = speed.y;
}

void uOcean::vf20() {
    mOffset += mOffsetSpeed * sMain::getInstance()->mDeltaTime;
    mOffset.x = fmodf(mOffset.x, 1.0f);
    mOffset.y = fmodf(mOffset.y, 1.0f);
    mOffset.z = fmodf(mOffset.z, 1.0f);
    mOffset.w = fmodf(mOffset.w, 1.0f);
}

#ifdef NON_MATCHING
// Both setters are in place in the original, with the differences noted above them. The original also stores the
// specular power's -1 before them.
uOcean::uOcean() {
    mDrawMode = 1;
    mGridX = 50;
    mGridZ = 50;
    mpVertexBuffer = 0;
    mpIndexBuffer = 0;
    mpTexture = 0;
    mpNormalTexture = 0;
    mPosition = DAT_008edab0;
    mScale = DAT_008edac0;
    FUN_0064b29c();
    mpSpecularMap = 0;
    mpFresnelMap = 0;
    mSurfaceColor = MtVector4(0.146097f, 0.251649f, 0.3663f, 1.0f);
    mDeepColor = MtVector4(0.021856f, 0.024783f, 0.110375f, 1.0f);
    mBaseDiffuse = DAT_008eda10;
    mBaseAmbient = DAT_008eda00;
    mPosition = DAT_008edab0;
    mScale = MtVector3(50.0f, 1.0f, 50.0f);
    mBaseMapRepeatFactor = 1.0f;
    mNormalMapRepeatFactor = 1.0f;
    mPeakFactor = 0.15f;
    mFrequencyFactor = 1.0f;
    mWeight = 1.0f;
    mpModel = 0;
    mUseModelTexcoord = false;
    mSpecularPower = -1.0f;
    mFresnelFactor = -1.0f;
    mOffsetSpeed = DAT_008eda00;
    mOffset = mOffsetSpeed;
    mLightGroup = 1;
    mWindGroup = 1;
    FUN_0064c56c(100.0f);
    FUN_0064c458(0.0f);
}
#endif

uOcean::~uOcean() {
    releaseResource(mpModel);
    releaseDrawResource(mpVertexBuffer);
    releaseDrawResource(mpIndexBuffer);
    releaseResource(mpNormalTexture);
    releaseResource(mpTexture);
    releaseDrawResource(mpFresnelMap);
    releaseDrawResource(mpSpecularMap);
}
