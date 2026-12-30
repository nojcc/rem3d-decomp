#include "game/uMercePunisherThink.h"
#include "game/classId.h"
#include "game/FrameTime.h"
#include "game/uMerceEnemy.h"
#include "game/uPlayer.h"

namespace mercs {

#ifdef NON_MATCHING
void uMercePunisherThink::FUN_00524e68() {
    unk48 += toSeconds(unk68->mDeltaTime);
    if (unk68->mpTarget && isPlayerId(unk68->mpTarget->getDTI()->mID)) {
        if (uPlayer* target = static_cast<uPlayer*>(unk68->mpTarget)) {
            if (target->mActiveStatus != 2) {
                unk94 = 0.0f;
            } else {
                unk94 += toSeconds(unk68->mDeltaTime);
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
        unkA0 -= toSeconds(unk68->mDeltaTime);
    }
    unk6C = unk68->mStateManager->unk3C;
}
#endif

} // namespace mercs
