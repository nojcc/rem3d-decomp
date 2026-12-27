#include "game/rCameraBase.h"

namespace mercs {

MT_NEW_INSTANCE(rCameraBase::cInterp)

rCameraBase::cInterp::cInterp()
    : mLagInterpGamma(0.75f), mLagMainGamma(0.75f), mLagWaitEpsilon(0.0f), mLagMoveEpsilon(0.0f), mInterpSec(0.0f),
      mHermiteCurve(DAT_008e5740) {
}

rCameraBase::cInterp::~cInterp() {
}

bool rCameraBase::cInterp::vf18(Unk001ddd30& reader) {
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
