#include "engine/sCollision.h"

#include "engine/MtMath.h"

#include <math.h>

MT_NEW_INSTANCE(sCollision::cColArray)

MT_NEW_INSTANCE(sCollision::cSbcMoveMatrix)

sCollision::cSbcMoveMatrix::cSbcMoveMatrix() {
}

sCollision::cSbcMoveMatrix::~cSbcMoveMatrix() {
}

sCollision::cColArray::cColArray() {
    mAutoDelete = true;
}

sCollision::cColArray::~cColArray() {
}

u32 sCollision::FUN_0014cdc8() {
    return mSbcArray.mLength;
}

u32 sCollision::FUN_0014fddc() {
    return DAT_0083f974;
}

f32 sCollision::FUN_0014fdec() {
    return mWallAngle;
}

void sCollision::FUN_0014fdf4(const MtRange& range) {
    FUN_0014fdfc(range.low);
}

void sCollision::FUN_0014fdfc(f32 angle) {
    mWallAngle = angle;
    unk30 = sinf((90.0f - angle) * MT_DEG_TO_RAD);
    if (mWallAngle < mSlopeAngle) {
        FUN_00152430(angle);
    }
}

u32 sCollision::FUN_00152230() {
    return DAT_0083fc30;
}

f32 sCollision::FUN_00152240() {
    return mSlopeAngle;
}

#ifdef NON_MATCHING
// The original sets the register with the value inside the loop.
void sCollision::FUN_001523a4() {
    for (u32 i = 0, num = FUN_0014cdc8(); i < num; i++) {
        Sbc* sbc = getSbc(i);
        if (sbc) {
            sbc->unk04 = true;
        }
    }
}
#endif

#ifdef NON_MATCHING
// The original clears the pointer after it has read the part, not before.
void sCollision::FUN_001523e8(u32 index, u32 parts, bool value) {
    Sbc* sbc = findSbc(index);
    if (sbc) {
        Sbc::Parts* p = sbc->getParts(parts);
        if (p) {
            p->unk0C = value;
        }
    }
}
#endif

void sCollision::FUN_0015242c() {
}

void sCollision::FUN_00152430(f32 angle) {
    mSlopeAngle = angle;
    unk2C = sinf((90.0f - angle) * MT_DEG_TO_RAD);
    if (mSlopeAngle > mWallAngle) {
        FUN_0014fdfc(mSlopeAngle);
    }
}

#ifdef NON_MATCHING
// 00154080. The original reads attr once, before it masks mask.
bool sCollision::vf2C(u32 mask, const u32& attr) {
    u32 bits = mask & ATTRIBUTE_BITS;
    u32 value = attr & ATTRIBUTE_BITS;
    if (attr & ATTRIBUTE_INVERT) {
        if ((bits ^ ATTRIBUTE_BITS) & value) {
            return true;
        }
    } else if (bits & value) {
        return true;
    }
    return false;
}
#endif

#ifdef NON_MATCHING
// The original sets the register with the value inside the loop.
void sCollision::FUN_001540c0() {
    for (u32 i = 0, num = FUN_0014cdc8(); i < num; i++) {
        Sbc* sbc = getSbc(i);
        if (sbc) {
            sbc->unk04 = false;
        }
    }
}
#endif

f32 sCollision::FUN_00156104() {
    return mCeilingAngle;
}

#ifdef NON_MATCHING
// The original sets the register with the value inside the loop.
void sCollision::FUN_00156634() {
    for (u32 i = 0, num = FUN_0014cdc8(); i < num; i++) {
        Sbc* sbc = getSbc(i);
        if (sbc) {
            sbc->unk05 = true;
        }
    }
}
#endif

void sCollision::FUN_00156678(f32 angle) {
    mCeilingAngle = angle;
    unk34 = sinf(angle * MT_DEG_TO_RAD);
}

void sCollision::FUN_0015a01c() {
}

u32 sCollision::FUN_0015c554() {
    return 0x77ddbb44;
}

MtRange sCollision::FUN_0016404c() {
    return makeRange(mSlopeAngle, mWallAngle);
}

void sCollision::FUN_00164074(const MtRange& range) {
    FUN_00152430(range.low);
    FUN_0014fdfc(range.low + range.width);
}

MtRange sCollision::FUN_00165884() {
    return makeRange(0.0f, mSlopeAngle);
}

void sCollision::FUN_00165b54(const MtRange& range) {
    FUN_00152430(range.low + range.width);
}

MtRange sCollision::FUN_0016a850() {
    return makeRange(-90.0f, mCeilingAngle);
}

void sCollision::FUN_0016a87c(const MtRange& range) {
    FUN_00156678(range.low + range.width);
}

MtRange sCollision::FUN_0016b948() {
    return makeRange(mWallAngle, 90.0f);
}

u32 sCollision::FUN_0016d784(u32 index) {
    Sbc* sbc = findSbc(index);
    return sbc ? sbc->unk14 : 0;
}

MtRange sCollision::FUN_0016d7ac() {
    return makeRange(mCeilingAngle, 0.0f);
}

void sCollision::FUN_0016d8cc(u32 value, u32 index) {
    Sbc* sbc = findSbc(index);
    if (sbc) {
        sbc->FUN_001780d4(value);
    }
}

void sCollision::FUN_0016d8f8(const MtRange& range) {
    FUN_00156678(range.low);
}

f32 sCollision::FUN_001730ec() {
    return sqrtf(unk5008);
}

void sCollision::FUN_00173294(f32 length) {
    unk5008 = length * length;
}

u32 sCollision::FUN_00174298() {
    return DAT_00840c18;
}

#ifdef NON_MATCHING
// 0017afe4. One word short: the original calls FUN_0080aa64 and returns after it.
void sCollision::vf1C() {
    bool locked = false;
    if (mUpdateLock) {
        FUN_0014cdd0();
        locked = true;
    }
    unk3290.FUN_00180004();
    FUN_001617f8();
    unk46C0.FUN_0014f534();
    if (unk4778) {
        unk4748.FUN_0017d54c();
    }
    unk1C = false;
    unk1D = true;
    if (locked && (unk10 | DAT_008be744)) {
        mCriticalSection.FUN_0080aa64();
    }
}
#endif

sCollision::Sbc* sCollision::FUN_0017b5f4(u32 index) {
    return getSbc(index);
}

void sCollision::vf18() {
    FUN_0015e7f4();
    unk4748.FUN_0017c674(0, 0, 0);
}

void sCollision::FUN_0017c65c() {
    unk4748.FUN_0017c674(0, 0, 0);
}

void sCollision::vf28() {
    unk4748.FUN_0017d578();
    unk4748.FUN_0017d4d4();
}
