#include "engine/cGUIInstRoot.h"

void cGUIInstRoot::vf38(const MtMatrix& matrix, const s32* rect) {
    if (mFlag & FLAG_DIRTY) {
        mMatrix = matrix;
    }
}
