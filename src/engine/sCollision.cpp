#include "engine/sCollision.h"
#include "engine/Unk0017b300.h"

#include "engine/MtMath.h"

#include <math.h>

// Adds one to the count of what waits for the next update. The name is ours.
static inline void increment(s32& count) {
    count++;
}

MT_NEW_INSTANCE(sCollision)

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
            p->mFlgActive = value;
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

void sCollision::FUN_0015669c(u32 index, u32 parts, const MtMatrix* matrix, bool flag) {
    Sbc* sbc = findSbc(index);
    if (!sbc) {
        return;
    }
    // A move needs the mesh. The original asks this twice.
    if (matrix && !sbc->unk54) {
        return;
    }
    Sbc::Parts* p = 0;
    if (!matrix || sbc->unk54) {
        p = sbc->getParts(parts);
    }
    if (!p) {
        return;
    }
    if (matrix) {
        cSbcMoveReserveInfo info;
        if (!info.FUN_0015bba0(sbc, p, *matrix, flag)) {
            return;
        }
        mSbcArray.FUN_0014ded8(&info);
    } else {
        cSbcMoveResetReserveInfo info;
        if (!info.FUN_0016802c(sbc, p)) {
            return;
        }
        mSbcArray.FUN_0014e33c(&info);
    }
}

#ifdef NON_MATCHING
// The original keeps this and index in each other's registers.
void sCollision::FUN_00158e94(u32 index, u32 value, const MtMatrix& matrix, bool flag) {
    Sbc* sbc = getSbc(index);
    if (sbc && sbc->unk54) {
        const rCollision* mesh = sbc->unk54;
        const rCollision::PartsInfo* info = mesh->unkB4;
        for (u32 i = 0, num = mesh->mHeader.PartsInfoNum; i < num; i++) {
            if (info[i].unk44 == value) {
                FUN_001730fc(index, i, matrix, flag);
            }
        }
    }
}
#endif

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

u32 sCollision::FUN_00152374(rCollision* mesh, u32 value, u8 flag, u32 a, u32 b) {
    return mSbcArray.FUN_0014d98c(mesh, value, flag, a, b);
}

void sCollision::FUN_00157a74(u32 index) {
    releaseSbc(getSbc(index));
}

void sCollision::FUN_001658b4(u32 index, const MtMatrix& matrix, bool flag) {
    Sbc* sbc = getSbc(index);
    if (sbc && sbc->unk54) {
        cSbcMoveReserveInfoAll info;
        if (!info.FUN_00163950(sbc, matrix, flag)) {
            return;
        }
        unk4FE0[0].push(info);
        increment(unk4FF0);
    }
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
    return sbc ? sbc->unk0C.unk08 : 0;
}

MtRange sCollision::FUN_0016d7ac() {
    return makeRange(mCeilingAngle, 0.0f);
}

void sCollision::FUN_0016d7d8(u32 index, const MtVector3& position, const MtQuaternion& rotation, bool flag) {
    MtMatrix matrix;
    quatTransToMatrix(rotation, position, matrix);
    FUN_001658b4(index, matrix, flag);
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

void sCollision::FUN_001730fc(u32 index, u32 parts, const MtMatrix& matrix, bool flag) {
    Sbc* sbc = getSbc(index);
    if (sbc) {
        Sbc::Parts* p = sbc->getParts(parts);
        if (p) {
            cSbcMoveReserveInfo info;
            if (!info.FUN_0015bba0(sbc, p, matrix, flag)) {
                return;
            }
            unk4F90[0].push(info);
            increment(unk4FA0);
        }
    }
}

void sCollision::FUN_00173294(f32 length) {
    unk5008 = length * length;
}

bool sCollision::FUN_001732a4(MtGeometry* geometry, Sbc::Parts* parts, const Unk0017b300& param) {
    MtAABB box;
    geometry->vf20(&box);
    Sbc* sbc = parts->mpOwnerSbc;
    MtAABB partsBox; // never filled
    u32 groupBit = param.unk04;
    u32 type = param.unk00;
    u32 group = param.unk0C;
    const Sbc* ignored = param.unk34 == 1 ? param.unk38 : 0;
    if (sbc) {
        if (!sbc->unk05) {
            return false;
        }
        if (sbc->unk1C && sbc->unk1C == group) {
            return false;
        }
        if (sbc == ignored || !(sbc->unk0C.mScrType & type) || !(sbc->unk0C.unk08 & groupBit)) {
            return false;
        }
    }
    if (!parts->mMatrixInfo.mFlgMoveEnable || parts->mMatrixInfo.mFlgMatResetSet) {
        return false;
    }
    return true;
}

u32 sCollision::FUN_00160d58() {
    return DAT_00839eec;
}

u32 sCollision::FUN_00174298() {
    return DAT_00840c18;
}

void sCollision::vf1C() {
    bool locked = false;
    if (mUpdateLock) {
        FUN_0014cdd0();
        locked = true;
    }
    unk3290.FUN_00180004();
    FUN_001617f8();
    unk46C0.FUN_0014f534();
    if (mFlgRunColliderInSystem) {
        mCollider.FUN_0017d54c();
    }
    unk1C = false;
    unk1D = true;
    if (locked && isShared()) {
        mCriticalSection.FUN_0080aa64();
    }
}

sCollision::ColliderPassiveNodeInfo* sCollision::FUN_0017c9b4(nCollision::cCollisionNodeObject* node, u32 i,
                                                              u32 index) {
    return mCollider.FUN_0017c9c0(node, i, index);
}

sCollision::ColliderActiveNodeInfo* sCollision::FUN_001743ec(nCollision::cCollisionNodeObject* node, u32 list,
                                                             u32 index, u32 type, ActiveNodeInfo::Callback func, u32 a,
                                                             u32 b) {
    return mCollider.FUN_0017cdfc(node, list, index, type, func, a, b);
}

void sCollision::FUN_0017d10c(ColliderPassiveNodeInfo* info) {
    mCollider.FUN_0017d118(info);
}

void sCollision::FUN_0017d1c0(ColliderActiveNodeInfo* info) {
    mCollider.FUN_0017d1cc(info);
}

void Unk0017b300::FUN_0017b088(MtObject* object, Func func, MtObject* value) {
    unk14 = object;
    unk18 = func;
    unk20 = value;
}

void Unk0017b300::FUN_0017b0a0(u32 type, u32 filter, u32 groupBit, u32) {
    unk00 = type;
    unk08 = filter;
    unk04 = groupBit;
    unkBF = true;
}

void Unk0017b300::FUN_0017b0b4(u32 value, u32 other, bool first, bool second) {
    unk44 = value;
    unk48 = other;
    unkBA = first;
    unkBD = second;
}

void Unk0017b300::FUN_0017b0cc(bool value, f32 length) {
    unk44 |= 0x80000000;
    if (value) {
        unk44 |= 0x40000000;
        unkBB = false;
        unkBC = false;
        unk60 = 0.0f;
    } else {
        unkBB = true;
        unkBC = false;
        unk60 = 0.0f;
    }
    unk50 = 0.1f;
    unk6C = length;
}

void Unk0017b300::FUN_0017b128(f32 length, f32 radius) {
    unk44 |= 0x20000000;
    unk64 = length;
    unk68 = radius * radius;
}

#ifdef NON_MATCHING
// 0017b144. The original sets the padding of unkA8 only where it assigns it; ours also sets it before.
Unk0017b300::Unk0017b300(const Unk0017b300& other)
    : unk00(other.unk00), unk04(other.unk04), unk08(other.unk08), unk0C(other.unk0C), unk10(other.unk10),
      unk14(other.unk14), unk18(other.unk18), unk20(other.unk20), unk24(other.unk24), unk28(other.unk28),
      unk30(other.unk30), unk34(other.unk34), unk38(other.unk38), unk3C(other.unk3C), unk40(other.unk40),
      unk44(other.unk44), unk48(other.unk48), unk4C(other.unk4C), unk50(other.unk50), unk54(other.unk54),
      unk58(other.unk58), unk5C(other.unk5C), unk60(other.unk60), unk64(other.unk64), unk68(other.unk68),
      unk6C(other.unk6C), unk70(other.unk70) {
    unk78 = other.unk78;
    unk88 = other.unk88;
    unk98 = other.unk98;
    unkA8 = other.unkA8;
    unkB8 = other.unkB8;
    unkB9 = other.unkB9;
    unkBA = other.unkBA;
    unkBB = other.unkBB;
    unkBC = other.unkBC;
    unkBD = other.unkBD;
    unkBE = other.unkBE;
    unkBF = other.unkBF;
    unkC0 = other.unkC0;
    unkC1 = other.unkC1;
    unkC2 = other.unkC2;
}
#endif

Unk0017b300::Unk0017b300(u32 type, u32 filter, Func, u32, u32 b, u32, u32, u32 groupBit, u32 e, bool f) {
    unk00 = type;
    unk04 = groupBit;
    unk08 = filter;
    unk10 = 15;
    unk14 = 0;
    unk18 = 0;
    unk20 = 0;
    unk24 = 0;
    unk28 = 0;
    unk30 = 0;
    unk34 = 0;
    unk38 = 0;
    unk3C = 0;
    unk40 = false;
    unk44 = e;
    unk48 = b;
    unk4C = 3;
    unk50 = 0.1f;
    unk54 = 0.0f;
    unk58 = 0.0f;
    unk5C = 0.001f;
    unk60 = 5.0f;
    unk64 = 0.1f;
    unk68 = 0.25f;
    unk70 = 0;
    unkA8 = DAT_008edab0;
    unkB8 = false;
    unkB9 = false;
    unkBA = f;
    unkBB = false;
    unkBC = false;
    unkBD = false;
    unkBE = true;
    unkBF = true;
    unkC0 = true;
    unkC1 = false;
    unkC2 = true;
}

Unk0017b300& Unk0017b300::operator=(const Unk0017b300& other) {
    unk00 = other.unk00;
    unk08 = other.unk08;
    unk04 = other.unk04;
    unk10 = other.unk10;
    unk14 = other.unk14;
    unk18 = other.unk18;
    unk20 = other.unk20;
    unk24 = other.unk24;
    unk28 = other.unk28;
    unk30 = other.unk30;
    unk34 = other.unk34;
    unk38 = other.unk38;
    unk3C = other.unk3C;
    unk40 = other.unk40;
    unk44 = other.unk44;
    unk48 = other.unk48;
    unk4C = other.unk4C;
    unk50 = other.unk50;
    unk54 = other.unk54;
    unk58 = other.unk58;
    unk5C = other.unk5C;
    unk60 = other.unk60;
    unk64 = other.unk64;
    unk68 = other.unk68;
    unk6C = other.unk6C;
    unk70 = other.unk70;
    unk78 = other.unk78;
    unk88 = other.unk88;
    unk98 = other.unk98;
    unkA8 = other.unkA8;
    unkB8 = other.unkB8;
    unkB9 = other.unkB9;
    unkBA = other.unkBA;
    unkBB = other.unkBB;
    unkBC = other.unkBC;
    unkBE = other.unkBE;
    unkBF = other.unkBF;
    unkC0 = other.unkC0;
    unkC1 = other.unkC1;
    unkC2 = other.unkC2;
    return *this;
}

sCollision::Sbc* sCollision::FUN_0017b5f4(u32 index) {
    return getSbc(index);
}

void sCollision::FUN_0017b60c(Sbc* sbc, u32 index) {
    sbc->mSbcArrayIndex = index;
    mSbcArray.mpArray[index] = sbc;
}

sCollision::~sCollision() {
    FUN_0015e7f4();
    mpInstance = 0;
    if (mSbcArray.mAutoDelete) {
        MtObject** sbcs = mSbcArray.mpArray;
        for (u32 i = 0, num = mSbcArray.mLength; i < num; i++) {
            if (sbcs[i]) {
                delete sbcs[i];
                sbcs[i] = 0;
            }
        }
    }
    mSbcArray.release();
    FUN_00202c9c();
}

#ifdef NON_MATCHING
// 0015e7f4. The original tests the index of getSbc with conditional loads where this branches past the body, and
// makes the constant true earlier; the registers after it differ with it.
void sCollision::FUN_0015e7f4() {
    if (mUpdateLock) {
        FUN_0014cdd0();
    }
    for (u32 i = 0; i < mSbcArray.mLength; i++) {
        releaseSbc(getSbc(i));
    }
    if (mSbcArray.mAutoDelete) {
        MtObject** sbcs = mSbcArray.mpArray;
        for (u32 i = 0, num = mSbcArray.mLength; i < num; i++) {
            if (sbcs[i]) {
                delete sbcs[i];
                sbcs[i] = 0;
            }
        }
    }
    mSbcArray.release();
    unk4730.FUN_00153600();
    mCollider.FUN_0017c568();
    mCollider.setUnk2F();
    mSbcArray.FUN_0014de94();
    unk3290.FUN_0017ffcc();
    unk46C0.FUN_003013dc();
    unk3290.setUnk142C();
    unk46C0.setUnk6C();
    FUN_00173294(3000.0f);
    for (u32 i = 0; i < 1; i++) {
        unk4F90[i].vf08();
        unk4FA4[i].vf08();
        unk4FB8[i].vf08();
        unk4FCC[i].vf08();
    }
    unk4FA0 = 0;
    unk4FB4 = 0;
    unk4FC8 = 0;
    unk4FDC = 0;
    unk4FF0 = 0;
    unk1E = true;
    unk5030 = DAT_008edab0;
    if (mUpdateLock && isShared()) {
        mCriticalSection.FUN_0080aa64();
    }
}
#endif

void sCollision::FUN_001617f8() {
    if (unk4FA0 > 0) {
        for (u32 i = 0; i < 1; i++) {
            for (u32 j = 0, num = unk4F90[i].mNum; j < num; j++) {
                mSbcArray.FUN_0014ded8(unk4F90[i].get(j));
            }
            unk4F90[i].setNum(0);
        }
        unk4FA0 = 0;
    }
    if (unk4FF0 > 0) {
        for (u32 i = 0; i < 1; i++) {
            for (u32 j = 0, num = unk4FE0[i].mNum; j < num; j++) {
                mSbcArray.FUN_0014e07c(unk4FE0[i].get(j));
            }
            unk4FE0[i].setNum(0);
        }
        unk4FF0 = 0;
    }
    if (unk4FB4 > 0) {
        for (u32 i = 0; i < 1; i++) {
            for (u32 j = 0, num = unk4FA4[i].mNum; j < num; j++) {
                mSbcArray.FUN_0014e33c(unk4FA4[i].get(j));
            }
            unk4FA4[i].setNum(0);
        }
        unk4FB4 = 0;
    }
    if (unk5004 > 0) {
        for (u32 i = 0; i < 1; i++) {
            for (u32 j = 0, num = unk4FF4[i].mNum; j < num; j++) {
                mSbcArray.FUN_0014e4a0(unk4FF4[i].get(j));
            }
            unk4FF4[i].setNum(0);
        }
        unk5004 = 0;
    }
    if (unk4FDC > 0) {
        for (u32 i = 0; i < 1; i++) {
            for (u32 j = 0, num = unk4FCC[i].mNum; j < num; j++) {
                releaseSbc(getSbc(*unk4FCC[i].get(j)));
            }
            unk4FCC[i].setNum(0);
        }
        unk4FDC = 0;
    }
    if (unk4FC8 > 0) {
        for (u32 i = 0; i < 1; i++) {
            for (u32 j = 0, num = unk4FB8[i].mNum; j < num; j++) {
                mSbcArray.FUN_0014e434(unk4FB8[i].get(j));
            }
            unk4FB8[i].setNum(0);
        }
        unk4FC8 = 0;
    }
}

void sCollision::vf18() {
    FUN_0015e7f4();
    mCollider.FUN_0017c674(0, 0, 0);
}

void sCollision::FUN_0017c65c() {
    mCollider.FUN_0017c674(0, 0, 0);
}

void sCollision::vf28() {
    mCollider.FUN_0017d578();
    mCollider.FUN_0017d4d4();
}

void sCollision::FUN_0014f0bc(MtObject* object) {
    unk46C0.FUN_0014f0c8(object);
}

void sCollision::FUN_0014f1b4(MtObject* object) {
    unk46C0.FUN_0014f1c0(object);
}

rCollision* sCollision::FUN_0014ecc0(u32 index) {
    Sbc* sbc = getSbc(index);
    return sbc ? sbc->unk54 : 0;
}

u32 sCollision::FUN_00160c3c(u32 type, f32 normalY) {
    bool ground = normalY > unk2C;
    bool slope = normalY > unk30;
    bool wall = normalY > 0.0f ? normalY <= unk30 : normalY >= unk34;
    switch (type & 0xffff) {
        case 0:
            if (ground) {
                return 1;
            }
            if (slope) {
                return 2;
            }
            return wall ? 4 : 8;
        case 1:
            if (ground || slope) {
                return 1;
            }
            return wall ? 4 : 8;
        case 2:
            if (ground || slope) {
                return 2;
            }
            return wall ? 4 : 8;
        case 3:
            return ground || slope || wall ? 4 : 8;
        case 4:
            return 16;
        case 5:
            if (ground) {
                return 1;
            }
            return slope || wall ? 4 : 8;
    }
    return 2;
}

Unk0017b300::Unk98* Unk0017b300::FUN_006bab4c() {
    return &unk98;
}

bool Unk0017b300::FUN_006bab54() const {
    return unk70 == 1;
}

bool Unk0017b300::FUN_006bab6c() const {
    return unk70 == 2;
}

MtVector3* Unk0017b300::FUN_006bab88() {
    return &unkA8;
}

bool Unk0017b300::FUN_006bab90(sCollision::SbcInfo& info) const {
    if (!unk24) {
        return true;
    }
    return (unk24->*unk28)(info, unk30);
}
