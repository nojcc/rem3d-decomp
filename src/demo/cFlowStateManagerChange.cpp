#include "demo/cFlowStateManager.h"

namespace app {

// In a file of its own, probably as in the original: in cFlowStateManager.cpp the compiler inlines it into its
// callers, and the original calls it.
void cFlowStateManager::FUN_003d86a0(s32 stateNo) {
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

} // namespace app
