#include "engine/cGUIInstNull.h"
#include "engine/MtPropertyList.h"
#include "engine/Unk0046b3d0.h"

// The name is ours: the scale a member takes, at least FLT_EPSILON while flag 20 is set.
static inline f32 limitScale(f32 scale, u32 limited) {
    if (limited && scale < FLT_EPSILON) {
        scale = FLT_EPSILON;
    }
    return scale;
}

// The name is ours: the smaller of two values.
static inline f32 smaller(f32 a, f32 b) {
    return a < b ? a : b;
}

// Not placed: the constants of both property lists are part of one table with those of functions not written yet.
// cGUIInstance's words differ only in four offsets into it.
#ifdef NON_MATCHING
void cGUIInstance::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "Instance Property", MtProperty::TYPE_PAGE_BEGIN, 4));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP, 4));
    list->FUN_002234b8(MtProperty("mId", &mId, this, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(
        MtProperty("Visible", MtProperty::TYPE_BOOL, this, &cGUIInstance::FUN_006c062c, &cGUIInstance::FUN_001ef210));
    list->FUN_002234b8(
        MtProperty("DrawUpper", MtProperty::TYPE_BOOL, this, &cGUIInstance::FUN_006bfc58, &cGUIInstance::FUN_001ef48c));
    list->FUN_002234b8(
        MtProperty("DrawLower", MtProperty::TYPE_BOOL, this, &cGUIInstance::FUN_006bfc48, &cGUIInstance::FUN_001ef474));
    list->FUN_002234b8(
        MtProperty("Play", MtProperty::TYPE_BOOL, this, &cGUIInstance::FUN_006c0604, &cGUIInstance::FUN_001eff4c));
    list->FUN_002234b8(MtProperty("Mouse Reaction", MtProperty::TYPE_BOOL, this, &cGUIInstance::FUN_006bfc68,
                                  &cGUIInstance::FUN_001ef9a4));
    list->FUN_002234b8(
        MtProperty("Priority", MtProperty::TYPE_U32, this, &cGUIInstance::FUN_006bfc40, &cGUIInstance::FUN_001ef40c));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_PAGE_END));
}
#endif

// Close: the class test is branched differently, and the registers around it.
#ifdef NON_MATCHING
void cGUIInstNull::vf10(MtPropertyList* list) {
    cGUIInstance::vf10(list);
    list->FUN_002234b8(MtProperty(this, "Null Property", MtProperty::TYPE_PAGE_BEGIN, 4));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP, 4));
    bool kind = DTI.isKindOf(*getDTI());
    if (kind) {
        list->FUN_002234b8(
            MtProperty("DrawPass", MtProperty::TYPE_U32, this, &cGUIInstNull::getDrawPass, &cGUIInstNull::setDrawPass));
        list->FUN_002234b8(MtProperty("DepthState", MtProperty::TYPE_U32, this, &cGUIInstNull::getDepthState,
                                      &cGUIInstNull::setDepthState));
    }
    list->FUN_002234b8(
        MtProperty("Alignment", MtProperty::TYPE_U32, this, &cGUIInstNull::getAlignment, &cGUIInstNull::setAlignment));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "Position", MtProperty::TYPE_GROUP, 4));
    list->FUN_002234b8(
        MtProperty("PosX", MtProperty::TYPE_F32, this, &cGUIInstNull::FUN_006bfa44, &cGUIInstNull::FUN_001ed47c));
    list->FUN_002234b8(
        MtProperty("PosY", MtProperty::TYPE_F32, this, &cGUIInstNull::FUN_006bfa4c, &cGUIInstNull::FUN_001ed4a0));
    list->FUN_002234b8(
        MtProperty("PosZ", MtProperty::TYPE_F32, this, &cGUIInstNull::FUN_006bfa54, &cGUIInstNull::FUN_001ed4c4));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "Scale", MtProperty::TYPE_GROUP, 4));
    list->FUN_002234b8(
        MtProperty("SclX", MtProperty::TYPE_F32, this, &cGUIInstNull::FUN_006bfb34, &cGUIInstNull::FUN_001ee0cc));
    list->FUN_002234b8(
        MtProperty("SclY", MtProperty::TYPE_F32, this, &cGUIInstNull::FUN_006bfb3c, &cGUIInstNull::FUN_001ee10c));
    list->FUN_002234b8(
        MtProperty("SclZ", MtProperty::TYPE_F32, this, &cGUIInstNull::FUN_006bfb44, &cGUIInstNull::FUN_001ee14c));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "Rotation ", MtProperty::TYPE_GROUP, 4));
    list->FUN_002234b8(
        MtProperty("RotationX", MtProperty::TYPE_F32, this, &cGUIInstNull::getRotationX, &cGUIInstNull::setRotationX));
    list->FUN_002234b8(
        MtProperty("RotationY", MtProperty::TYPE_F32, this, &cGUIInstNull::getRotationY, &cGUIInstNull::setRotationY));
    list->FUN_002234b8(
        MtProperty("RotationZ", MtProperty::TYPE_F32, this, &cGUIInstNull::getRotationZ, &cGUIInstNull::setRotationZ));
    list->FUN_002234b8(
        MtProperty("Rotation", MtProperty::TYPE_F32, this, &cGUIInstNull::getRotationZ, &cGUIInstNull::setRotationZ));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "ColorControl Property", MtProperty::TYPE_GROUP, 4));
    list->FUN_002234b8(MtProperty("ColorControl", MtProperty::TYPE_U32, this, &cGUIInstNull::getColorControl,
                                  &cGUIInstNull::setColorControl));
    list->FUN_002234b8(MtProperty("ColorScale", MtProperty::TYPE_VECTOR4, this, &cGUIInstNull::getColorScale,
                                  &cGUIInstNull::setColorScale));
    list->FUN_002234b8(MtProperty("AmbientColor", MtProperty::TYPE_COLOR, this, &cGUIInstNull::getAmbientColor,
                                  &cGUIInstNull::setAmbientColor));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_PAGE_END));
}
#endif

void cGUIInstNull::setDrawPass(u32 pass) {
    mDrawPass = pass;
}

void cGUIInstNull::FUN_001ed28c(const MtVector4& pos) {
    if (mPos != pos) {
        mPos = pos;
        mFlag |= FLAG_DIRTY;
    }
}

void cGUIInstNull::setAlignment(u32 alignment) {
    if (mAlignment != alignment) {
        mAlignment = alignment;
        mFlag |= FLAG_DIRTY;
    }
}

void cGUIInstNull::vf30(Unk0046b3d0* context) {
    FUN_001ed338(context);
}

#ifdef NON_MATCHING
void cGUIInstNull::FUN_001ed338(Unk0046b3d0* context) {
    u32 pass = mDrawPass;
    if (pass != context->mDrawPass) {
        switch (pass) {
            case 1:
                context->unk2C = 2;
                context->unk04->FUN_0048d374(context->unk2C);
                break;
            case 2:
                context->unk2C = 12;
                context->unk04->FUN_0048d374(context->unk2C);
                break;
            case 3:
                context->unk2C = 6;
                context->unk04->FUN_0048d374(context->unk2C);
                break;
        }
        context->mDrawPass = pass;
    }
    if (mFlag & FLAG_20) {
        return;
    }
    u32 depth = mDepthState;
    if (depth == 0 || depth >= 5) {
        return;
    }
    context->mDepthState = depth;
    Unk0048d374* device = context->unk04;
    u32 state = device->unk228[DAT_008bfddc[context->mDepthState][context->unk08_16] & 0xfff];
    u8 ref = context->unk18_18 + context->unk18_2;
    if (device->unk17C != state || device->unk174_0 != ref) {
        device->unk17C = state;
        device->unk174_0 = ref;
        device->unk174_30 = 1;
    }
}
#endif

void cGUIInstNull::FUN_001ed47c(f32 x) {
    if (mPos.x != x) {
        mPos.x = x;
        mFlag |= FLAG_DIRTY;
    }
}

void cGUIInstNull::FUN_001ed4a0(f32 y) {
    if (mPos.y != y) {
        mPos.y = y;
        mFlag |= FLAG_DIRTY;
    }
}

void cGUIInstNull::FUN_001ed4c4(f32 z) {
    if (mPos.z != z) {
        mPos.z = z;
        mFlag |= FLAG_DIRTY;
    }
}

void cGUIInstNull::setRotationX(f32 degrees) {
    f32 old = mRotation.x;
    f32 x = degrees * 0.017453294f;
    if (old != x) {
        mRotation.x = x;
        mFlag |= FLAG_DIRTY;
    }
}

void cGUIInstNull::setRotationY(f32 degrees) {
    f32 old = mRotation.y;
    f32 y = degrees * 0.017453294f;
    if (old != y) {
        mRotation.y = y;
        mFlag |= FLAG_DIRTY;
    }
}

void cGUIInstNull::setRotationZ(f32 degrees) {
    f32 old = mRotation.z;
    f32 z = degrees * 0.017453294f;
    if (old != z) {
        mRotation.z = z;
        mFlag |= FLAG_DIRTY;
    }
}

void cGUIInstNull::setColorScale(const MtVector4& scale) {
    mColorScale.x = smaller(scale.x, 2.0f);
    mColorScale.y = smaller(scale.y, 2.0f);
    mColorScale.z = smaller(scale.z, 2.0f);
    mColorScale.w = smaller(scale.w, 2.0f);
}

void cGUIInstNull::setDepthState(u32 state) {
    mDepthState = state;
}

void cGUIInstNull::setAmbientColor(const MtColor& color) {
    mAmbientColor = color;
}

void cGUIInstNull::setColorControl(u32 control) {
    if (mColorControl != control) {
        mColorControl = control;
    }
}

void cGUIInstNull::vf28(f32 delta) {
}

void cGUIInstNull::FUN_001ee014() {
}

u32 cGUIInstNull::getColorControl() const {
    return mColorControl;
}

void cGUIInstNull::vf34(Unk0046b3d0* context) {
    switch (mColorControl) {
        case 0:
            context->FUN_0046b3d0();
            break;
    }
}

void cGUIInstNull::vf2C(Unk0046b3d0* context) {
    switch (mColorControl) {
        case 0: {
            MtColor color = mAmbientColor;
            context->FUN_0046b5e8(mColorScale,
                                  MtVector4((color.rgba & 0xff) / 255.0f, ((color.rgba >> 8) & 0xff) / 255.0f,
                                            ((color.rgba >> 16) & 0xff) / 255.0f, (color.rgba >> 24) / 255.0f));
            break;
        }
    }
}

void cGUIInstNull::FUN_001ee0cc(f32 x) {
    if (mScale.x != x) {
        mScale.x = limitScale(x, (mFlag & FLAG_20) >> 20);
        mFlag |= FLAG_DIRTY;
    }
}

void cGUIInstNull::FUN_001ee10c(f32 y) {
    if (mScale.y != y) {
        mScale.y = limitScale(y, (mFlag & FLAG_20) >> 20);
        mFlag |= FLAG_DIRTY;
    }
}

void cGUIInstNull::FUN_001ee14c(f32 z) {
    if (mScale.z != z) {
        mScale.z = limitScale(z, (mFlag & FLAG_20) >> 20);
        mFlag |= FLAG_DIRTY;
    }
}

#ifdef NON_MATCHING
cGUIInstNull::cGUIInstNull()
    : mDrawPass(0), mDepthState(0), mAlignment(0), mColorControl(2), mAmbientColor(0, 0, 0, 0) {
    mColorScale = MtVector4(1.0f, 1.0f, 1.0f, 1.0f);
    mPos = MtVector4(0.0f, 0.0f, 0.0f, 0.0f);
    mScale = MtVector3(1.0f, 1.0f, 1.0f);
    mRotation = MtVector3(0.0f, 0.0f, 0.0f);
}
#endif

cGUIInstNull::~cGUIInstNull() {
}

u32 cGUIInstNull::getDrawPass() const {
    return mDrawPass;
}

u32 cGUIInstNull::getAlignment() const {
    return mAlignment;
}

f32 cGUIInstNull::FUN_006bfa44() const {
    return mPos.x;
}

f32 cGUIInstNull::FUN_006bfa4c() const {
    return mPos.y;
}

f32 cGUIInstNull::FUN_006bfa54() const {
    return mPos.z;
}

f32 cGUIInstNull::getRotationX() const {
    return mRotation.x * 57.295776f;
}

f32 cGUIInstNull::getRotationY() const {
    return mRotation.y * 57.295776f;
}

f32 cGUIInstNull::getRotationZ() const {
    return mRotation.z * 57.295776f;
}

MtVector4 cGUIInstNull::getColorScale() const {
    return mColorScale;
}

u32 cGUIInstNull::getDepthState() const {
    return mDepthState;
}

MtColor cGUIInstNull::getAmbientColor() const {
    return mAmbientColor;
}

MT_NEW_INSTANCE(cGUIInstNull)

f32 cGUIInstNull::FUN_006bfb34() const {
    return mScale.x;
}

f32 cGUIInstNull::FUN_006bfb3c() const {
    return mScale.y;
}

f32 cGUIInstNull::FUN_006bfb44() const {
    return mScale.z;
}
