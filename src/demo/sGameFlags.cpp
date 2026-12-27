#include "demo/sGameFlags.h"

namespace app {

MtObject* sGameFlags::FUN_003b7368(u32 id) {
    MtObject* found = 0;
    for (u32 i = 0; i < mGameFlags.mLength; i++) {
        MtObject* flag = mGameFlags.mpArray[i];
        if (flag->getDTI()->mID == id) {
            found = flag;
            break;
        }
    }
    return found;
}

} // namespace app
