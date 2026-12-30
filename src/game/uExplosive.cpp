#include "game/uExplosive.h"

#include "engine/MtGeomSphere.h"
#include "engine/MtNullptr.h"
#include "game/cAttackParam.h"
#include "game/cFightCollision.h"
#include "game/cHitInfoPool.h"
#include "game/sMakeNoiseManager.h"
#include "nex/Unk0039b810.h"

extern const MtDTI* DAT_008b3fb0[]; // the classes of the states
extern f32 DAT_008b473c;

namespace mercs {

uExplosive::MyDTI uExplosive::DTI("uExplosive", dtiOf<uObjModel>(), sizeof(uExplosive), 0, 1, 0, 1);

MtObject* uExplosive::MyDTI::newInstance() const {
    return 0;
}

uExplosive::uExplosive() {
    cSkipModel* skip = mSkipModel.get();
    skip->unk04 = 2;
    skip->FUN_004ebc30();
    skip->unk10 = false;
    FUN_0063b1fc(0);
}

uExplosive::~uExplosive() {
}

void uExplosive::vf10(MtPropertyList* list) {
    uObjModel::vf10(list);
}

void uExplosive::vf24() {
    uCharaBase::vf24();
    cFightCollision* collision = mAttackCollision.get();
    if (collision->unk18) {
        bool on = false;
        for (s32 i = 0; i < collision->unk10; i++) {
            Unk005ed758* part = collision->FUN_005ed758(i);
            if (part && part->unkE9) {
                on = true;
                break;
            }
        }
        if (!on) {
            collision->FUN_005ed954(false);
        }
    }
}

void uExplosive::vf2C(cDraw* context) {
    uObjModel::vf2C(context);
}

#ifdef NON_MATCHING
// The original loads the number before the state manager, keeps the sphere's address in r4 from before the calls
// that give its place, and stores the arguments on the stack in another order.
void uExplosive::vf78() {
    uObjModel::vf78();
    unkD80.FUN_005f2234();
    mStateManager->FUN_00517a84(unkCC0);
    mStateManager->FUN_00516534(DAT_008b3fb0, 3);
    mStateManager->FUN_00518514(0, 0, nullptr);
    mHitInfoPool->FUN_00498d10(8, FUN_00498b6c);
    MtSphere bounds;
    MtVector3 center = vfDC();
    bounds.set(center, vfCC() * 100.0f);
    MtGeomSphere sphere;
    sphere.mSphere = bounds;
    cFightCollision* collision = mAttackCollision.get();
    collision->FUN_005ed3a0(4, 0, &sphere, 1, 0x2000, 0, this, 0, nullptr, -1, 0, 0);
    collision->FUN_005ed954(false);
    for (s32 i = 0; i < collision->unk10; i++) {
        rAttackParam::AttackParam* attack = mAttackParam->FUN_005ad4e4(i);
        Unk005ed758* part = collision->FUN_005ed758(i);
        if (part) {
            part->FUN_005e5a20(attack);
            part->unk2CC = vfE0();
            f32 radius = 0.0f;
            if (i == 0) {
                radius = vfCC();
            } else if (i == 1) {
                radius = vfD0();
            } else if (i == 2) {
                radius = vfD4();
            } else if (i == 3) {
                radius = vfD8();
            }
            part->unkC0 = radius * 100.0f;
        }
    }
    FUN_004ef214(1.0f);
    FUN_004ed208(mMaxVitality);
    FUN_005a67f4(DAT_008b473c, true);
}
#endif

void uExplosive::vf88() {
    uCharaBase::vf88();
    unkD80.FUN_005e5334();
}

void uExplosive::vf8C() {
    uObjModel::vf8C();
    mDamageCollision->FUN_005ed648();
    if (FUN_006fcb84()) {
        FUN_005a4438();
    }
}

void uExplosive::vf90() {
    uCharaBase::vf90();
}

u32 uExplosive::vf94(const Unk00498bf0& hit) {
    return (hit.unk5C & 0x80) ? 2 : 0;
}

f32 uExplosive::vf98(const Unk00498bf0& hit) {
    if (unkCC0 == 3) {
        return 0.0f;
    }
    return 1.0f;
}

void uExplosive::FUN_005a4504() {
    s32 range = FUN_005a7068(vfC0() * 100.0f, vfC4() * 100.0f);
    s32 effect = 0xffff;
    switch (range) {
        case 0:
            effect = vfE4();
            break;
        case 1:
            effect = vfE8();
            break;
        case 2:
            effect = vfEC();
            break;
        case 3:
            effect = vfF0();
            break;
    }
    if (effect != 0xffff) {
        mCharaEffect->FUN_005c4e58(effect, -1, &unkD90);
    }
    s32 sound = 0xffff;
    const MtVector3& pos = mPos;
    switch (range) {
        case 0:
            sound = vfF4();
            break;
        case 1:
            sound = vfF8();
            break;
        case 2:
            sound = vfFC();
            break;
        case 3:
            sound = vf100();
            break;
    }
    if (sound != 0xffff) {
        mMotionSe->FUN_005ac85c(sound, pos);
    }
    sMakeNoiseManager::getInstance()->FUN_005a87cc(pos, 4);
}

#ifdef NON_MATCHING
// The original keeps this in r6 and the collision in r7; the compiler gives them the other way round.
void uExplosive::FUN_005a468c(uCharaBase* attacker) {
    cFightCollision* collision = mAttackCollision.get();
    for (s32 i = 0; i < collision->unk10; i++) {
        Unk005ed758* part = collision->FUN_005ed758(i);
        if (part) {
            if (attacker) {
                part->unkEC = attacker;
            } else {
                part->unkEC = this;
            }
        }
    }
    collision->FUN_005ed954(true);
}
#endif

} // namespace mercs
