#include "game/rEffectParamList.h"

#include "engine/MtPropertyList.h"

namespace mercs {

void rEffectParamList::vf10(MtPropertyList* list) {
    cResource::vf10(list);
    list->FUN_002234b8(MtProperty(this, "mParamSets", mParamSets));
}

#ifdef NON_MATCHING
// 005c76c8. Only difference: how the first member pointer is loaded and the instructions around it.
void rEffectParamList::EffectParam::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "Select Efl", static_cast<MtProperty::Func>(&EffectParam::FUN_005c7ae4),
                                  MtProperty::ATTR_GROUP | MtProperty::ATTR_BUTTON));
    list->FUN_002234b8(MtProperty(this, "mEltName", &mEltName, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mEflName", &mEflName, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "MoveLineName", MtProperty::TYPE_STRING, &EffectParam::FUN_00712c04,
                                  &EffectParam::FUN_005c7ae8, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mMoveLine", &mMoveLine, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "mJointNo", &mJointNo));
    list->FUN_002234b8(MtProperty(this, "mFlag", &mFlag));
    list->FUN_002234b8(MtProperty(this, "mSpeed", &mSpeed));
    list->FUN_002234b8(MtProperty(this, "mScale", &mScale));
    list->FUN_002234b8(MtProperty(this, "mOfsPos", &mOfsPos));
    list->FUN_002234b8(MtProperty(this, "mOfsAngle", &mOfsAngle));
}
#endif

void rEffectParamList::EffectParam::FUN_005c7ae4() {
}

void rEffectParamList::EffectParam::FUN_005c7ae8(const char* name) {
}

const char* rEffectParamList::EffectParam::FUN_00712c04() const {
    return FUN_005d9b60(mMoveLine);
}

rEffectParamList::EffectParam::EffectParam()
    : mMoveLine(15), unk14(0), mJointNo(-1), mFlag(0), mSpeed(1.0f), mScale(1.0f), mOfsPos(DAT_008edab0),
      mOfsAngle(DAT_008edab0) {
}

rEffectParamList::EffectParam::~EffectParam() {
}

} // namespace mercs
