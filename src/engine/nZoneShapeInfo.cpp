#include "engine/nZoneShapeInfo.h"

#include "engine/MtPropertyList.h"

namespace nZone {

// Sets both ends of a box. The name is ours.
inline void setBox(MtAABB& box, const MtVector3& min, const MtVector3& max) {
    box.min = min;
    box.max = max;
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
// Short of the game's: the game keeps the addresses of the two sides' values apart in each branch. The first
// function falls through into the second, so it is here with it.
void ShapeInfoAABB::FUN_00603cec(const MtVector3& pos) {
    FUN_00603cf4(pos, MIN_X | MIN_Y | MIN_Z);
}

// A least value at or past the greatest one is kept just short of it, and the other way round.
void ShapeInfoAABB::FUN_00603cf4(const MtVector3& pos, u32 corner) {
    const u32 minBits[3] = { MIN_X, MIN_Y, MIN_Z };
    for (u32 i = 0; i < 3; ++i) {
        if (minBits[i] & corner) {
            f32 value = (&pos.x)[i];
            if (value > (&mAABB.max.x)[i]) {
                value = (&mAABB.max.x)[i] - 0.001f;
            }
            (&mAABB.min.x)[i] = value;
        } else {
            f32 value = (&pos.x)[i];
            if (value < (&mAABB.min.x)[i]) {
                value = (&mAABB.min.x)[i] + 0.001f;
            }
            (&mAABB.max.x)[i] = value;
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
// Short of the game's: the game's code for "outside" lies between the first test and the rest.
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
// Short of the game's: some cases of the second function use other registers. The first function falls through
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

#ifdef NON_MATCHING
// Short of the game's: the constructor inlined here takes other registers for the constants.
MT_NEW_INSTANCE(ShapeInfoAABB)
#endif

#ifdef NON_MATCHING
// Short of the game's: the tables of constants do not have the same layout.
void ShapeInfoBase::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "Common", MtProperty::TYPE_GROUP, 4));
    list->FUN_002234b8(
        MtProperty(this, "CenterPos", MtProperty::TYPE_VECTOR3, &ShapeInfoBase::vf34, &ShapeInfoBase::vf38, 2));
    list->FUN_002234b8(MtProperty(this, "mDecay", &mDecay));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
}

void ShapeInfoAABB::vf10(MtPropertyList* list) {
    ShapeInfoBase::vf10(list);
    list->FUN_002234b8(MtProperty(this, "Shape", MtProperty::TYPE_GROUP, 4));
    list->FUN_002234b8(MtProperty(this, "minpos", MtProperty::TYPE_VECTOR3, &ShapeInfoAABB::FUN_007172a8,
                                  &ShapeInfoAABB::FUN_00603cec, 2));
    list->FUN_002234b8(MtProperty(this, "maxpos", MtProperty::TYPE_VECTOR3, &ShapeInfoAABB::FUN_0071717c,
                                  &ShapeInfoAABB::FUN_0060371c, 2));
    list->FUN_002234b8(MtProperty(this, "v000", MtProperty::TYPE_VECTOR3, &ShapeInfoAABB::FUN_007172a8,
                                  &ShapeInfoAABB::FUN_00603cec, 2));
    list->FUN_002234b8(MtProperty(this, "v001", MtProperty::TYPE_VECTOR3, &ShapeInfoAABB::FUN_00717164,
                                  &ShapeInfoAABB::FUN_00603704, 2));
    list->FUN_002234b8(MtProperty(this, "v010", MtProperty::TYPE_VECTOR3, &ShapeInfoAABB::FUN_00717154,
                                  &ShapeInfoAABB::FUN_006036f4, 2));
    list->FUN_002234b8(MtProperty(this, "v011", MtProperty::TYPE_VECTOR3, &ShapeInfoAABB::FUN_00717174,
                                  &ShapeInfoAABB::FUN_00603714, 2));
    list->FUN_002234b8(MtProperty(this, "v100", MtProperty::TYPE_VECTOR3, &ShapeInfoAABB::FUN_0071714c,
                                  &ShapeInfoAABB::FUN_006036ec, 2));
    list->FUN_002234b8(MtProperty(this, "v101", MtProperty::TYPE_VECTOR3, &ShapeInfoAABB::FUN_0071716c,
                                  &ShapeInfoAABB::FUN_0060370c, 2));
    list->FUN_002234b8(MtProperty(this, "v110", MtProperty::TYPE_VECTOR3, &ShapeInfoAABB::FUN_0071715c,
                                  &ShapeInfoAABB::FUN_006036fc, 2));
    list->FUN_002234b8(MtProperty(this, "v111", MtProperty::TYPE_VECTOR3, &ShapeInfoAABB::FUN_0071717c,
                                  &ShapeInfoAABB::FUN_0060371c, 2));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP));
    list->FUN_002234b8(MtProperty(this, "mAABB", &mAABB));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
}
#endif

} // namespace nZone
