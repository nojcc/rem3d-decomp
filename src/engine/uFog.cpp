#include "engine/uFog.h"
#include "engine/MtPropertyList.h"
#include "engine/nDrawTexture.h"

uFog::Dti uFog::DTI("uFog", dtiOf<cUnit>(), sizeof(uFog), 0, 1);
uColorFog::Dti uColorFog::DTI("uColorFog", dtiOf<uFog>(), sizeof(uColorFog));

uFog::~uFog() {
    Unk008be824::getInstance()->FUN_0062133c(this);
}

MtObject* uFog::Dti::newInstance() const {
    return 0;
}

void uFog::vf10(MtPropertyList* list) {
    cUnit::vf10(list);
}

MT_NEW_INSTANCE(uColorFog)

uColorFog::uColorFog() {
    mColor = DAT_008edac0;
    mStart = 100.0f;
    mEnd = 3000.0f;
    mDistanceType = 0;
    mExponentDensity = 15.0f;
    mDensity = 1.0f;
    mDirty = false;
    mCurve = DAT_008e5740;
    unkA0 = DAT_008edb80; // identity
    mpTexture = 0;
    memset(&unkE0, 0, sizeof(unkE0));
    unkE0.unk00_0 = 5;
}

uColorFog::~uColorFog() {
    if (mpTexture) {
        mpTexture->FUN_006024dc();
        mpTexture = 0;
    }
}

void uColorFog::vf10(MtPropertyList* list) {
    uFog::vf10(list);
    list->FUN_002234b8(MtProperty(this, "DistanceFog", MtProperty::TYPE_GROUP, MtProperty::ATTR_GROUP | 4));
    list->FUN_002234b8(MtProperty(this, "mDistanceType", MtProperty::TYPE_U32, &uColorFog::getDistanceType,
                                  &uColorFog::setDistanceType));
    list->FUN_002234b8(
        MtProperty(this, "mDensity", MtProperty::TYPE_F32, &uColorFog::getDensity, &uColorFog::setDensity));
    list->FUN_002234b8(MtProperty(this, "mExponentDensity", MtProperty::TYPE_F32, &uColorFog::getExponentDensity,
                                  &uColorFog::setExponentDensity));
    list->FUN_002234b8(MtProperty(this, "mStart", MtProperty::TYPE_F32, &uColorFog::getStart, &uColorFog::setStart));
    list->FUN_002234b8(MtProperty(this, "mEnd", MtProperty::TYPE_F32, &uColorFog::getEnd, &uColorFog::setEnd));
    list->FUN_002234b8(MtProperty(this, "mCurve", MtProperty::TYPE_HERMITE_CURVE, &uColorFog::FUN_007206f8,
                                  &uColorFog::FUN_006ab4a4, 0x800));
    list->FUN_002234b8(MtProperty(this, "FogColor", MtProperty::TYPE_GROUP, MtProperty::ATTR_GROUP | 4));
    list->FUN_002234b8(
        MtProperty(this, "mColor", MtProperty::TYPE_VECTOR3, &uColorFog::getColor, &uColorFog::setColor, 0x800));
}

void uColorFog::setDistanceType(u32 type) {
    mDistanceType = type;
    mDirty = true;
}

void uColorFog::setDensity(f32 density) {
    mDensity = density;
    mDirty = true;
}

void uColorFog::setExponentDensity(f32 density) {
    mExponentDensity = density;
    mDirty = true;
}

void uColorFog::setStart(f32 start) {
    mStart = start;
    mDirty = true;
}

void uColorFog::setEnd(f32 end) {
    mEnd = end;
    mDirty = true;
}

// Registered as the accessors of mCurve; getCurve and setCurve would not lie where these do.
void uColorFog::FUN_006ab4a4(const MtHermiteCurve& curve) {
    mCurve = curve;
    mDirty = true;
}

void uColorFog::setColor(const MtVector3& color) {
    mColor = color;
}

void uColorFog::vf40(Unk006ab550* context) {
    if (mDistanceType) {
        context->set(&unkE0);
    } else {
        context->set(&DAT_00840058);
    }
}
