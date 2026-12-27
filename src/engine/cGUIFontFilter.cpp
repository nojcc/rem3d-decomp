#include "engine/cGUIFontFilter.h"

#include "engine/MtPropertyList.h"

MtObject* cGUIFontFilter::Dti::newInstance() const {
    return 0;
}

void cGUIFontFilterShadow::setDistance(u32 distance) {
    mDistance = distance;
    updateOffset();
}

void cGUIFontFilterShadow::setRotation(u32 rotation) {
    mRotation = rotation;
    updateOffset();
}

void cGUIFontFilterShadow::vf10(MtPropertyList* list) {
    vf18(list);
}

void cGUIFontFilterShadow::vf18(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "Distance", MtProperty::TYPE_U32, &cGUIFontFilterShadow::getDistance,
                                  &cGUIFontFilterShadow::setDistance));
    list->FUN_002234b8(MtProperty(this, "Rotation", MtProperty::TYPE_U32, &cGUIFontFilterShadow::getRotation,
                                  &cGUIFontFilterShadow::setRotation));
    list->FUN_002234b8(MtProperty(this, "Color", MtProperty::TYPE_COLOR, &cGUIFontFilterShadow::getColor,
                                  &cGUIFontFilterShadow::setColor));
}

// The instructions that put the colour together are in another order.
#ifdef NON_MATCHING
void cGUIFontFilterShadow::vf24(const Context& context, const DrawInfo& info, const Vertex& letter) {
    Vertex* vertex = static_cast<Vertex*>(context.mpBuffer->FUN_0048fb9c(1, sizeof(Vertex)));
    if (vertex) {
        MtColor shadow = mColor;
        MtColor color(shadow.c.r, shadow.c.g, shadow.c.b,
                      static_cast<u16>(shadow.c.a * (letter.mColor[0] >> 24)) / 255);
        *vertex = letter;
        f32 scaleX = 1.0f;
        f32 scaleY = 1.0f;
        if (info.mSize > 0.0f) {
            scaleX = info.mSize / info.mpFont->mSize;
            scaleY = info.mSize / info.mpFont->mSize;
        }
        f32 x = mOffsetX * scaleX;
        f32 y = mOffsetY * scaleY;
        vertex->mPos[0] += x;
        vertex->mPos[1] += y;
        vertex->mPos[2] += x;
        vertex->mPos[3] += y;
        vertex->mColor[0] = vertex->mColor[1] = vertex->mColor[2] = vertex->mColor[3] = color.rgba;
    }
}
#endif

void cGUIFontFilterShadow::setColor(const MtColor& color) {
    mColor = color;
}

void cGUIFontFilterBorder::setDistance(s32 distance) {
    mDistance = distance;
}

void cGUIFontFilterBorder::vf10(MtPropertyList* list) {
    vf18(list);
}

void cGUIFontFilterBorder::vf18(MtPropertyList* list) {
    list->FUN_002234b8(
        MtProperty(this, "Type", MtProperty::TYPE_U32, &cGUIFontFilterBorder::getType, &cGUIFontFilterBorder::setType));
    list->FUN_002234b8(MtProperty(this, "Distance", MtProperty::TYPE_S32, &cGUIFontFilterBorder::getDistance,
                                  &cGUIFontFilterBorder::setDistance));
    list->FUN_002234b8(MtProperty(this, "Color", MtProperty::TYPE_COLOR, &cGUIFontFilterBorder::getColor,
                                  &cGUIFontFilterBorder::setColor));
}

void cGUIFontFilterBorder::setType(u32 type) {
    mType = type;
}

void cGUIFontFilterBorder::setColor(const MtColor& color) {
    mColor = color;
}

void cGUIFontFilterShading::vf10(MtPropertyList* list) {
    vf18(list);
}

void cGUIFontFilterShading::vf18(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "Color", MtProperty::TYPE_COLOR, &cGUIFontFilterShading::getColor,
                                  &cGUIFontFilterShading::setColor));
}

void cGUIFontFilterShading::setColor(const MtColor& color) {
    mColor = color;
}

void cGUIFontFilterGradationOverlay::vf10(MtPropertyList* list) {
    vf18(list);
}

void cGUIFontFilterGradationOverlay::vf18(MtPropertyList* list) {
    list->FUN_002234b8(
        MtProperty(this, "Texture", "resource",
                   reinterpret_cast<MtProperty::GetResource>(&cGUIFontFilterGradationOverlay::getTexture),
                   static_cast<MtProperty::SetResource>(&cGUIFontFilterGradationOverlay::setTexture)));
}

void cGUIFontFilterTextureBlend::vf10(MtPropertyList* list) {
    vf18(list);
}

void cGUIFontFilterTextureBlend::vf18(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "Type", MtProperty::TYPE_U32, &cGUIFontFilterTextureBlend::getType,
                                  &cGUIFontFilterTextureBlend::setType));
    list->FUN_002234b8(MtProperty(this, "Texture", "resource",
                                  reinterpret_cast<MtProperty::GetResource>(&cGUIFontFilterTextureBlend::getTexture),
                                  static_cast<MtProperty::SetResource>(&cGUIFontFilterTextureBlend::setTexture)));
}

void cGUIFontFilterGradationOverlay::setTexture(cResource* texture) {
    mTexture.set(texture);
}

void cGUIFontFilterTextureBlend::setTexture(cResource* texture) {
    mTexture.set(texture);
}

void cGUIFontFilterTextureBlend::setType(u32 type) {
    mType = type;
}

// The two offsets are zeroed through other registers.
#ifdef NON_MATCHING
MT_NEW_INSTANCE(cGUIFontFilterShadow)
#endif

u32 cGUIFontFilterShadow::getDistance() const {
    return mDistance;
}

u32 cGUIFontFilterShadow::getRotation() const {
    return mRotation;
}

MtColor cGUIFontFilterShadow::getColor() const {
    return mColor;
}

s32 cGUIFontFilterBorder::getDistance() const {
    return mDistance;
}

u32 cGUIFontFilterBorder::getType() const {
    return mType;
}

MtColor cGUIFontFilterBorder::getColor() const {
    return mColor;
}

MtColor cGUIFontFilterShading::getColor() const {
    return mColor;
}

u32 cGUIFontFilterTextureBlend::getType() const {
    return mType;
}

cResource* cGUIFontFilterGradationOverlay::getTexture() {
    return mTexture.mp;
}

cResource* cGUIFontFilterTextureBlend::getTexture() {
    return mTexture.mp;
}

void cGUIFontFilterGradationOverlay::vf24(const Context& context, const DrawInfo& info, const Vertex& letter) {
    if (mTexture.mp) {
        Vertex* vertex = static_cast<Vertex*>(context.mpBuffer->FUN_0048fb9c(1, sizeof(Vertex)));
        if (vertex) {
            *vertex = letter;
        }
    }
}

bool cGUIFontFilterGradationOverlay::vf2C() const {
    return mTexture.mp == 0;
}

void cGUIFontFilterTextureBlend::vf24(const Context& context, const DrawInfo& info, const Vertex& letter) {
    if (mTexture.mp) {
        Vertex* vertex = static_cast<Vertex*>(context.mpBuffer->FUN_0048fb9c(1, sizeof(Vertex)));
        if (vertex) {
            *vertex = letter;
        }
    }
}

bool cGUIFontFilterTextureBlend::vf2C() const {
    return mTexture.mp == 0;
}

void cGUIFontFilterShading::vf24(const Context& context, const DrawInfo& info, const Vertex& letter) {
}

void cGUIFontFilterGradationOverlay::vf28(Context& context) {
    if (context.unk08_20 == 1) {
        context.unk08_20 = 0;
        context.mpBuffer->FUN_0048fdf4();
    }
    u32 state = context.unk0C_0 + (context.unk08_0 ? 2 : 0);
    context.mpBuffer->FUN_0048df98(0xd73762ab, DAT_008bfe40[state].unk04);
}

void cGUIFontFilterTextureBlend::vf28(Context& context) {
    if (context.unk08_20 == 1) {
        context.unk08_20 = 0;
        context.mpBuffer->FUN_0048fdf4();
    }
    u32 state = context.unk0C_0 + (context.unk08_0 ? 2 : 0);
    context.mpBuffer->FUN_0048df98(0xd73762ab, DAT_008bfe40[state].unk04);
}

MT_NEW_INSTANCE(cGUIFontFilterGradationOverlay)

MT_NEW_INSTANCE(cGUIFontFilterTextureBlend)

// The names of the two below are ours.
static inline void flush(cGUIFontFilter::Context& context) {
    if (context.unk08_20 == 1) {
        context.unk08_20 = 0;
        context.mpBuffer->FUN_0048fdf4();
    }
}

static inline void copy4(f32* dst, const f32* src) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
}

// The two state functions load the context's fields in another order.
#ifdef NON_MATCHING
void cGUIFontFilterGradationOverlay::vf20(Context& context) {
    if (mTexture.mp) {
        DrawBuffer* buffer = context.mpBuffer;
        u32 state = (context.unk08_0 ? 2 : 0) + context.unk0C_0;
        buffer->FUN_0048df98(0xd73762ab, DAT_008bfe40[state].unk08[0]);
        buffer->setTexture(reinterpret_cast<const FontFilterTexture*>(mTexture.mp)->mpHandle);
    }
}

void cGUIFontFilterTextureBlend::vf20(Context& context) {
    if (mTexture.mp) {
        DrawBuffer* buffer = context.mpBuffer;
        u32 state = (context.unk08_0 ? 2 : 0) + context.unk0C_0;
        buffer->FUN_0048df98(0xd73762ab, DAT_008bfe40[state].unk08[0]);
        const FontFilterTexture* texture = reinterpret_cast<const FontFilterTexture*>(mTexture.mp);
        buffer->setTexture(texture->mpHandle);
        buffer->mFlag |= 2;
        f32* constants = buffer->allocConstants();
        if (constants) {
            f32 values[4] = { 1.0f, 1.0f, 0.0f, 0.0f };
            values[2] = reinterpret_cast<const FontFilterTexture*>(mTexture.mp)->unkD0;
            f32 height = reinterpret_cast<const FontFilterTexture*>(mTexture.mp)->unkD4;
            values[3] = context.unk0C_0 ? -height : height;
            copy4(constants, values);
            buffer->mFlag &= ~2;
        }
    }
}
#endif

// The original copies the constants two at a time in a loop, where this copies them all at once.
#ifdef NON_MATCHING
void cGUIFontFilterGradationOverlay::vf1C(Context& context, const DrawInfo& info) {
    if (mTexture.mp && info.mHeight != 0.0f) {
        DrawBuffer* buffer = context.mpBuffer;
        flush(context);
        buffer->mFlag |= 2;
        f32* constants = buffer->allocConstants();
        if (constants) {
            f32 values[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
            f32 bottom = info.mTop + info.mHeight;
            values[2] = context.unk0C_0 ? -bottom : bottom;
            f32 sign = context.unk0C_0 ? -1.0f : 1.0f;
            values[3] = sign / info.mHeight;
            copy4(constants, values);
            buffer->mFlag &= ~2;
        }
    }
}

void cGUIFontFilterTextureBlend::vf1C(Context& context, const DrawInfo& info) {
    if (mTexture.mp && mType == 0) {
        DrawBuffer* buffer = context.mpBuffer;
        flush(context);
        buffer->mFlag |= 2;
        f32* constants = buffer->allocConstants();
        if (constants) {
            f32 values[4] = { 2.0f, 2.0f, 0.0f, 0.0f };
            values[2] = reinterpret_cast<const FontFilterTexture*>(mTexture.mp)->unkD0;
            f32 height = reinterpret_cast<const FontFilterTexture*>(mTexture.mp)->unkD4;
            values[3] = context.unk0C_0 ? -height : height;
            copy4(constants, values);
            values[0] = 0.0f;
            values[1] = context.unk0C_0 ? -info.mTop : info.mTop;
            copy4(constants + 4, values);
            buffer->mFlag &= ~2;
        }
    }
}
#endif
