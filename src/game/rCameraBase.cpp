#include "engine/MtPropertyList.h"
#include "game/rCameraBase.h"

namespace mercs {

MT_NEW_INSTANCE(rCameraBase::cInterp)

rCameraBase::cInterp::cInterp()
    : mLagInterpGamma(0.75f), mLagMainGamma(0.75f), mLagWaitEpsilon(0.0f), mLagMoveEpsilon(0.0f), mInterpSec(0.0f),
      mHermiteCurve(DAT_008e5740) {
}

rCameraBase::cInterp::~cInterp() {
}

#ifdef NON_MATCHING
// 005b92fc. Only difference: the original's constant table has one more entry before the pointers to members.
void rCameraBase::cInterp::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "Interp", MtProperty::TYPE_GROUP, MtProperty::ATTR_GROUP | MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mLagInterpGamma", &mLagInterpGamma));
    list->FUN_002234b8(MtProperty(this, "mLagMainGamma", &mLagMainGamma));
    list->FUN_002234b8(MtProperty(this, "mLagWaitEpsilon", &mLagWaitEpsilon));
    list->FUN_002234b8(MtProperty(this, "mLagMoveEpsilon", &mLagMoveEpsilon));
    list->FUN_002234b8(MtProperty(this, "mInterpSec", &mInterpSec));
    list->FUN_002234b8(MtProperty(this, "mHermiteCurve", &mHermiteCurve, MtProperty::ATTR_800));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END, MtProperty::ATTR_GROUP));
}
#endif

bool rCameraBase::cInterp::vf18(Unk001de250& reader) {
    mLagInterpGamma = reader.vf20();
    mLagMainGamma = reader.vf20();
    mLagWaitEpsilon = reader.vf20();
    mLagMoveEpsilon = reader.vf20();
    mInterpSec = reader.vf20();
    if (reader.FUN_001ddd30(&mHermiteCurve, sizeof(mHermiteCurve)) != sizeof(mHermiteCurve)) {
        return false;
    }
    return true;
}

} // namespace mercs
