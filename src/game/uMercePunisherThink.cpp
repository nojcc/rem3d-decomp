#include "game/uMercePunisherThink.h"
#include "engine/sMain.h"
#include "game/uMerceEnemy.h"
#include "game/uPlayer.h"

namespace mercs {

#ifdef NON_MATCHING
void uMercePunisherThink::FUN_00524e68() {
    unk48 += unk68->mDeltaTime * (1.0f / sMain::getInstance()->mFps);
    if (unk68->mpTarget && (unk68->mpTarget->getDTI()->mID & 0xf00f0000) == 0x80010000) {
        if (uPlayer* target = static_cast<uPlayer*>(unk68->mpTarget)) {
            if (target->unkD48 != 2) {
                unk94 = 0.0f;
            } else {
                unk94 += unk68->mDeltaTime * (1.0f / sMain::getInstance()->mFps);
            }
        }
    }
    f32 rate = unk68->mVitality / unk68->mMaxVitality;
    if (rate > 0.5f) {
        unk99 = 0;
    } else if (rate > 0.25f) {
        unk99 = 1;
    } else {
        unk99 = 2;
    }
    if (unkA0 >= 0.0f) {
        unkA0 -= unk68->mDeltaTime * (1.0f / sMain::getInstance()->mFps);
    }
    unk6C = unk68->mStateManager->unk3C;
}
#endif

} // namespace mercs
