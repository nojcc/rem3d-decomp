#include "game/uMercePopokarimuThink.h"
#include "engine/sMain.h"
#include "game/FrameTime.h"

namespace mercs {

MT_NEW_INSTANCE(uMercePopokarimuThink)

#ifdef NON_MATCHING
// The original calls FUN_00532044, which is inlined here while the file has no other call of it.
void uMercePopokarimuThink::vf68() {
    FUN_004fd8d4();
    FUN_00532044();
    if (!FUN_004fda6c(unk68)) {
        FUN_004fd31c();
    }
}
#endif

#ifdef NON_MATCHING
// The original calls FUN_0053301c and FUN_00532124, which are inlined here while the file has few calls of them.
u32 uMercePopokarimuThink::FUN_00532d44() {
    uCharaBase* other = unk68->FUN_004f9f58();
    if (!other) {
        return FUN_00531eac();
    }
    const MtVector3& to = other->mPos;
    MtVector3 offset = to - unk68->mPos;
    u32 no = 0;
    unk68->setUnk1128(to);
    FUN_00531368(unk68->mPos, to);
    if (FUN_0053301c(0.5235988f, true)) {
        no = FUN_00532124(0);
    }
    if (offset.lengthSq() < DAT_008ac6a0 * DAT_008ac6a0 && unk68->FUN_004f8518(100) < 75) {
        no = 21;
    }
    return no;
}
#endif

void uMercePopokarimuThink::vf58() {
    unk28.unk28_0 = 1;
    unk28.unk28_8 = 0;
    unk28.unk28_16 = 0;
    unk28.unk28_24 = 0;
    void* target = unk68->FUN_004fab58();
    if (target) {
        vf44(target);
        unk68->FUN_004f3bbc(target);
    }
}

void uMercePopokarimuThink::vf5C() {
    switch (unk28.unk28_8) {
        case 0:
            unk28.unk28_0 = 1;
            unk28.unk28_8 = 1;
            unk28.unk28_16 = 0;
            unk28.unk28_24 = 0;
            break;
        case 1:
            unk28.unk28_0 = 1;
            unk28.unk28_8 = 2;
            unk28.unk28_16 = 0;
            unk28.unk28_24 = 0;
            break;
        case 2:
            vf68();
            break;
    }
}

void uMercePopokarimuThink::FUN_00531368(const MtVector3& from, const MtVector3& to) {
    f32 x = to.x - from.x;
    f32 z = to.z - from.z;
    f32 direction = FUN_004e6230(atan2f(x, z));
    unk68->setUnk1124(direction);
}

bool uMercePopokarimuThink::FUN_00531a30(f32 range) {
    uCharaBase* other = unk68->FUN_004f9f58();
    if (other) {
        const MtVector3& pos = other->mPos;
        MtVector3 offset = pos - unk68->mPos;
        MtVector3 flat = offset;
        flat.y = 0.0f;
        if (unk68->unk1384 == 1) {
            if (flat.lengthSq() < 550.0f * 550.0f) {
                return true;
            }
        } else if (flat.lengthSq() < range * range && fabsf(offset.y + 45.0f) < 200.0f) {
            return true;
        }
    }
    return false;
}

#ifdef NON_MATCHING
// The original's constant block starts with one more zero word, which nothing left in the image reads.
void uMercePopokarimuThink::vf10(MtPropertyList* list) {
    uMerceThink::vf10(list);
    list->FUN_002234b8(MtProperty(this, "PopokarimuAlter", MtProperty::TYPE_GROUP, 4));
    // Target timer
    list->FUN_002234b8(MtProperty(this, "\x83^\x81[\x83Q\x83\x62\x83g\x83^\x83\x43\x83}\x81[", &mTargetTimer));
    // Attack timer
    list->FUN_002234b8(MtProperty(this, "\x8dU\x8c\x82\x83^\x83\x43\x83}\x81[", &mAttackTimer));
    // Count of attacks from behind
    list->FUN_002234b8(MtProperty(this, "\x8c\xe3\x95\xfb\x8dU\x8c\x82\x83J\x83\x45\x83\x93\x83g", &mRearAttackCount));
    // Timer of attacks from behind
    list->FUN_002234b8(MtProperty(this, "\x8c\xe3\x95\xfb\x8dU\x8c\x82\x83^\x83\x43\x83}\x81[", &mRearAttackTimer));
    // Damage count
    list->FUN_002234b8(MtProperty(this, "\x83_\x83\x81\x81[\x83W\x89\xf1\x90\x94", &mDamageCount));
    // Timer that resets the damage count
    list->FUN_002234b8(
        MtProperty(this, "\x83_\x83\x81\x81[\x83W\x89\xf1\x90\x94\x83\x8a\x83Z\x83\x62\x83g\x83^\x83\x43\x83}\x81[",
                   &mDamageCountResetTimer));
    // Timer while down
    list->FUN_002234b8(MtProperty(this, "\x83_\x83\x45\x83\x93\x92\x86\x83^\x83\x43\x83}\x81[", &mDownTimer));
    // Take-off check timer
    list->FUN_002234b8(
        MtProperty(this, "\x97\xa3\x97\xa4\x83`\x83\x46\x83\x62\x83N\x83^\x83\x43\x83}\x81[", &mTakeOffCheckTimer));
    // Landing check timer
    list->FUN_002234b8(
        MtProperty(this, "\x92\x85\x97\xa4\x83`\x83\x46\x83\x62\x83N\x83^\x83\x43\x83}\x81[", &mLandCheckTimer));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
}
#endif

#ifdef NON_MATCHING
// One instruction long: the first subtraction of a check timer branches where the original is predicated.
void uMercePopokarimuThink::FUN_00532044() {
    if (!unk68 || unk68->FUN_006fc884()) {
        return;
    }
    f32 time = unk68->mDeltaTime * (1.0f / sMain::getInstance()->mFps);
    if (mTargetTimer > 0.0f) {
        mTargetTimer -= time;
    }
    if (mDownTimer > 0.0f) {
        mDownTimer -= time;
    }
    if (!unk68->unk1384 && !(unk68->unk1154 & 8)) {
        mTakeOffCheckTimer -= time;
    }
    if (unk68->unk1384 && (unk68->unk1154 & 8)) {
        mLandCheckTimer -= time;
    }
    if (unk98 >= 0.0f) {
        unk98 -= time;
    }
}
#endif

#ifdef NON_MATCHING
// 36 bytes long: the original copies the angles as a block, though uCoord::getAngle returns them in an MtVector3.
u32 uMercePopokarimuThink::FUN_00532124(u32 no) {
    f32 angle = getTurnFrom(unk68->getAngle());
    f32 turn = fabsf(angle);
    if (unk68->unk1384 == 1) {
        no = turn >= 1.7453294f ? 12 : 16;
    } else if (turn > 2.0943954f) {
        no = 11;
    } else if (turn > 1.0471977f) {
        no = angle >= 0.0f ? 9 : 10;
    } else if (turn > 0.3490659f) {
        no = 8;
    }
    return no;
}
#endif

u32 uMercePopokarimuThink::vf70() {
    u32 no = 31;
    if (unk68->unk1384 == 1) {
        no = 30;
    }
    if (unk68->unk1154 & 0x200000) {
        no = 32;
    }
    return no;
}

void uMercePopokarimuThink::vf74() {
    unk3D = FUN_00531594();
    if (unk3D) {
        vf8C();
    }
}

#ifdef NON_MATCHING
// Two instructions short: this is not copied from r0, and one register fewer is saved.
u32 uMercePopokarimuThink::vf6C() {
    u32 no = -1;
    uMercePopokarimu* enemy = unk68;
    if (!enemy->unk1384 && !(enemy->unk1188 & 0x7fffffff)) {
        return no;
    }
    if (enemy->unk1154 & 0x200000) {
        return no;
    }
    mDamageCount++;
    mRearAttackCount = 0;
    if (enemy->unk1384 == 1 && (enemy->unk1188 & 1)) {
        mDamageCount = 3;
    }
    if ((enemy->unk1188 & 2) || mDamageCount >= 3) {
        mDamageCount = 0;
        return enemy->unk1384 == 1 ? 30 : 27;
    }
    if (enemy->unk1384 == 1) {
        return 25;
    }
    if (enemy->unk1188 & 0x200) {
        switch (enemy->unk1138) {
            case 1:
                return 26;
            case 3:
            case 4:
            case 5:
            case 6:
                return 23;
            case 2:
            case 7:
            case 8:
                return 24;
        }
    } else {
        switch (enemy->unk1138) {
            case 1:
                return 23;
            case 2:
                return 24;
        }
    }
    return no;
}
#endif

#ifdef NON_MATCHING
// One instruction short: the original does not load the enemy before the test of wait.
bool uMercePopokarimuThink::FUN_0053301c(f32 limit, bool wait) {
    if (wait && unk68->unk138C > 0.0f) {
        return false;
    }
    if (unk68->unk1384 == 1) {
        limit = 1.7627827f;
    }
    if (fabsf(getTurnFrom(unk68->getAngle())) > limit) {
        return true;
    }
    return false;
}
#endif

#ifdef NON_MATCHING
// One instruction long: the original loads the enemy again for the last call.
bool uMercePopokarimuThink::FUN_00533458() {
    if (unk68->unk1384 != 1 && unk68->unk1390 <= 0.0f) {
        uCharaBase* other = unk68->FUN_004f9f58();
        if (other && !(other->unkCB0 & 1) && unk68->FUN_004f1ea0(unk68->mPos, other->mPos)) {
            return true;
        }
    }
    return false;
}
#endif

void uMercePopokarimuThink::vf60() {
    uMerceThink::vf60();
}

uMercePopokarimuThink::uMercePopokarimuThink(uCharaBase* chara) : unk94(false) {
    if (chara) {
        unk38 = chara;
        unk34 = chara->unkCC0;
        if (chara->FUN_006fc83c() == 0x80030300) {
            unk68 = static_cast<uMercePopokarimu*>(chara);
        }
    }
    init();
}

uMercePopokarimuThink::~uMercePopokarimuThink() {
}

} // namespace mercs
