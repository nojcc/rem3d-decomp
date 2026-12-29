#include "game/EmotionProvokeState.h"
#include "game/Unk008b4780.h"
#include "game/Unk008d5948.h"
#include "game/sAchievement.h"
#include "game/uCharaBase.h"

namespace mercs {

void EmotionProvokeState::vf30(uCharaBase* chara) {
    EmotionStateBase::vf30(chara);
    if (chara->unkCC0 == 1) {
        f32 range = DAT_008b4780.unk0C * DAT_008b4780.unk0C;
        for (Unk008d5948::Iterator it = Unk008d5948::getInstance()->getUnk28();
             it != Unk008d5948::getInstance()->getUnk2C(); ++it) {
            MtVector3 offset = chara->mPos - (*it)->mPos;
            if (offset.x * offset.x + offset.y * offset.y + offset.z * offset.z < range) {
                DAT_008d5830->FUN_00497900(0);
                break;
            }
        }
    }
    chara->FUN_005a99a0();
}

} // namespace mercs
