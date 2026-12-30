#include "engine/uGrassWind.h"
#include "engine/MtPropertyList.h"
#include "engine/MtSphere.h"
#include "engine/sCamera.h"
#include "engine/sMain.h"

#include <math.h>

MtObject* uGrassWind::MyDTI::newInstance() const {
    return 0;
}

MT_NEW_INSTANCE(uGrassWind::cSwingParameters)

MT_NEW_INSTANCE_ARGS(uGrassWindPoint, (MtFloat3(0.0f, 0.0f, 0.0f), 100.0f))

#ifdef NON_MATCHING
// 006c5dec. 27 words differ: the original takes the two points of the temporaries the other way round, and keeps the
// addresses of their copies in other registers.
MT_NEW_INSTANCE_ARGS(uGrassWindLine, (MtFloat3(0.0f, 0.0f, 0.0f), MtFloat3(0.0f, 0.0f, 0.0f), 100.0f))
#endif

MT_NEW_INSTANCE_ARGS(uGrassWindDirection, (MtFloat3(0.0f, 0.0f, 1.0f)))

#ifdef NON_MATCHING
// 00189d38. The original makes the matrix from its sixteen values at once; filled in a row at a time it compiles
// shorter and in another order.
uGrassWind::cSwingParameters::cSwingParameters() {
    unk54 = 3.96f;
    unk58 = 0.01f;
    unk5C = 3.96f;
    unk6C = 1.0f;
    unk70 = 0.0f;
    unk74 = 0.0f;
    mModelAmp = 0.1f;
    mModelPhaseCoeff = 1.0f;
    mBias = 0.0f;
    mCurrentPhaseSpeed = 0.0f;
    mCurrentPhaseSpeed2 = 0.0f;
    mBasePhaseSpeed = 0.5f;
    mBasePhaseSpeed2 = 0.5f;
    mPhaseSpeed = 0.0f;
    mPhaseSpeed2 = 0.0f;
    mUpdateInterval = 1.0f;
    unk50 = 0.49f;
    mNoiseRate = 0.5f;
    mNoiseRate2 = 0.5f;
    mUseLogistic = false;
    mUseInterpolateSpeed = true;
    mInterpolateSpeed = 1.0f;
    MtMatrix m;
    m.v[0] = MtVector4(1.1743f, 1.4711f, 1.6447f, 0.0f);
    m.v[1] = MtVector4(1.4711f, 1.6447f, 1.1743f, 0.0f);
    m.v[2] = MtVector4(1.6447f, 1.1743f, 1.4711f, 0.0f);
    m.v[3] = MtVector4(unk70, unk74, unk78, 0.0f); // the last of the three is read before anything sets it
    unk08 = m;
}
#endif

void uGrassWind::cSwingParameters::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "common", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mUseInterpolateSpeed", &mUseInterpolateSpeed));
    list->FUN_002234b8(MtProperty(this, "mInterpolateSpeed", &mInterpolateSpeed));
    list->FUN_002234b8(MtProperty(this, "mUseLogistic", &mUseLogistic));
    list->FUN_002234b8(MtProperty(this, "mUpdateInterval", &mUpdateInterval));
    list->FUN_002234b8(MtProperty(this, "mBias", &mBias));
    list->FUN_002234b8(MtProperty(this, "mModelAmp", &mModelAmp));
    list->FUN_002234b8(MtProperty(this, "mModelPhaseCoeff", &mModelPhaseCoeff));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "directional", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mBasePhaseSpeed", &mBasePhaseSpeed));
    list->FUN_002234b8(MtProperty(this, "mNoiseRate", &mNoiseRate));
    list->FUN_002234b8(MtProperty(this, "mPhaseSpeed", &mPhaseSpeed, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mCurrentPhaseSpeed", &mCurrentPhaseSpeed, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "turblance", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mBasePhaseSpeed2", &mBasePhaseSpeed2));
    list->FUN_002234b8(MtProperty(this, "mNoiseRate2", &mNoiseRate2));
    list->FUN_002234b8(MtProperty(this, "mPhaseSpeed2", &mPhaseSpeed2, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mCurrentPhaseSpeed2", &mCurrentPhaseSpeed2, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
}

uGrassWind::uGrassWind(u32 unk, f32 x, f32 y, f32 z)
    : uGrassEffect(unk), mAmplification(x), mFrequency(y), mPhase(z), mElapsedPhase(0.0f) {
    mpResource = 0;
    mWindGroup = 1;
    unk7C8 = 1.0f;
    sScene::getInstance()->FUN_006212e8(this);
    unk7CC = 0;
    unk7E0 = 0.0f;
}

MtVector4 uGrassWind::vf44() {
    return DAT_008eda00;
}

MtVector4 uGrassWind::vf48() {
    return DAT_008eda00;
}

void uGrassWind::vf10(MtPropertyList* list) {
    uGrassEffect::vf10(list);
    list->FUN_002234b8(MtProperty(this, "mAmplification", &mAmplification));
    list->FUN_002234b8(MtProperty(this, "mFrequency", &mFrequency));
    list->FUN_002234b8(MtProperty(this, "mPhase", &mPhase));
    list->FUN_002234b8(MtProperty(this, "mElapsedPhase", &mElapsedPhase));
    list->FUN_002234b8(MtProperty(this, "wind group", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mWindGroup", &mWindGroup, MtProperty::ATTR_800));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
}

void uGrassWindDirection::vf10(MtPropertyList* list) {
    uGrassWind::vf10(list);
    list->FUN_002234b8(MtProperty(this, "mDirection", &mDirection));
    list->FUN_002234b8(MtProperty(this, "mParam", mParam));
}

#ifdef NON_MATCHING
// 002fb038. 13 words differ: the original reads the current phase speed after the division, and keeps the
// address of the parameters in another order.
void uGrassWindDirection::vf20() {
    mParam.vf18(mFrequency, mPhase);
    mElapsedPhase += mParam.mCurrentPhaseSpeed * (getDeltaTime() * mPhase / sMain::getInstance()->getFps());
    if (mElapsedPhase > 1.0e7f) {
        mElapsedPhase = fmodf(mElapsedPhase, 2.0f * MT_PI);
    }
    FUN_001f9820();
    MtVector3 position = DAT_008be7a8->unkD18;
    MtVector3 direction(mDirection);
    unk7E0 = -MtDot(direction, position) * mFrequency;
    unk7E0 = fmodf(unk7E0, 2.0f * MT_PI) + fmodf(mElapsedPhase, 2.0f * MT_PI);
}
#endif

MtVector4 uGrassWindDirection::vf44() {
    const MtFloat3& direction = mDirection;
    MtVector4 result;
    result.x = direction.x;
    result.y = direction.y;
    result.z = direction.z;
    result.w = 0.0f;
    return result;
}

void uGrassWindLine::vf10(MtPropertyList* list) {
    uGrassWind::vf10(list);
    list->FUN_002234b8(MtProperty(this, "Head", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mHeadPoint", &mHeadPoint));
    list->FUN_002234b8(MtProperty(this, "mHeadAttenuation", &mHeadAttenuation));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "Tail", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mTailPoint", &mTailPoint));
    list->FUN_002234b8(MtProperty(this, "mTailAttenuation", &mTailAttenuation));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "Relation", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mpParent", reinterpret_cast<MtObject**>(&mpParent), MtProperty::ATTR_10));
    list->FUN_002234b8(MtProperty(this, "mHeadParentNo", &mHeadParentNo));
    list->FUN_002234b8(MtProperty(this, "mTailParentNo", &mTailParentNo));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
}

#ifdef NON_MATCHING
// 002388d8. 6 words differ: the original keeps the middle and the sum in other registers.
bool uGrassWindLine::vf30(MtSphere* sphere) {
    const MtAABB& box = mBounds;
    sphere->pos = (box.min + box.max) * 0.5f;
    MtVector3 center = (box.min + box.max) * 0.5f;
    f32 radius = (box.max - center).length();
    sphere->r = radius;
    return true;
}
#endif

#ifdef NON_MATCHING
// 00238d2c. 3 words differ: the original reads the elapsed phase before the frame rate.
void uGrassWindLine::vf20() {
    mElapsedPhase += getDeltaTime() * mPhase / sMain::getInstance()->getFps();
    if (mElapsedPhase > 1.0e7f) {
        mElapsedPhase = fmodf(mElapsedPhase, 2.0f * MT_PI);
    }
    unk7E0 = mElapsedPhase;
    FUN_001f9820();
}
#endif

MtVector4 uGrassWindLine::vf44() {
    return MtVector4(unk808, mTailAttenuation);
}

MtVector4 uGrassWindLine::vf48() {
    return MtVector4(unk818, mHeadAttenuation - mTailAttenuation);
}

void uGrassWindPoint::vf10(MtPropertyList* list) {
    uGrassWind::vf10(list);
    list->FUN_002234b8(MtProperty(this, "mPoint", &mPoint));
    list->FUN_002234b8(MtProperty(this, "mAttenuation", &mAttenuation));
    list->FUN_002234b8(MtProperty(this, "Relation", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mpParent", reinterpret_cast<MtObject**>(&mpParent), MtProperty::ATTR_10));
    list->FUN_002234b8(MtProperty(this, "mParentNo", &mParentNo));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "mParam", mParam));
}

#ifdef NON_MATCHING
// 0025522c. 6 words differ, as in uGrassWindLine::vf30.
bool uGrassWindPoint::vf30(MtSphere* sphere) {
    const MtAABB& box = mBounds;
    sphere->pos = (box.min + box.max) * 0.5f;
    MtVector3 center = (box.min + box.max) * 0.5f;
    f32 radius = (box.max - center).length();
    sphere->r = radius;
    return true;
}
#endif

#ifdef NON_MATCHING
// 00255520. 9 words differ: the original reads the current phase speed after the division.
void uGrassWindPoint::vf20() {
    mParam.vf18(mFrequency, mPhase);
    mElapsedPhase += getDeltaTime() * mPhase / sMain::getInstance()->getFps() * mParam.mCurrentPhaseSpeed;
    if (mElapsedPhase > 1.0e7f) {
        mElapsedPhase = fmodf(mElapsedPhase, 2.0f * MT_PI);
    }
    unk7E0 = mElapsedPhase;
    FUN_001f9820();
}
#endif

MtVector4 uGrassWindPoint::vf44() {
    return MtVector4(unk808, mAttenuation);
}
