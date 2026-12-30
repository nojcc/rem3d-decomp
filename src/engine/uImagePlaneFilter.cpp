#include "engine/uImagePlaneFilter.h"
#include "engine/MtPropertyList.h"
#include "engine/rTexture.h"

// The name is ours: a colour component as a byte.
static inline u32 toByte(f32 value) {
    return value >= 1.0f ? 255 : static_cast<u32>(value * 255.0f);
}

void uImagePlaneFilter::FUN_0026d858(const MtVector4& color) {
    unkA0[0] = toByte(color.x);
    unkA0[1] = toByte(color.y);
    unkA0[2] = toByte(color.z);
    unkA0[3] = toByte(color.w);
}

MtVector4 uImagePlaneFilter::FUN_0026d818() const {
    return mColor;
}

rTexture* uImagePlaneFilter::FUN_0026b310() const {
    return mpTexture;
}

uImagePlaneFilter::Pair uImagePlaneFilter::FUN_0026d7f0() const {
    return mPos;
}

void uImagePlaneFilter::FUN_0026d7fc(const Pair& v) {
    setPos(v);
}

uImagePlaneFilter::Pair uImagePlaneFilter::FUN_0026d83c() const {
    return mScale;
}

void uImagePlaneFilter::FUN_0026d8e4(const Pair& v) {
    setScale(v);
}

f32 uImagePlaneFilter::FUN_0026d810() const {
    return mAngle;
}

void uImagePlaneFilter::FUN_0026d848(f32 angle) {
    mAngle = angle;
    unk84 = true;
}

void uImagePlaneFilter::vf10(MtPropertyList* list) {
    uFilter::vf10(list);
    list->FUN_002234b8(MtProperty(this, "mColor", MtProperty::TYPE_VECTOR4, &uImagePlaneFilter::FUN_0026d818,
                                  &uImagePlaneFilter::FUN_0026d858));
    list->FUN_002234b8(MtProperty(this, "mpTexture", "resource",
                                  reinterpret_cast<MtProperty::GetResource>(&uImagePlaneFilter::FUN_0026b310),
                                  reinterpret_cast<MtProperty::SetResource>(&uImagePlaneFilter::FUN_0026b318)));
    list->FUN_002234b8(MtProperty(this, "mBlendType", &mBlendType));
    list->FUN_002234b8(MtProperty(this, "Transform", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mPos", MtProperty::TYPE_FLOAT2, &uImagePlaneFilter::FUN_0026d7f0,
                                  &uImagePlaneFilter::FUN_0026d7fc));
    list->FUN_002234b8(MtProperty(this, "mScale", MtProperty::TYPE_FLOAT2, &uImagePlaneFilter::FUN_0026d83c,
                                  &uImagePlaneFilter::FUN_0026d8e4));
    list->FUN_002234b8(MtProperty(this, "mAngle", MtProperty::TYPE_F32, &uImagePlaneFilter::FUN_0026d810,
                                  &uImagePlaneFilter::FUN_0026d848));
}
