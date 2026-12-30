#include "engine/uColorCorrectFilter.h"
#include "engine/MtPropertyList.h"

MT_NEW_INSTANCE(uColorCorrectFilter)
MT_NEW_INSTANCE(uColorCorrectFilter::Corrector)

uColorCorrectFilter::Corrector::MyDTI uColorCorrectFilter::Corrector::DTI("uColorCorrectFilter::Corrector",
                                                                          dtiOf<MtObject>(),
                                                                          sizeof(uColorCorrectFilter::Corrector));
uColorCorrectFilter::MyDTI uColorCorrectFilter::DTI("uColorCorrectFilter", dtiOf<uFilter>(),
                                                    sizeof(uColorCorrectFilter));

MtVector3 uColorCorrectFilter::Corrector::getFactor2() {
    return mFactor2;
}

void uColorCorrectFilter::Corrector::setFactor2(const MtVector3& factor) {
    if (mFactor2 != factor) {
        mFactor2 = factor;
        unk05 = true;
    }
}

void uColorCorrectFilter::Corrector::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mEnable", MtProperty::TYPE_BOOL, &Corrector::isEnable, &Corrector::setEnable));
    list->FUN_002234b8(MtProperty(this, "mType", MtProperty::TYPE_U32, &Corrector::getType, &Corrector::setType));
    list->FUN_002234b8(
        MtProperty(this, "mFactor", MtProperty::TYPE_VECTOR3, &Corrector::getFactor, &Corrector::setFactor));
    list->FUN_002234b8(
        MtProperty(this, "mFactor2", MtProperty::TYPE_VECTOR3, &Corrector::getFactor2, &Corrector::setFactor2));
}

u32 uColorCorrectFilter::Corrector::getType() {
    return mType;
}

void uColorCorrectFilter::Corrector::setType(u32 type) {
    if (mType != type) {
        mType = type;
        unk05 = true;
    }
}

MtVector3 uColorCorrectFilter::Corrector::getFactor() {
    return mFactor;
}

void uColorCorrectFilter::Corrector::setEnable(bool enable) {
    if (mEnable != enable) {
        mEnable = enable;
        unk05 = true;
    }
}

void uColorCorrectFilter::Corrector::setFactor(const MtVector3& factor) {
    if (mFactor != factor) {
        mFactor = factor;
        unk05 = true;
    }
}

uColorCorrectFilter::Corrector::Corrector() {
    mFactor = MtVector3(0.5f, 0.5f, 0.5f);
    mFactor2 = MtVector3(1.0f, 1.0f, 1.0f);
    mType = 0;
    mEnable = true;
    unk05 = true;
}

uColorCorrectFilter::Corrector::~Corrector() {
}

bool uColorCorrectFilter::Corrector::isEnable() const {
    return mEnable && mType != 0;
}

uColorCorrectFilter::uColorCorrectFilter() {
    mPriority = 26000;
    mToneCurveR = DAT_008b6560;
    mToneCurveG = DAT_008b6560;
    mToneCurveB = DAT_008b6560;
    mGamma = DAT_008edac0;
    unk360 = 0;
    unk364 = 0;
    unk36c = 0;
    unk368 = false;
    unk369 = false;
}

uColorCorrectFilter::~uColorCorrectFilter() {
}

u32 uColorCorrectFilter::FUN_002f71bc() {
    return unk360 > unk364 ? unk360 : unk364;
}

void uColorCorrectFilter::FUN_002f71e0(u32 precision) {
}

MtEaseCurve uColorCorrectFilter::FUN_002f71d4() {
    return mToneCurveR;
}

void uColorCorrectFilter::FUN_002f71e4(const MtEaseCurve& curve) {
    if (mToneCurveR != curve || mToneCurveG != curve || mToneCurveB != curve) {
        mToneCurveR = curve;
        mToneCurveG = curve;
        mToneCurveB = curve;
        FUN_002f7ad8(mToneCurveR, mToneCurveG, mToneCurveB);
    }
}

void uColorCorrectFilter::FUN_002f943c(const MtVector3& gamma) {
    if (mGamma != gamma) {
        mGamma = gamma;
        FUN_002f8110();
    }
}

void uColorCorrectFilter::FUN_002f7274(const MtEaseCurve& curve) {
    if (mToneCurveB != curve) {
        mToneCurveB = curve;
        FUN_002f7ad8(mToneCurveR, mToneCurveG, mToneCurveB);
    }
}

void uColorCorrectFilter::FUN_002f72b8(const MtEaseCurve& curve) {
    if (mToneCurveG != curve) {
        mToneCurveG = curve;
        FUN_002f7ad8(mToneCurveR, mToneCurveG, mToneCurveB);
    }
}

void uColorCorrectFilter::FUN_002f72fc(const MtEaseCurve& curve) {
    if (mToneCurveR != curve) {
        mToneCurveR = curve;
        FUN_002f7ad8(mToneCurveR, mToneCurveG, mToneCurveB);
    }
}

void uColorCorrectFilter::vf10(MtPropertyList* list) {
    uFilter::vf10(list);
    list->FUN_002234b8(MtProperty(this, "Precision", MtProperty::TYPE_U32, &uColorCorrectFilter::FUN_002f71bc,
                                  &uColorCorrectFilter::FUN_002f71e0, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "LinearCorrector", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mCorrector", mCorrector[0], MtProperty::ATTR_ARRAY, 16));
    list->FUN_002234b8(MtProperty(this, "GammaCurve", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mGamma", MtProperty::TYPE_VECTOR3, &uColorCorrectFilter::FUN_006cee44,
                                  &uColorCorrectFilter::FUN_002f943c));
    list->FUN_002234b8(MtProperty(this, "ToneCurve", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "ToneCurveRGB", MtProperty::TYPE_EASE_CURVE, &uColorCorrectFilter::FUN_002f71d4,
                                  &uColorCorrectFilter::FUN_002f71e4, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "ChannelToneCurve", MtProperty::TYPE_GROUP));
    list->FUN_002234b8(MtProperty(this, "mToneCurveR", MtProperty::TYPE_EASE_CURVE, &uColorCorrectFilter::FUN_006ced4c,
                                  &uColorCorrectFilter::FUN_002f72fc));
    list->FUN_002234b8(MtProperty(this, "mToneCurveG", MtProperty::TYPE_EASE_CURVE, &uColorCorrectFilter::FUN_006ced40,
                                  &uColorCorrectFilter::FUN_002f72b8));
    list->FUN_002234b8(MtProperty(this, "mToneCurveB", MtProperty::TYPE_EASE_CURVE, &uColorCorrectFilter::FUN_006ced34,
                                  &uColorCorrectFilter::FUN_002f7274));
}
