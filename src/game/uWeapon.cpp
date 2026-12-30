// The weapons.
#include "game/uWeapon.h"
#include "game/classId.h"
#include "game/cSkipModel.h"

namespace mercs {

MT_NEW_INSTANCE(uWeapon)

uWeapon::uWeapon()
    : unkE30(0), unkE34(0), unkE38(0), unkE39(0), unkE3C(0.0f), unkE40(DAT_008edab0), unkE50(0.0f), unkE54(0),
      unkE58(0), unkE5C(1), unkE5D(0), unkE60(0.0f), unkEA8(0.0f), unkEAC(0), unkEB0(), unkEF8(DAT_008edb20), unkF08(0),
      unkF0C(0), unkF10(DAT_008edb80), unkF98(0), unkF9C(0), unkFA0(0), unkFA4(0), unkFA8(DAT_008edab0),
      unkFB8(DAT_008edab0), unkFC8(DAT_008edb80) {
    mSkipModel->reset();
    mDrawMode |= 8;
    FUN_0063b1fc(1);
}

uWeapon::~uWeapon() {
    unkF94.reset();
}

void uWeapon::vf2C(cDraw* context) {
    uItem::vf2C(context);
}

#ifdef NON_MATCHING
// Takes the player and unkCC0 of what it is attached to.
// The original reads the player's number through a getter that the linker put inline. With one, 2 words of 28 still
// differ, where the table is read for vfAC; without, as here, 34 do.
void uWeapon::vf88() {
    uCharaBase::vf88();
    uCharaBase* parent = static_cast<uCharaBase*>(mpParent);
    if (parent) {
        if (mNetOriginalHostPlayerSerialID != parent->mNetOriginalHostPlayerSerialID) {
            mNetOriginalHostPlayerSerialID = parent->mNetOriginalHostPlayerSerialID;
        }
        if (unkCC0 != parent->unkCC0) {
            vfAC(parent->unkCC0);
        }
    }
}
#endif

void uWeapon::vf90() {
    FUN_0058f434();
    uCharaBase::vf90();
}

void uWeapon::FUN_0058cb18(f32 frame) {
    if (frame == 0.0f) {
        frame = vfFC();
    }
    unkF50.FUN_005f22a8(true, frame);
    unkF50.FUN_005f22c8(true);
}

void uWeapon::FUN_0058cb60() {
    if (isWeaponId(FUN_006fc83c())) {
        setPos(vfE0());
        FUN_00639878(vfE4());
    }
}

f32 uWeapon::vfC8() {
    if (!vfC4()) {
        return 0.0f;
    }
    return vfC4()->unk00;
}

f32 uWeapon::vfCC() {
    if (!vfC4()) {
        return 0.0f;
    }
    return vfC4()->unk04;
}

f32 uWeapon::vfD0() {
    if (!vfC4()) {
        return 0.0f;
    }
    return vfC4()->unk08;
}

f32 uWeapon::vfD4() {
    if (!vfC4()) {
        return 1.0f;
    }
    return vfC4()->unk0C;
}

u32 uWeapon::vfD8() {
    return vfC4() ? vfC4()->unk10 : 0;
}

cCameraControlInfo* uWeapon::vfDC() {
    UnkC4* with = vfC4();
    cCameraControlInfo* info = 0;
    if (with) {
        info = &vfC4()->unk88;
    }
    return info;
}

MtVector3 uWeapon::vfE0() {
    return !vfC4() ? MtVector3(0.0f, 0.0f, 0.0f) : vfC4()->unk18 * 10.0f;
}

#ifdef NON_MATCHING
// The original makes the default vector with the zero that it also puts in the padding, and returns it on a path of
// its own. 9 words of 34 differ.
MtVector3 uWeapon::vfE4() {
    if (!vfC4()) {
        return MtVector3(0.0f, 0.0f, 0.0f);
    }
    return vfC4()->unk28;
}
#endif

#ifdef NON_MATCHING
// The original stores the first of the three ones before it copies the register, which reorders them. 11 words
// differ, of 34 in the original and 36 here.
MtVector3 uWeapon::vfE8() {
    if (!vfC4()) {
        return MtVector3(1.0f, 1.0f, 1.0f);
    }
    return vfC4()->unk38;
}
#endif

MtVector3 uWeapon::vfEC() {
    return !vfC4() ? MtVector3(0.0f, 0.0f, 0.0f) : vfC4()->unk48 * 10.0f;
}

MtVector3 uWeapon::vfF0() {
    return !vfC4() ? MtVector3(0.0f, 0.0f, 0.0f) : vfC4()->unk58 * 10.0f;
}

MtVector3 uWeapon::vfF4() {
    return !vfC4() ? MtVector3(0.0f, 0.0f, 0.0f) : vfC4()->unk68 * 10.0f;
}

MtVector3 uWeapon::vfF8() {
    return !vfC4() ? MtVector3(0.0f, 0.0f, 0.0f) : vfC4()->unk78 * 10.0f;
}

} // namespace mercs
