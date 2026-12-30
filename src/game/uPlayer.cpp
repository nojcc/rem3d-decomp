#include "game/uPlayer.h"
#include "engine/sPad.h"
#include "game/classId.h"

namespace mercs {

MtObject* uPlayer::MyDTI::newInstance() const {
    return 0;
}

void uPlayer::FUN_005879c8(u32 num) {
}

u32 uPlayer::FUN_005879a0() {
    return 2;
}

uCnsWaistControl* uPlayer::FUN_005884d8(u32 no) {
    return mWaistControl[no].get();
}

void uPlayer::FUN_005884e4(u32 num) {
}

void uPlayer::FUN_005884e8(uCnsWaistControl* control, u32 no) {
}

rCnsWaistControl* uPlayer::FUN_00588520(u32 no) {
    return mWaistParams[no].mp;
}

uCnsWaistControl* uPlayer::FUN_0058911c() {
    return mWaistControl[mActiveWaistControlIndex].get();
}

u32 uPlayer::FUN_0058912c() {
    return 4;
}

void uPlayer::FUN_00589134(uCnsWaistControl* control) {
}

void uPlayer::FUN_00589138(u32 num) {
}

void uPlayer::vf28() {
    uCharaBase::vf28();
}

void uPlayer::vf2C(cDraw* context) {
    uCharaBase::vf2C(context);
}

const Unk0058a380* uPlayer::vfC0() {
    return 0;
}

void uPlayer::vfBC(const Unk00498bf0& hit) {
}

f32 uPlayer::vf98(const Unk00498bf0& hit) {
    f32 damage = hit.unk48;
    f32 rate = vfC0() ? vfC0()->unk00 : 1.0f;
    damage += damage * (1.0f - rate);
    damage *= mSkillManager->FUN_005a98f4();
    return mSkillManager->FUN_005a9dbc() * damage;
}

#ifdef NON_MATCHING
// The original calls FUN_0070d710 at the end of this; here the compiler inlines it instead.
bool uPlayer::FUN_0058a9e4() {
    if (unkED0 != 2) {
        if (!sPad::mpInstance->FUN_006f85b8() || unkCC0 != 1 || unkED0 == 0 || unkED4 == -1 || !FUN_0070d710()) {
            return false;
        }
    }
    return true;
}
#endif

bool uPlayer::FUN_0070d710() const {
    if (!sPad::mpInstance->FUN_006f85b8() || mActiveStatus == 2 || mActiveStatus == 3 || unkED0 == 2) {
        return false;
    }
    if (FUN_006fcb84()) {
        return false;
    }
    if ((mUpperStatus == 2 || mLowerStatus == 8) && !isSequence<0x4000000>(this)) {
        return false;
    }
    return true;
}

bool uPlayer::FUN_0070d968() const {
    if (!sPad::mpInstance->FUN_006f85b8() || mActiveStatus == 2 || mActiveStatus == 3 || unkED0 == 2) {
        return false;
    }
    if (FUN_006fcb84()) {
        return false;
    }
    if ((mUpperStatus == 2 || mLowerStatus == 8) && !isSequence<0x4000000>(this)) {
        return false;
    }
    return true;
}

f32 uPlayer::FUN_0070d9fc() const {
    f32 value = 0.0f;
    if (FUN_006fc83c() == ID_PL_WESKER) {
        value = 100.0f;
    } else if (FUN_006fc83c() == ID_PL_WESKER_COS2) {
        value = 50.0f;
    }
    value *= mSkillManager->FUN_005a98f4();
    return mSkillManager->FUN_005a9dbc() * value;
}

bool uPlayer::FUN_0070da70(bool arg) const {
    if (!sPad::mpInstance->FUN_006f85b8() || mActiveStatus == 3 || unkED0 == 2) {
        return false;
    }
    if (FUN_006fcb84() && arg) {
        return false;
    }
    if ((mUpperStatus != 2 && mLowerStatus != 8) || isSequence<0x4000000>(this) ||
        (mUpperStatus == 2 && mUpperStateManager.unk3C == 2)) {
        return true;
    }
    return false;
}

rCameraList* uPlayer::FUN_0070db14(u32 no) const {
    return mCameraList[no].mp;
}

s8 uPlayer::FUN_0070db20() const {
    return unkE58->mActive;
}

bool uPlayer::FUN_0070db2c() const {
    if (!sPad::mpInstance->FUN_006f85b8() || mActiveStatus == 2 || mActiveStatus == 3 || unkED0 == 2) {
        return false;
    }
    if (FUN_006fcb84()) {
        return false;
    }
    if (((mUpperStatus == 2 && mUpperStateManager.unk3C != 2) || mLowerStatus == 8) && !isSequence<0x2000000>(this)) {
        return false;
    }
    return true;
}

s32 uPlayer::FUN_0070dbd0() const {
    s32 motions[4];
    motions[0] = 0x400;
    motions[1] = 0x500;
    motions[2] = 0x600;
    motions[3] = 0xe00;
    s32 no = motions[mActiveStatus];
    if (mActiveStatus == 0 || (mActiveStatus == 1 && mIsAim_Net)) {
        u32 kind = mItemPack->vf2C(mItemPack->unk2C);
        if (kind == ID_WP_ARCHERY) {
            no = 0xa00;
        } else if (getIdKind(kind) == ID_WP_KNF_JILL) {
            no = 0x700;
        } else if (kind == ID_WP_SHG_HYDRA) {
            u32 id = getDTI()->mID & ID_CHARACTER_MASK;
            if (id == ID_PL_CHRIS || id == ID_PL_HUNK || id == ID_PL_BARRY || id == ID_PL_KRAUSER ||
                id == ID_PL_WESKER) {
                no = 0xb00;
            }
        }
    }
    return no;
}

u32 uPlayer::FUN_0070dd20() const {
    return 16;
}

} // namespace mercs
