// What players, enemies and weapons have in common.
#include "game/uCharaBase.h"
#include "engine/uSoundStream.h"
#include "game/cAttackParam.h"
#include "game/cCameraCumberControl.h"
#include "game/cCharaEffect.h"
#include "game/cCharaStateManager.h"
#include "game/cFightCollision.h"
#include "game/cHitInfoPool.h"
#include "game/cNetInterpMove.h"
#include "game/cObjectAdjust.h"
#include "game/cSkipModel.h"
#include "game/cStageAdjust.h"
#include "game/cSwitchParts.h"
#include "game/cZoneUser.h"
#include "game/uBioSoundMotionSe.h"

namespace mercs {

// NON_MATCHING: the original also stores Unk00899554's vtable into the link at 0xca8 and uses other registers for
// the link's two parts. This is 126 words against 128, and 21 words off.
// The original's deleting destructor also calls operator delete, which is inlined into it here.
#ifdef NON_MATCHING
uCharaBase::~uCharaBase() {
}
#endif

void uCharaBase::FUN_004ef9b4(s32 id) {
    mNetOriginalHostPlayerSerialID = id;
}

void uCharaBase::operator delete(void* p) {
    DTI.FUN_008048e0()->memFree(p);
}

} // namespace mercs
