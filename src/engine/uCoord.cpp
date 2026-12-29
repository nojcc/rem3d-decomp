#include "engine/uCoord.h"
#include "engine/MtPropertyList.h"

uCoord::MyDTI uCoord::DTI("uCoord", dtiOf<cUnit>(), sizeof(uCoord), 0, 1, 0, 0);

MtObject* uCoord::MyDTI::newInstance() const {
    return 0;
}

uCoord::uCoord() {
    mPos = DAT_008edab0;
    mQuat = DAT_008edca0;
    mScale = MtVector3(1.0f, 1.0f, 1.0f);
    mpParent = 0;
    mParentNo = -1;
    mOrder = 4;
    mParentFlags = 3;
}

uCoord::~uCoord() {
}

bool uCoord::vf30(MtSphere* sphere) {
    return false;
}

void uCoord::vf40(uCoord* parent, s32 no) {
    mpParent = parent;
    mParentNo = no;
}

const MtMatrix& uCoord::vf4C(s32 no) const {
    return unkB0;
}

uCoord* uCoord::getParent() {
    return mpParent;
}

u32 uCoord::getOrder() {
    return mOrder;
}

void uCoord::setOrder(u32 order) {
    mOrder = order;
}

u32 uCoord::getParentFlags() {
    return mParentFlags;
}

void uCoord::setParentFlags(u32 flags) {
    mParentFlags = flags;
}

void uCoord::FUN_00638ac4(const MtVector3& angle) {
    FUN_00639878(MtVector3(angle));
}

// Not matching: in vf44 the original loads mQuat and multiplies it by 2.0 in another order, with other registers for
// the products; every store is the same. getAngle builds the same matrix and differs in the same way.
// The conversion is written out in both: armcc does not inline a helper of this size with two users, and a getAngle
// that only calls one is small enough to be inlined into FUN_00639fe4.
#ifdef NON_MATCHING
void uCoord::vf44() {
    MtMatrix& m = unk70;
    const MtQuaternion& q = mQuat;
    f32 y2 = q.y * 2.0f;
    f32 z2 = q.z * 2.0f;
    f32 x2 = q.x * 2.0f;
    f32 wy = q.w * y2;
    f32 xy = q.x * y2;
    f32 yy = q.y * y2;
    f32 yz = q.y * z2;
    f32 wx = q.w * x2;
    f32 xx = q.x * x2;
    f32 wz = q.w * z2;
    f32 xz = q.x * z2;
    f32 zz = q.z * z2;
    m.v[0].x = 1.0f - (yy + zz);
    m.v[0].y = xy + wz;
    m.v[0].z = xz - wy;
    m.v[0].w = 0.0f;
    m.v[1].x = xy - wz;
    m.v[1].y = 1.0f - (xx + zz);
    m.v[1].z = yz + wx;
    m.v[1].w = 0.0f;
    m.v[2].x = xz + wy;
    m.v[2].y = yz - wx;
    m.v[2].z = 1.0f - (xx + yy);
    m.v[2].w = 0.0f;
    m.v[3].x = 0.0f;
    m.v[3].y = 0.0f;
    m.v[3].z = 0.0f;
    m.v[3].w = 1.0f;
    unk70.v[3] = MtVector4(mPos.x, mPos.y, mPos.z, 1.0f);
}

MtVector3 uCoord::getAngle() const {
    MtMatrix m;
    const MtQuaternion& q = mQuat;
    f32 y2 = q.y * 2.0f;
    f32 z2 = q.z * 2.0f;
    f32 x2 = q.x * 2.0f;
    f32 wy = q.w * y2;
    f32 xy = q.x * y2;
    f32 yy = q.y * y2;
    f32 yz = q.y * z2;
    f32 wx = q.w * x2;
    f32 xx = q.x * x2;
    f32 wz = q.w * z2;
    f32 xz = q.x * z2;
    f32 zz = q.z * z2;
    m.v[0].x = 1.0f - (yy + zz);
    m.v[0].y = xy + wz;
    m.v[0].z = xz - wy;
    m.v[0].w = 0.0f;
    m.v[1].x = xy - wz;
    m.v[1].y = 1.0f - (xx + zz);
    m.v[1].z = yz + wx;
    m.v[1].w = 0.0f;
    m.v[2].x = xz + wy;
    m.v[2].y = yz - wx;
    m.v[2].z = 1.0f - (xx + yy);
    m.v[2].w = 0.0f;
    m.v[3].x = 0.0f;
    m.v[3].y = 0.0f;
    m.v[3].z = 0.0f;
    m.v[3].w = 1.0f;
    switch (mOrder) {
        case 0:
            return m.FUN_0071b420();
        case 1:
            return m.FUN_0071b4fc();
        case 2:
            return m.FUN_0071b5dc();
        case 3:
            return m.FUN_0071b6bc();
        case 4:
            return m.FUN_0071b798();
        case 5:
            return m.FUN_0071b874();
        default:
            return DAT_008edab0;
    }
}
#endif

void uCoord::vf10(MtPropertyList* list) {
    cUnit::vf10(list);
    list->FUN_002234b8(MtProperty(this, "Coord", MtProperty::TYPE_GROUP, MtProperty::ATTR_GROUP | MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mPos", &mPos, MtProperty::ATTR_200 | MtProperty::ATTR_400));
    list->FUN_002234b8(MtProperty(this, "mAngle", MtProperty::TYPE_VECTOR3, &uCoord::getAngle, &uCoord::FUN_00638ac4,
                                  MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "mScale", &mScale, MtProperty::ATTR_200 | MtProperty::ATTR_400));
    list->FUN_002234b8(MtProperty(this, "mQuat", &mQuat, MtProperty::ATTR_200 | MtProperty::ATTR_400));
    list->FUN_002234b8(
        MtProperty(this, "mParentFlags", MtProperty::TYPE_U32, &uCoord::getParentFlags, &uCoord::setParentFlags));
    list->FUN_002234b8(MtProperty(this, "mOrder", MtProperty::TYPE_U32, &uCoord::getOrder, &uCoord::setOrder));
    list->FUN_002234b8(MtProperty(this, "mParentNo", &mParentNo));
    list->FUN_002234b8(MtProperty(this, "mpParent", reinterpret_cast<MtObject**>(&mpParent), MtProperty::ATTR_10));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END, MtProperty::ATTR_GROUP));
}

void uCoord::FUN_00639fe4(f32 angle) {
    MtVector3 a = getAngle();
    a.y = angle;
    FUN_00639878(a);
}
