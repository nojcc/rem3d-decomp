#include "game/cFlowStateManager.h"

namespace mercs {

// In a file of its own, probably as in the original: in cFlowStateManager.cpp the compiler inlines it into its
// callers, and the original calls it.
void cFlowStateManager::FUN_004e422c(s32 stateNo) {
    if (mArray.mNum) {
        if (!mArray.get(mStateNo) || !mArray.get(mStateNo)->unk04) {
            unk24 = mStateNo;
            mStateNo = stateNo;
            if (mArray.get(unk24)) {
                mArray.get(unk24)->vf24(this);
            }
            if (mArray.get(mStateNo)) {
                mArray.get(mStateNo)->vf1C(this);
            }
        }
    }
}

} // namespace mercs
