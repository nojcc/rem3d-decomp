#include "engine/rVramLoadList.h"

bool rVramLoadList::FUN_0020a398(u64 id) {
    if (mpHeader) {
        for (u32 i = 0; i < mpHeader->mNum; ++i) {
            if (id == mpHeader->mID[i]) {
                return true;
            }
        }
    }
    return false;
}
