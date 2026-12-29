#include "engine/cGUIObj2D.h"

#include "engine/MtPropertyList.h"

// Not placed: the constant table of the original is one with those of other files, so the offsets into it differ.
#ifdef NON_MATCHING
void cGUIObj2D::vf10(MtPropertyList* list) {
    cGUIObject::vf10(list);
    list->FUN_002234b8(MtProperty(this, "2D Property", MtProperty::TYPE_PAGE_BEGIN, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "ControlPoint", MtProperty::TYPE_U32, &cGUIObj2D::getControlPoint,
                                  &cGUIObj2D::setControlPoint));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "Position", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(
        MtProperty(this, "PosX", MtProperty::TYPE_F32, &cGUIObj2D::FUN_0071f560, &cGUIObj2D::FUN_00696ca0));
    list->FUN_002234b8(
        MtProperty(this, "PosY", MtProperty::TYPE_F32, &cGUIObj2D::FUN_0071f568, &cGUIObj2D::FUN_00696cd4));
    list->FUN_002234b8(
        MtProperty(this, "PosZ", MtProperty::TYPE_F32, &cGUIObj2D::FUN_0071f570, &cGUIObj2D::FUN_00696d08));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "Rotation ", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(
        MtProperty(this, "RotationX", MtProperty::TYPE_F32, &cGUIObj2D::getRotationX, &cGUIObj2D::setRotationX));
    list->FUN_002234b8(
        MtProperty(this, "RotationY", MtProperty::TYPE_F32, &cGUIObj2D::getRotationY, &cGUIObj2D::setRotationY));
    list->FUN_002234b8(
        MtProperty(this, "RotationZ", MtProperty::TYPE_F32, &cGUIObj2D::getRotationZ, &cGUIObj2D::setRotationZ));
    list->FUN_002234b8(
        MtProperty(this, "Rotation", MtProperty::TYPE_F32, &cGUIObj2D::getRotationZ, &cGUIObj2D::setRotationZ));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_PAGE_END));
}
#endif

void cGUIObj2D::FUN_00696ca0(f32 x) {
    if (mPos.x != x) {
        mPos.x = x;
        mFlag |= FLAG_MATRIX_CHANGED;
        setUnk5E(0, 3);
    }
}

void cGUIObj2D::FUN_00696cd4(f32 y) {
    if (mPos.y != y) {
        mPos.y = y;
        mFlag |= FLAG_MATRIX_CHANGED;
        setUnk5E(0, 3);
    }
}

void cGUIObj2D::FUN_00696d08(f32 z) {
    if (mPos.z != z) {
        mPos.z = z;
        mFlag |= FLAG_MATRIX_CHANGED;
        setUnk5E(0, 3);
    }
}

void cGUIObj2D::setRotationX(f32 degrees) {
    if (mRotation.x != degrees * (3.141593f / 180.0f)) {
        mRotation.x = degrees * (3.141593f / 180.0f);
        mFlag |= FLAG_MATRIX_CHANGED;
    }
}

void cGUIObj2D::setRotationY(f32 degrees) {
    if (mRotation.y != degrees * (3.141593f / 180.0f)) {
        mRotation.y = degrees * (3.141593f / 180.0f);
        mFlag |= FLAG_MATRIX_CHANGED;
    }
}

void cGUIObj2D::setRotationZ(f32 degrees) {
    if (mRotation.z != degrees * (3.141593f / 180.0f)) {
        mRotation.z = degrees * (3.141593f / 180.0f);
        mFlag |= FLAG_MATRIX_CHANGED;
    }
}

void cGUIObj2D::setControlPoint(u32 point) {
    if (mControlPoint != point) {
        mControlPoint = point;
        setUnk5E(0, 3);
    }
}

// The original saves lr alone, which it would do only with cGUIObject's constructor in the same file, and yet
// calls that constructor.
#ifdef NON_MATCHING
cGUIObj2D::cGUIObj2D() : mPos(0.0f, 0.0f, 0.0f, 1.0f), mRotation(0.0f, 0.0f, 0.0f, 0.0f), mControlPoint(0) {
}
#endif

MtObject* cGUIObj2D::MyDTI::newInstance() const {
    return 0;
}

f32 cGUIObj2D::FUN_0071f560() const {
    return mPos.x;
}

f32 cGUIObj2D::FUN_0071f568() const {
    return mPos.y;
}

f32 cGUIObj2D::FUN_0071f570() const {
    return mPos.z;
}

f32 cGUIObj2D::getRotationX() const {
    return mRotation.x * (180.0f / 3.14159265f);
}

f32 cGUIObj2D::getRotationY() const {
    return mRotation.y * (180.0f / 3.14159265f);
}

f32 cGUIObj2D::getRotationZ() const {
    return mRotation.z * (180.0f / 3.14159265f);
}

u32 cGUIObj2D::getControlPoint() const {
    return mControlPoint;
}

void cGUIObj2D::FUN_0071f5c0(f32* edges, const f32* size) const {
    switch (mControlPoint & 3) {
        case 0:
            edges[0] = 0.0f;
            edges[2] = size[0];
            break;
        case 1:
            edges[0] = size[0] * -0.5f;
            edges[2] = -edges[0];
            break;
        case 2:
            edges[0] = -size[0];
            edges[2] = 0.0f;
            break;
    }
    f32 down = mFlag & FLAG_Y_UP ? -1.0f : 1.0f;
    switch (mControlPoint & 0xc) {
        case 0:
            edges[1] = 0.0f;
            edges[3] = size[1] * down;
            break;
        case 4:
            edges[1] = size[1] * (down * -0.5f);
            edges[3] = -edges[1];
            break;
        case 8:
            edges[1] = size[1] * -down;
            edges[3] = 0.0f;
            break;
    }
}

// The names of the two below are ours.
static inline void transform(MtVector4* out, const MtMatrix& m, f32 x, f32 y, f32 z) {
    out->x = m.v[3].x + m.v[0].x * x + (m.v[1].x * y + m.v[2].x * z);
    out->y = m.v[3].y + m.v[0].y * x + (m.v[1].y * y + m.v[2].y * z);
    out->z = m.v[3].z + m.v[0].z * x + (m.v[1].z * y + m.v[2].z * z);
    out->w = 0.0f;
}

static inline void place(MtVector4* out, const MtMatrix& m, f32 x, f32 y) {
    out->x = x;
    out->y = y;
    out->z = 0.0f;
    transform(out, m, out->x, out->y, out->z);
}

#ifdef NON_MATCHING
void cGUIObj2D::FUN_0071f690(MtVector4* corners, const f32* size) const {
    f32 edges[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
    FUN_0071f5c0(edges, size);
    place(&corners[0], mMatrix, edges[0], edges[1]);
    place(&corners[1], mMatrix, edges[2], edges[3]);
    place(&corners[2], mMatrix, edges[2], edges[1]);
    place(&corners[3], mMatrix, edges[0], edges[3]);
}
#endif
