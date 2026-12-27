#include "game/rTPSCamera.h"

namespace mercs {

MT_NEW_INSTANCE(rTPSCamera::cElement)

bool rTPSCamera::cElement::vf18(Unk001ddd30& reader) {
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

} // namespace mercs
