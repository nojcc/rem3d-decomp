#include "engine/MtPropertyList.h"
#include "game/rTPSCamera.h"

namespace mercs {

MT_NEW_INSTANCE(rTPSCamera::cElement)

bool rTPSCamera::cElement::vf18(Unk001de250& reader) {
    if (!cInterp::vf18(reader) || reader.FUN_001ddd30(&mTransPos, sizeof(mTransPos)) != sizeof(mTransPos) ||
        reader.FUN_001ddd30(&mRotatePos, sizeof(mRotatePos)) != sizeof(mRotatePos) ||
        reader.FUN_001ddd30(&mFront, sizeof(mFront)) != sizeof(mFront) ||
        // Three floats at a time: the angle of view, the pitch and the distance.
        reader.FUN_001ddd30(&mFovElv, 3 * sizeof(f32)) != 3 * sizeof(f32) ||
        reader.FUN_001ddd30(&mFovNtrl, 3 * sizeof(f32)) != 3 * sizeof(f32) ||
        reader.FUN_001ddd30(&mFovDip, 3 * sizeof(f32)) != 3 * sizeof(f32)) {
        return false;
    }
    mSurveyAngleLeft = reader.vf20();
    mSurveyAngleRight = reader.vf20();
    mSurveyAngleUp = reader.vf20();
    mSurveyAngleDown = reader.vf20();
    return true;
}

#ifdef NON_MATCHING
// 005b3174. Only difference: the original's constant table has two more entries before the pointers to members.
void rTPSCamera::cElement::vf10(MtPropertyList* list) {
    cInterp::vf10(list);
    list->FUN_002234b8(MtProperty(this, "mTransPos", &mTransPos));
    list->FUN_002234b8(MtProperty(this, "mRotatePos", &mRotatePos));
    list->FUN_002234b8(MtProperty(this, "mFront", &mFront));
    list->FUN_002234b8(MtProperty(this, "mPitchMin", &mPitchMin));
    list->FUN_002234b8(MtProperty(this, "mPitchMax", &mPitchMax));
    list->FUN_002234b8(MtProperty(this, "Elv", MtProperty::TYPE_GROUP, MtProperty::ATTR_GROUP | MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mFovElv", &mFovElv));
    list->FUN_002234b8(MtProperty(this, "mDistanceElv", &mDistanceElv));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "Ntrl", MtProperty::TYPE_GROUP, MtProperty::ATTR_GROUP | MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mFovNtrl", &mFovNtrl));
    list->FUN_002234b8(MtProperty(this, "mDistanceNtrl", &mDistanceNtrl));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "Dip", MtProperty::TYPE_GROUP, MtProperty::ATTR_GROUP | MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mFovDip", &mFovDip));
    list->FUN_002234b8(MtProperty(this, "mDistanceDip", &mDistanceDip));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "Survey", MtProperty::TYPE_GROUP, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "mSurveyAngleLeft", &mSurveyAngleLeft));
    list->FUN_002234b8(MtProperty(this, "mSurveyAngleRight", &mSurveyAngleRight));
    list->FUN_002234b8(MtProperty(this, "mSurveyAngleUp", &mSurveyAngleUp));
    list->FUN_002234b8(MtProperty(this, "mSurveyAngleDown", &mSurveyAngleDown));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END, MtProperty::ATTR_GROUP));
}
#endif

} // namespace mercs
