#include "engine/MtTriangle.h"
#include "engine/nZone.h"

#include <string.h>

#include "engine/MtMatrix.h"
#include "engine/MtPropertyList.h"

namespace nZone {

// Sets both ends of a box. The name is ours.
inline void setBox(MtAABB& box, const MtVector3& min, const MtVector3& max) {
    box.min = min;
    box.max = max;
}

// Whether the value lies between the two ends, given in either order. The name is ours.
inline bool isBetween(const f32& value, const f32& from, f32 to) {
    f32 low, high;
    if (from < to) {
        high = to;
        low = from;
    } else {
        high = from;
        low = to;
    }
    bool inside = true;
    if (value < low || value > high) {
        inside = false;
    }
    return inside;
}

MT_NEW_INSTANCE(ShapeInfoBase)

void ShapeInfoBase::vf38(const MtVector3& pos) {
}

bool ShapeInfoBase::vf18(const ShapeInfoBase& other) {
    mDecay = other.mDecay;
    return true;
}

void ShapeInfoBase::FUN_006044d8(f32 decay) {
    mDecay = decay <= 0.1f ? 0.1f : decay >= 1.0f ? 1.0f : decay;
}

ShapeInfoBase::ShapeInfoBase() : mDecay(1.0f) {
}

MT_NEW_INSTANCE(ShapeInfoArea)

#ifdef NON_MATCHING
// Not matching: the constants of the matrix are copied through other registers.
// The point moved by the matrix, divided by its fourth value. The name is ours.
inline MtVector3 transformCoord(const MtVector3& p, const MtMatrix& m) {
    f32 w = (m.v[3].w + m.v[0].w * p.x) + (m.v[1].w * p.y + m.v[2].w * p.z);
    w = w == 0.0f ? 0.0f : 1.0f / w;
    f32 x = (m.v[3].x + m.v[0].x * p.x) + (m.v[1].x * p.y + m.v[2].x * p.z);
    f32 y = (m.v[3].y + m.v[0].y * p.x) + (m.v[1].y * p.y + m.v[2].y * p.z);
    f32 z = (m.v[3].z + m.v[0].z * p.x) + (m.v[1].z * p.y + m.v[2].z * p.z);
    return MtVector3(x * w, y * w, z * w);
}

void ShapeInfoArea::vf38(const MtVector3& pos) {
    MtVector3 move = pos - vf34();
    MtMatrix m;
    m.v[0] = MtVector4(1.0f, 0.0f, 0.0f, 0.0f);
    m.v[1] = MtVector4(0.0f, 1.0f, 0.0f, 0.0f);
    m.v[2] = MtVector4(0.0f, 0.0f, 1.0f, 0.0f);
    m.v[3] = MtVector4(move.x, move.y, move.z, 1.0f);
    for (u32 i = 0; i < 4; ++i) {
        mVertex[i] = transformCoord(mVertex[i], m);
    }
    mBottom += move.y;
}
#endif

void ShapeInfoArea::FUN_00603e70(u32 count) {
}

bool ShapeInfoArea::vf18(const ShapeInfoBase& other) {
    const ShapeInfoArea& area = static_cast<const ShapeInfoArea&>(other);
    mDecay = area.mDecay;
    for (u32 i = 0; i < 4; ++i) {
        mVertex[i] = area.mVertex[i];
    }
    mBottom = area.mBottom;
    mHeight = area.mHeight;
    return true;
}

void ShapeInfoArea::setBottom(f32 bottom) {
    mBottom = bottom;
    mVertex[0].y = bottom;
    mVertex[1].y = bottom;
    mVertex[2].y = bottom;
    mVertex[3].y = bottom;
}

void ShapeInfoArea::setVertex(const MtVector3& pos, u32 index) {
    mVertex[index] = pos;
    mVertex[0].y = mBottom;
    mVertex[1].y = mBottom;
    mVertex[2].y = mBottom;
    mVertex[3].y = mBottom;
}

ShapeInfoArea::ShapeInfoArea() {
    mBottom = 0.0f;
    mHeight = 100.0f;
    mVertex[0] = MtVector3(50.0f, 0.0f, 50.0f);
    mVertex[1] = MtVector3(50.0f, 0.0f, -50.0f);
    mVertex[2] = MtVector3(-50.0f, 0.0f, -50.0f);
    mVertex[3] = MtVector3(-50.0f, 0.0f, 50.0f);
}

void ShapeInfoAABB::vf38(const MtVector3& pos) {
    MtAABB& box = mAABB;
    MtVector3 center = vf34();
    f32 x = pos.x - center.x, y = pos.y - center.y, z = pos.z - center.z;
    box.min.x += x;
    box.min.y += y;
    box.min.z += z;
    box.max.x += x;
    box.max.y += y;
    box.max.z += z;
}

void ShapeInfoAABB::FUN_006036ec(const MtVector3& pos) {
    FUN_00603cf4(pos, MIN_X | MIN_Y | MAX_Z);
}

void ShapeInfoAABB::FUN_006036f4(const MtVector3& pos) {
    FUN_00603cf4(pos, MIN_X | MAX_Y | MIN_Z);
}

void ShapeInfoAABB::FUN_006036fc(const MtVector3& pos) {
    FUN_00603cf4(pos, MIN_X | MAX_Y | MAX_Z);
}

void ShapeInfoAABB::FUN_00603704(const MtVector3& pos) {
    FUN_00603cf4(pos, MAX_X | MIN_Y | MIN_Z);
}

void ShapeInfoAABB::FUN_0060370c(const MtVector3& pos) {
    FUN_00603cf4(pos, MAX_X | MIN_Y | MAX_Z);
}

void ShapeInfoAABB::FUN_00603714(const MtVector3& pos) {
    FUN_00603cf4(pos, MAX_X | MAX_Y | MIN_Z);
}

void ShapeInfoAABB::FUN_0060371c(const MtVector3& pos) {
    FUN_00603cf4(pos, MAX_X | MAX_Y | MAX_Z);
}

bool ShapeInfoAABB::vf18(const ShapeInfoBase& other) {
    const ShapeInfoAABB& box = static_cast<const ShapeInfoAABB&>(other);
    mDecay = box.mDecay;
    mAABB = box.mAABB;
    return true;
}

#ifdef NON_MATCHING
// Not matching: the game loads the position inside each branch, after the other side's address, and compares it the
// other way round. The first function falls through into the second, so it is here with it.
void ShapeInfoAABB::FUN_00603cec(const MtVector3& pos) {
    FUN_00603cf4(pos, MIN_X | MIN_Y | MIN_Z);
}

// A least value at or past the greatest one is kept just short of it, and the other way round.
void ShapeInfoAABB::FUN_00603cf4(const MtVector3& pos, u32 corner) {
    const u32 minBits[3] = { MIN_X, MIN_Y, MIN_Z };
    for (u32 i = 0; i < 3; ++i) {
        if (minBits[i] & corner) {
            f32 value = pos[i];
            if (value > mAABB.max[i]) {
                value = mAABB.max[i] - 0.001f;
            }
            mAABB.min[i] = value;
        } else {
            f32 value = pos[i];
            if (value < mAABB.min[i]) {
                value = mAABB.min[i] + 0.001f;
            }
            mAABB.max[i] = value;
        }
    }
}
#endif

ShapeInfoAABB::ShapeInfoAABB() {
    setBox(mAABB, MtVector3(-50.0f, 0.0f, -50.0f), MtVector3(50.0f, 100.0f, 50.0f));
}

// The game has these as inline members of the two classes. They are here because what would emit them is the
// tables of virtual functions, which need the vf10 functions below.
ShapeInfoBase::~ShapeInfoBase() {
}

u32 ShapeInfoBase::vf20() const {
    return 0;
}

bool ShapeInfoBase::vf24(const MtVector3& pos) const {
    return false;
}

MtVector3 ShapeInfoBase::vf34() const {
    return MtVector3(0.0f, 50.0f, 0.0f);
}

ShapeInfoAABB::~ShapeInfoAABB() {
}

u32 ShapeInfoAABB::vf20() const {
    return 2;
}

#ifdef NON_MATCHING
// Not matching: the game's code for "outside" lies between the first test and the rest.
bool ShapeInfoAABB::vf24(const MtVector3& pos) const {
    if (pos.x < mAABB.min.x || pos.z < mAABB.min.z) {
        return false;
    }
    if (pos.x > mAABB.max.x || pos.z > mAABB.max.z) {
        return false;
    }
    if (pos.y < mAABB.min.y || pos.y > mAABB.max.y) {
        return false;
    }
    return true;
}
#endif

MtVector3 ShapeInfoAABB::vf34() const {
    return (mAABB.min + mAABB.max) * 0.5f;
}

MtVector3 ShapeInfoAABB::FUN_0071714c() const {
    return FUN_007172b0(MIN_X | MIN_Y | MAX_Z);
}

MtVector3 ShapeInfoAABB::FUN_00717154() const {
    return FUN_007172b0(MIN_X | MAX_Y | MIN_Z);
}

MtVector3 ShapeInfoAABB::FUN_0071715c() const {
    return FUN_007172b0(MIN_X | MAX_Y | MAX_Z);
}

MtVector3 ShapeInfoAABB::FUN_00717164() const {
    return FUN_007172b0(MAX_X | MIN_Y | MIN_Z);
}

MtVector3 ShapeInfoAABB::FUN_0071716c() const {
    return FUN_007172b0(MAX_X | MIN_Y | MAX_Z);
}

MtVector3 ShapeInfoAABB::FUN_00717174() const {
    return FUN_007172b0(MAX_X | MAX_Y | MIN_Z);
}

MtVector3 ShapeInfoAABB::FUN_0071717c() const {
    return FUN_007172b0(MAX_X | MAX_Y | MAX_Z);
}

#ifdef NON_MATCHING
// Not matching: some cases of the second function use other registers. The first function falls through
// into the second, so it is here with it.
MtVector3 ShapeInfoAABB::FUN_007172a8() const {
    return FUN_007172b0(MIN_X | MIN_Y | MIN_Z);
}

MtVector3 ShapeInfoAABB::FUN_007172b0(u32 corner) const {
    MtVector3 result(DAT_008edab0);
    switch (corner) {
        case MIN_X | MIN_Y | MIN_Z:
            result.x = mAABB.min.x;
            result.y = mAABB.min.y;
            result.z = mAABB.min.z;
            break;
        case MAX_X | MIN_Y | MIN_Z:
            result = MtVector3(mAABB.max.x, mAABB.min.y, mAABB.min.z);
            break;
        case MIN_X | MAX_Y | MIN_Z:
            result = MtVector3(mAABB.min.x, mAABB.max.y, mAABB.min.z);
            break;
        case MAX_X | MAX_Y | MIN_Z:
            result = MtVector3(mAABB.max.x, mAABB.max.y, mAABB.min.z);
            break;
        case MIN_X | MIN_Y | MAX_Z:
            result = MtVector3(mAABB.min.x, mAABB.min.y, mAABB.max.z);
            break;
        case MAX_X | MIN_Y | MAX_Z:
            result = MtVector3(mAABB.max.x, mAABB.min.y, mAABB.max.z);
            break;
        case MIN_X | MAX_Y | MAX_Z:
            result = MtVector3(mAABB.min.x, mAABB.max.y, mAABB.max.z);
            break;
        case MAX_X | MAX_Y | MAX_Z:
            result.x = mAABB.max.x;
            result.y = mAABB.max.y;
            result.z = mAABB.max.z;
            break;
    }
    return result;
}
#endif

ShapeInfoArea::~ShapeInfoArea() {
}

MtVector3 ShapeInfoArea::vf34() const {
    return FUN_00717418();
}

MtVector3 ShapeInfoArea::FUN_00717418() const {
    MtVector3 sum(DAT_008edab0);
    for (u32 i = 0; i < 4; ++i) {
        sum += mVertex[i];
    }
    sum *= 0.25f;
    return sum + MtVector3(0.0f, mHeight * 0.5f, 0.0f);
}

u32 ShapeInfoArea::vf20() const {
    return 1;
}

u32 ShapeInfoArea::FUN_007174e0() const {
    return 4;
}

f32 ShapeInfoArea::getBottom() const {
    return mBottom;
}

MtVector3 ShapeInfoArea::getVertex(u32 index) const {
    return mVertex[index];
}

bool ShapeInfoArea::vf24(const MtVector3& pos) const {
    if (!isBetween(pos.y, mVertex[0].y, mVertex[0].y + mHeight)) {
        return false;
    }
    return FUN_007175c8(pos);
}

bool ShapeInfoArea::FUN_007175c8(const MtVector3& pos) const {
    s32 winding = 0;
    for (u32 i = 0; i < 4; ++i) {
        const MtVector3 a = mVertex[i & 3];
        const MtVector3 b = mVertex[(i + 1) & 3];
        bool leftA = pos.x <= a.x;
        bool underA = pos.z <= a.z;
        bool leftB = pos.x <= b.x;
        bool underB = pos.z <= b.z;
        if (underA != underB) {
            if (leftA == leftB) {
                if (leftA) {
                    winding += underA ? -1 : 1;
                }
            } else if ((b.x - a.x) * (pos.z - a.z) / (b.z - a.z) + a.x >= pos.x) {
                winding += underA ? -1 : 1;
            }
        }
    }
    return winding != 0;
}

MT_NEW_INSTANCE(ShapeInfoOBB)

void ShapeInfoOBB::vf38(const MtVector3& pos) {
    MtMatrix& coord = mOBB.coord;
    MtVector3 center = vf34();
    f32 x = pos.x - center.x, y = pos.y - center.y, z = pos.z - center.z;
    coord.v[3] += MtVector4(x, y, z, 0.0f);
}

bool ShapeInfoOBB::vf18(const ShapeInfoBase& other) {
    const ShapeInfoOBB& box = static_cast<const ShapeInfoOBB&>(other);
    mDecay = box.mDecay;
    mOBB = box.mOBB;
    mDecayY = box.mDecayY;
    mDecayZ = box.mDecayZ;
    mIsEnableExtendedDecay = box.mIsEnableExtendedDecay;
    return true;
}

#ifdef NON_MATCHING
// Not matching: two sums take each other's registers.
void ShapeInfoOBB::setHeight(f32 height) {
    if (height >= 0.0f) {
        MtVector3 move = mOBB.getRow(1);
        move *= height - getHeight();
        move *= 0.5f;
        MtMatrix coord = mOBB.coord;
        coord.v[3] = mOBB.coord.v[3] + MtVector4(move.x, move.y, move.z, 0.0f);
        mOBB.coord = coord;
        mOBB.extent.y = height > 0.0f ? height * 0.5f : 0.0f;
    }
}
#endif

#ifdef NON_MATCHING
// Not matching: the matrices and the box are copied through other registers.
ShapeInfoOBB::ShapeInfoOBB() : mDecayY(1.0f), mDecayZ(1.0f), mIsEnableExtendedDecay(false) {
    MtMatrix coord;
    coord.v[0] = MtVector4(1.0f, 0.0f, 0.0f, 0.0f);
    coord.v[1] = MtVector4(0.0f, 1.0f, 0.0f, 0.0f);
    coord.v[2] = MtVector4(0.0f, 0.0f, 1.0f, 0.0f);
    coord.v[3] = MtVector4(0.0f, 50.0f, 0.0f, 1.0f);
    mOBB = MtOBB(coord, MtVector3(50.0f, 50.0f, 50.0f));
}
#endif

ShapeInfoOBB::~ShapeInfoOBB() {
}

u32 ShapeInfoOBB::vf20() const {
    return 3;
}

bool ShapeInfoOBB::vf24(const MtVector3& pos) const {
    return MtOBB::FUN_001c32cc(mOBB, pos);
}

MtVector3 ShapeInfoOBB::vf34() const {
    return mOBB.getRow(3);
}

f32 ShapeInfoOBB::getHeight() const {
    return mOBB.extent.y * 2.0f;
}

ShapeInfoSphere::ShapeInfoSphere() {
    mSphere.set(MtVector3(0.0f, 50.0f, 0.0f), 50.0f);
}

MT_NEW_INSTANCE(ShapeInfoSphere)

void ShapeInfoSphere::vf38(const MtVector3& pos) {
    mSphere.pos.x = pos.x;
    mSphere.pos.y = pos.y;
    mSphere.pos.z = pos.z;
}

bool ShapeInfoSphere::vf18(const ShapeInfoBase& other) {
    const ShapeInfoSphere& sphere = static_cast<const ShapeInfoSphere&>(other);
    mDecay = sphere.mDecay;
    mSphere = sphere.mSphere;
    return true;
}

ShapeInfoSphere::~ShapeInfoSphere() {
}

u32 ShapeInfoSphere::vf20() const {
    return 4;
}

bool ShapeInfoSphere::vf24(const MtVector3& pos) const {
    return MtSphere::FUN_001c5360(mSphere, pos);
}

MtVector3 ShapeInfoSphere::vf34() const {
    return mSphere.getPos();
}

namespace {
// The point t of the way along d from a. The name is ours.
inline MtVector3 addScaled(const MtVector3& a, const MtVector3& d, f32 t) {
    f32 x = a.x + d.x * t;
    f32 y = a.y + d.y * t;
    f32 z = a.z + d.z * t;
    return MtVector3(x, y, z);
}
} // namespace

ShapeInfoCapsule::ShapeInfoCapsule() {
    mCapsule.set(MtVector3(-50.0f, 50.0f, 0.0f), MtVector3(50.0f, 50.0f, 0.0f), 50.0f);
}

#ifdef NON_MATCHING
// Not matching: the allocation and the construction take each other's registers.
MT_NEW_INSTANCE(ShapeInfoCapsule)

// Not matching: the game calls vf34, which the compiler here puts inline.
void ShapeInfoCapsule::vf38(const MtVector3& pos) {
    MtVector3 move = pos - vf34();
    mCapsule.p0 += move;
    mCapsule.p1 += move;
}
#endif

bool ShapeInfoCapsule::vf18(const ShapeInfoBase& other) {
    const ShapeInfoCapsule& capsule = static_cast<const ShapeInfoCapsule&>(other);
    mDecay = capsule.mDecay;
    mCapsule = capsule.mCapsule;
    return true;
}

ShapeInfoCapsule::~ShapeInfoCapsule() {
}

u32 ShapeInfoCapsule::vf20() const {
    return 5;
}

bool ShapeInfoCapsule::vf24(const MtVector3& pos) const {
    return MtCapsule::FUN_001c62f4(mCapsule, pos);
}

MtVector3 ShapeInfoCapsule::vf34() const {
    return addScaled(mCapsule.p0, mCapsule.p1 - mCapsule.p0, 0.5f);
}

#ifdef NON_MATCHING
// Not matching: the constructor inlined here takes other registers for the constants.
MT_NEW_INSTANCE(ShapeInfoAABB)
#endif

ShapeInfoCylinder::ShapeInfoCylinder() {
    mCylinder.set(MtVector3(0.0f, 100.0f, 0.0f), MtVector3(0.0f, 0.0f, 0.0f), 50.0f);
}

#ifdef NON_MATCHING
// Not matching: the allocation and the construction take each other's registers.
MT_NEW_INSTANCE(ShapeInfoCylinder)

// Not matching: the game calls vf34, which the compiler here puts inline.
void ShapeInfoCylinder::vf38(const MtVector3& pos) {
    MtVector3 move = pos - vf34();
    mCylinder.p0 = mCylinder.p0 + move;
    mCylinder.p1 = mCylinder.p1 + move;
}
#endif

bool ShapeInfoCylinder::vf18(const ShapeInfoBase& other) {
    const ShapeInfoCylinder& cylinder = static_cast<const ShapeInfoCylinder&>(other);
    mDecay = cylinder.mDecay;
    mCylinder = cylinder.mCylinder;
    return true;
}

ShapeInfoCylinder::~ShapeInfoCylinder() {
}

u32 ShapeInfoCylinder::vf20() const {
    return 6;
}

bool ShapeInfoCylinder::vf24(const MtVector3& pos) const {
    return MtCylinder::FUN_001bddc0(mCylinder, pos);
}

MtVector3 ShapeInfoCylinder::vf34() const {
    return addScaled(mCylinder.p0, mCylinder.p1 - mCylinder.p0, 0.5f);
}

namespace {
// v, or the least when v is under it. The name is ours.
inline f32 atLeast(f32 v, f32 least) {
    return least > v ? least : v;
}
} // namespace

ShapeInfoCone::ShapeInfoCone() {
    mPos = DAT_008edab0;
    mHeight = 100.0f;
    mTopRadius = 100.0f;
    mBottomRadius = 50.0f;
}

MT_NEW_INSTANCE(ShapeInfoCone)

void ShapeInfoCone::vf38(const MtVector3& pos) {
    MtVector3 move = pos - vf34();
    mPos += move;
}

bool ShapeInfoCone::vf18(const ShapeInfoBase& other) {
    const ShapeInfoCone& cone = static_cast<const ShapeInfoCone&>(other);
    mDecay = cone.mDecay;
    mPos = cone.mPos;
    mHeight = cone.mHeight;
    mTopRadius = cone.mTopRadius;
    mBottomRadius = cone.mBottomRadius;
    return true;
}

ShapeInfoCone::~ShapeInfoCone() {
}

u32 ShapeInfoCone::vf20() const {
    return 10;
}

#ifdef NON_MATCHING
// Not matching: the registers, and the order in which the two positions are read.
bool ShapeInfoCone::vf24(const MtVector3& pos) const {
    const MtVector3 base = mPos;
    const MtVector3 p = pos;
    if (base.y > p.y || base.y + mHeight < p.y) {
        return false;
    }
    f32 above = p.y - base.y;
    MtVector3 aside = p - base;
    aside.y = 0.0f;
    f32 widest = mTopRadius > mBottomRadius ? mTopRadius : mBottomRadius;
    f32 distance = MtDot(aside, aside);
    if (distance > widest * widest || mHeight <= FLT_EPSILON) {
        return false;
    }
    f32 t = above / mHeight;
    f32 radius = (1.0f - t) * mBottomRadius + t * mTopRadius;
    if (radius * radius < distance) {
        return false;
    }
    return true;
}
#endif

MtVector3 ShapeInfoCone::vf34() const {
    return mPos + MtVector3(0.0f, mHeight * 0.5f, 0.0f);
}

f32 ShapeInfoCone::getHeight() const {
    return mHeight;
}

void ShapeInfoCone::setHeight(f32 height) {
    mHeight = atLeast(height, 0.001f);
}

ShapeInfoPoint::ShapeInfoPoint() {
    mPos = DAT_008edab0;
}

MT_NEW_INSTANCE(ShapeInfoPoint)

void ShapeInfoPoint::vf38(const MtVector3& pos) {
    mPos = pos;
}

bool ShapeInfoPoint::vf18(const ShapeInfoBase& other) {
    const ShapeInfoPoint& point = static_cast<const ShapeInfoPoint&>(other);
    mDecay = point.mDecay;
    mPos = point.mPos;
    return true;
}

ShapeInfoPoint::~ShapeInfoPoint() {
}

u32 ShapeInfoPoint::vf20() const {
    return 7;
}

bool ShapeInfoPoint::vf24(const MtVector3& pos) const {
    f32 x = mPos.x - pos.x, y = mPos.y - pos.y, z = mPos.z - pos.z;
    return x * x + y * y + z * z < FLT_EPSILON;
}

MtVector3 ShapeInfoPoint::vf34() const {
    return mPos;
}

namespace {
// Between a and b, t of the way. The name is ours.
inline MtVector3 blend(const MtVector3& a, const MtVector3& b, f32 t) {
    f32 s = 1.0f - t;
    MtVector3 r;
    r.x = a.x * s + b.x * t;
    r.y = a.y * s + b.y * t;
    r.z = a.z * s + b.z * t;
    return r;
}
} // namespace

ShapeInfoLine::ShapeInfoLine() {
    mLineSegment.p0 = MtVector3(-50.0f, 0.0f, 0.0f);
    mLineSegment.p1 = MtVector3(50.0f, 0.0f, 0.0f);
}

#ifdef NON_MATCHING
// Not matching: two registers are taken the other way round.
MT_NEW_INSTANCE(ShapeInfoLine)
#endif

void ShapeInfoLine::vf38(const MtVector3& pos) {
    MtLineSegment& line = mLineSegment;
    MtVector3 center = vf34();
    f32 x = pos.x - center.x, y = pos.y - center.y, z = pos.z - center.z;
    line.p0.x += x;
    line.p0.y += y;
    line.p0.z += z;
    line.p1.x += x;
    line.p1.y += y;
    line.p1.z += z;
}

bool ShapeInfoLine::vf18(const ShapeInfoBase& other) {
    const ShapeInfoLine& line = static_cast<const ShapeInfoLine&>(other);
    mDecay = line.mDecay;
    mLineSegment = line.mLineSegment;
    return true;
}

ShapeInfoLine::~ShapeInfoLine() {
}

u32 ShapeInfoLine::vf20() const {
    return 8;
}

bool ShapeInfoLine::vf24(const MtVector3& pos) const {
    return MtLineSegment::FUN_001c0c08(mLineSegment, pos);
}

MtVector3 ShapeInfoLine::vf34() const {
    return blend(mLineSegment.p0, mLineSegment.p1, 0.5f);
}

ShapeInfoPanel::ShapeInfoPanel() {
    mVertex[0] = MtVector3(50.0f, 0.0f, 50.0f);
    mVertex[1] = MtVector3(50.0f, 0.0f, -50.0f);
    mVertex[2] = MtVector3(-50.0f, 0.0f, -50.0f);
    mVertex[3] = MtVector3(-50.0f, 0.0f, 50.0f);
}

MT_NEW_INSTANCE(ShapeInfoPanel)

#ifdef NON_MATCHING
// Not matching: as the area's.
void ShapeInfoPanel::vf38(const MtVector3& pos) {
    MtVector3 move = pos - vf34();
    MtMatrix m;
    m.v[0] = MtVector4(1.0f, 0.0f, 0.0f, 0.0f);
    m.v[1] = MtVector4(0.0f, 1.0f, 0.0f, 0.0f);
    m.v[2] = MtVector4(0.0f, 0.0f, 1.0f, 0.0f);
    m.v[3] = MtVector4(move.x, move.y, move.z, 1.0f);
    for (u32 i = 0; i < 4; ++i) {
        mVertex[i] = transformCoord(mVertex[i], m);
    }
}
#endif

void ShapeInfoPanel::FUN_00605374() {
    MtVector3 carried = mVertex[0];
    for (u32 i = 0; i < 4; ++i) {
        u32 next = (i + 1) & 3;
        MtVector3 held = mVertex[next];
        mVertex[next] = carried;
        carried = held;
    }
}

bool ShapeInfoPanel::vf18(const ShapeInfoBase& other) {
    const ShapeInfoPanel& panel = static_cast<const ShapeInfoPanel&>(other);
    mDecay = panel.mDecay;
    for (u32 i = 0; i < 4; ++i) {
        mVertex[i] = panel.mVertex[i];
    }
    return true;
}

ShapeInfoPanel::~ShapeInfoPanel() {
}

u32 ShapeInfoPanel::vf20() const {
    return 9;
}

bool ShapeInfoPanel::vf24(const MtVector3& pos) const {
    MtTriangle halves[2];
    halves[0].p0 = mVertex[3];
    halves[0].p1 = mVertex[0];
    halves[0].p2 = mVertex[1];
    halves[1].p0 = mVertex[2];
    halves[1].p1 = mVertex[3];
    halves[1].p2 = mVertex[1];
    return MtTriangle::FUN_001bfdc0(halves[0], pos, 0.001f, true) ||
           MtTriangle::FUN_001bfdc0(halves[1], pos, 0.001f, true);
}

MtVector3 ShapeInfoPanel::vf34() const {
    return blend(mVertex[1], mVertex[3], 0.5f);
}

MT_NEW_INSTANCE(ShapeInfoGlobal)

ShapeInfoGlobal::ShapeInfoGlobal() {
}

ShapeInfoGlobal::~ShapeInfoGlobal() {
}

u32 ShapeInfoGlobal::vf20() const {
    return 11;
}

bool ShapeInfoGlobal::vf24(const MtVector3& pos) const {
    return true;
}

MtVector3 ShapeInfoGlobal::vf34() const {
    return DAT_008edab0;
}

MT_NEW_INSTANCE(cZoneShape)

cZoneShape::~cZoneShape() {
    if (mpShapeInfo) {
        delete mpShapeInfo;
        mpShapeInfo = 0;
    }
}

void Grid::Cell::setLayoutIDList(s32 id, u32 index) {
    mpLayoutIDList[index] = id;
}

s32 Grid::Cell::getLayoutIDList(u32 index) const {
    return mpLayoutIDList[index];
}

u32 Grid::Cell::FUN_007183cc() const {
    return mLayoutIDNum;
}

void Grid::Cell::FUN_00606c38(u32 num) {
    clear();
    if (num) {
        mpLayoutIDList = static_cast<s32*>(DTI.FUN_008048e0()->memAlloc(num * sizeof(s32), 16));
        mLayoutIDNum = num;
        memset(mpLayoutIDList, -1, num * sizeof(s32));
    }
}

Grid::Cell::~Cell() {
    clear();
}

MT_NEW_INSTANCE(Grid::Cell)

Grid::Grid() {
    mMinGridPos = DAT_008edab0;
    mMaxGridPos = DAT_008edab0;
}

Grid::~Grid() {
    for (u32 i = 0, num = getCellNum(); i < num; ++i) {
        mCell[i].clear();
    }
}

Grid& Grid::operator=(const Grid& other) {
    mMinGridPos = other.mMinGridPos;
    mMaxGridPos = other.mMaxGridPos;
    u32 num = getCellNum();
    for (u32 i = 0; i < num; ++i) {
        mCell[i] = other.mCell[i];
    }
    return *this;
}

void Grid::FUN_00606a2c() {
    for (u32 i = 0, num = getCellNum(); i < num; ++i) {
        mCell[i].clear();
    }
}

const Grid::Cell* Grid::FUN_007182fc(const MtVector3& pos) const {
    if (!(mMinGridPos.x < pos.x && mMinGridPos.z < pos.z && mMaxGridPos.x > pos.x && mMaxGridPos.z > pos.z)) {
        return 0;
    }
    f32 width = (mMaxGridPos.x - mMinGridPos.x) * (1.0f / 32.0f);
    if (!(width > 0.0f)) {
        return 0;
    }
    s32 x = 31 - static_cast<s32>((mMaxGridPos.x - pos.x) / width);
    if (x < 0) {
        return 0;
    }
    f32 depth = (mMaxGridPos.z - mMinGridPos.z) * (1.0f / 32.0f);
    if (!(depth > 0.0f)) {
        return 0;
    }
    s32 z = 31 - static_cast<s32>((mMaxGridPos.z - pos.z) / depth);
    if (z < 0) {
        return 0;
    }
    return &mCell[z * 32 + x];
}

// Not listed in the symbols yet.
MT_NEW_INSTANCE(Grid)

MT_ALIGNED_NEW(ShapeInfoBase)
MT_ALIGNED_NEW(ShapeInfoAABB)
MT_ALIGNED_NEW(ShapeInfoArea)
MT_ALIGNED_NEW(ShapeInfoOBB)
MT_ALIGNED_NEW(ShapeInfoSphere)
MT_ALIGNED_NEW(ShapeInfoCapsule)
MT_ALIGNED_NEW(ShapeInfoCylinder)
MT_ALIGNED_NEW(ShapeInfoCone)
MT_ALIGNED_NEW(ShapeInfoPoint)
MT_ALIGNED_NEW(ShapeInfoLine)
MT_ALIGNED_NEW(ShapeInfoPanel)
MT_ALIGNED_NEW(ShapeInfoGlobal)

#ifdef NON_MATCHING
// Not matching: the tables of constants do not have the same layout.
void ShapeInfoBase::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "Common", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "CenterPos", MtProperty::TYPE_VECTOR3, &ShapeInfoBase::vf34,
                                  &ShapeInfoBase::vf38, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "mDecay", &mDecay));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
}

void ShapeInfoArea::vf10(MtPropertyList* list) {
    ShapeInfoBase::vf10(list);
    list->FUN_002234b8(MtProperty(this, "Shape", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mVertex", MtProperty::TYPE_VECTOR3, &ShapeInfoArea::getVertex,
                                  &ShapeInfoArea::setVertex, 0, &ShapeInfoArea::FUN_007174e0,
                                  &ShapeInfoArea::FUN_00603e70));
    list->FUN_002234b8(
        MtProperty(this, "mBottom", MtProperty::TYPE_F32, &ShapeInfoArea::getBottom, &ShapeInfoArea::setBottom));
    list->FUN_002234b8(MtProperty(this, "mHeight", &mHeight));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
}

void ShapeInfoAABB::vf10(MtPropertyList* list) {
    ShapeInfoBase::vf10(list);
    list->FUN_002234b8(MtProperty(this, "Shape", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "minpos", MtProperty::TYPE_VECTOR3, &ShapeInfoAABB::FUN_007172a8,
                                  &ShapeInfoAABB::FUN_00603cec, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "maxpos", MtProperty::TYPE_VECTOR3, &ShapeInfoAABB::FUN_0071717c,
                                  &ShapeInfoAABB::FUN_0060371c, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "v000", MtProperty::TYPE_VECTOR3, &ShapeInfoAABB::FUN_007172a8,
                                  &ShapeInfoAABB::FUN_00603cec, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "v001", MtProperty::TYPE_VECTOR3, &ShapeInfoAABB::FUN_00717164,
                                  &ShapeInfoAABB::FUN_00603704, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "v010", MtProperty::TYPE_VECTOR3, &ShapeInfoAABB::FUN_00717154,
                                  &ShapeInfoAABB::FUN_006036f4, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "v011", MtProperty::TYPE_VECTOR3, &ShapeInfoAABB::FUN_00717174,
                                  &ShapeInfoAABB::FUN_00603714, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "v100", MtProperty::TYPE_VECTOR3, &ShapeInfoAABB::FUN_0071714c,
                                  &ShapeInfoAABB::FUN_006036ec, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "v101", MtProperty::TYPE_VECTOR3, &ShapeInfoAABB::FUN_0071716c,
                                  &ShapeInfoAABB::FUN_0060370c, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "v110", MtProperty::TYPE_VECTOR3, &ShapeInfoAABB::FUN_0071715c,
                                  &ShapeInfoAABB::FUN_006036fc, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "v111", MtProperty::TYPE_VECTOR3, &ShapeInfoAABB::FUN_0071717c,
                                  &ShapeInfoAABB::FUN_0060371c, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP));
    list->FUN_002234b8(MtProperty(this, "mAABB", &mAABB));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
}

void ShapeInfoOBB::vf10(MtPropertyList* list) {
    ShapeInfoBase::vf10(list);
    list->FUN_002234b8(MtProperty(this, "Extended Decay", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mIsEnableExtendedDecay", &mIsEnableExtendedDecay));
    list->FUN_002234b8(MtProperty(this, "mDecayX", &mDecay, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "mDecayY", &mDecayY));
    list->FUN_002234b8(MtProperty(this, "mDecayZ", &mDecayZ));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "Shape", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "Height", MtProperty::TYPE_F32, &ShapeInfoOBB::getHeight,
                                  &ShapeInfoOBB::setHeight, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "mOBB.extent", &mOBB.extent));
    list->FUN_002234b8(MtProperty(this, "mOBB.coord", &mOBB.coord));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP));
    list->FUN_002234b8(MtProperty(this, "mOBB", &mOBB, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
}

void ShapeInfoSphere::vf10(MtPropertyList* list) {
    ShapeInfoBase::vf10(list);
    list->FUN_002234b8(MtProperty(this, "Shape", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mSphere", &mSphere));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
}

void ShapeInfoCapsule::vf10(MtPropertyList* list) {
    ShapeInfoBase::vf10(list);
    list->FUN_002234b8(MtProperty(this, "Shape", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "Position0", &mCapsule.p0, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "Position1", &mCapsule.p1, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "Radius", &mCapsule.r, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mCapsule", &mCapsule));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
}

void ShapeInfoCylinder::vf10(MtPropertyList* list) {
    ShapeInfoBase::vf10(list);
    list->FUN_002234b8(MtProperty(this, "Shape", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "Position0", &mCylinder.p0, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "Position1", &mCylinder.p1, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "Radius", &mCylinder.r, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mCylinder", &mCylinder));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
}

void ShapeInfoCone::vf10(MtPropertyList* list) {
    ShapeInfoBase::vf10(list);
    list->FUN_002234b8(MtProperty(this, "Shape", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mPos", &mPos));
    list->FUN_002234b8(MtProperty(this, "mHeight", MtProperty::TYPE_F32, &ShapeInfoCone::getHeight,
                                  &ShapeInfoCone::setHeight, MtProperty::ATTR_ACCESSOR));
    list->FUN_002234b8(MtProperty(this, "mTopRadius", &mTopRadius));
    list->FUN_002234b8(MtProperty(this, "mBottomRadius", &mBottomRadius));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
}

#endif

void ShapeInfoPoint::vf10(MtPropertyList* list) {
    ShapeInfoBase::vf10(list);
    list->FUN_002234b8(MtProperty(this, "Shape", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mPos", &mPos));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
}

void ShapeInfoLine::vf10(MtPropertyList* list) {
    ShapeInfoBase::vf10(list);
    list->FUN_002234b8(MtProperty(this, "Shape", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "Position0", &mLineSegment.p0));
    list->FUN_002234b8(MtProperty(this, "Position1", &mLineSegment.p1));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
}

#ifdef NON_MATCHING
// Not matching: also without the game's last property, which calls FUN_00605374 and whose constructor is not
// declared.
void ShapeInfoPanel::vf10(MtPropertyList* list) {
    ShapeInfoBase::vf10(list);
    list->FUN_002234b8(MtProperty(this, "Shape", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mVertex", mVertex, MtProperty::ATTR_ARRAY, 4));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
}
#endif

} // namespace nZone
