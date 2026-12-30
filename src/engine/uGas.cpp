#include "engine/uGas.h"
#include "engine/MtPropertyList.h"
#include "engine/nDrawRasterizerState.h"
#include "engine/nDrawTexture.h"
#include "engine/sCamera.h"
#include "engine/sScene.h"
#include "engine/uCamera.h"

uGas::MyDTI uGas::DTI("uGas", dtiOf<cUnit>(), sizeof(uGas));

// What the two states the gas is drawn with are made from.
const nDraw::RasterizerState::Desc sGasRasterizerDesc = { 1, 2, 2, { 0, 0, 0 }, 0, 0, 1.0f, 0.0f, 10.0f };

namespace {

// A float as a half float. The name is ours.
inline s16 toFloat16(f32 value) {
    union {
        f32 f;
        u32 u;
    } bits;
    bits.f = value;
    s32 sign = (bits.u >> 16) & 0x8000;
    s32 exponent = static_cast<s32>((bits.u >> 23) & 0xff) - 112;
    s32 mantissa = bits.u & 0x7fffff;
    if (exponent <= 0) {
        if (exponent < -10) {
            return 0;
        }
        mantissa |= 0x800000;
        return sign | ((mantissa >> (1 - exponent)) >> 13);
    }
    if (exponent == 143) { // infinity or not a number
        if (mantissa == 0) {
            return sign | 0x7c00;
        }
        mantissa >>= 13;
        return sign | mantissa | (mantissa == 0) | 0x7c00;
    }
    if (exponent > 30) {
        return sign | 0x7c00;
    }
    return sign | (exponent << 10) | (mantissa >> 13);
}

} // namespace

MT_NEW_INSTANCE(uGas)

// The original builds the two zero vectors from one copy of zero less, and keeps 128 and 255 in two registers
// across the colour loop, where this is three instructions longer.
#ifdef NON_MATCHING
uGas::uGas() {
    unk54 = DAT_008b6490;
    unk58 = true;
    unk5C = 0;
    unk60 = true;
    mDensitySrc = 0;
    unk68 = true;
    mAccumulationMax = 1.0f;
    mColorLUT = 0;
    unk78 = MtVector4(0.0f, 0.0f, 0.0f, 0.0f);
    unk88 = MtVector4(0.0f, 0.0f, 0.0f, 0.0f);
    mAttenuation = 1.0f;
    mViewportNo = 0;
    unkA0 = true;
    unkA4[0] = 0;
    unkA4[1] = 0;
    unkA4[2] = 0;
    unkB0 = DAT_008edb80; // identity
    mDistanceType = 0;
    mStart = 10.0f;
    mEnd = 50.0f;
    mDensity = 1.0f;
    mExponentDensity = 15.0f;
    mCurve = DAT_008e5740;
    mDeltaZ = 100.0f;
    mZFlip = 0;
    unk1A4 = 0;
    unk1A8 = true;
    unk1AC = 0;
    unk1B0 = 0;
    sScene::getInstance()->FUN_006212e8(this);
    for (u32 i = 0; i < 9; i++) {
        mColor[i] = MtColor(128, 128, 128, 255);
    }
    mDrawMode = 1;
    unk14C[0] = DAT_00840058;
    unk14C[1] = DAT_00840058;
}
#endif

uGas::~uGas() {
    sScene::getInstance()->FUN_0062133c(this);
    nDraw::releaseDrawResource(unk5C);
    nDraw::releaseDrawResource(unkA4[0]);
    nDraw::releaseDrawResource(unkA4[1]);
    nDraw::releaseDrawResource(unkA4[2]);
    nDraw::releaseDrawResource(unk1AC);
    nDraw::releaseDrawResource(unk1B0);
}

void uGas::setDensity(f32 density) {
    mDensity = density;
    unk58 = true;
}

void uGas::FUN_004769ec(s8 flip) {
    mZFlip = flip;
    unk60 = true;
}

void uGas::setColorLUT(u32 lut) {
    unk60 = true;
    mColorLUT = lut;
}

void uGas::setLightMax(f32 value) {
    unk78.y = value;
    unk60 = true;
}

void uGas::setLightMin(f32 value) {
    unk78.x = value;
    unk60 = true;
}

void uGas::setLightColor(const MtColor& color) {
    if (color.rgba != unk54.rgba) {
        unk54 = color;
        unk60 = true;
    }
}

template <u32 N> void uGas::FUN_007f48e8(const MtColor& color) {
    if (color.rgba != mColor[N].rgba) {
        mColor[N] = color;
        unkA0 = true;
    }
}

// Differs in the first loop only, in the order of the conversions to float and in the registers that hold them.
#ifdef NON_MATCHING
void uGas::FUN_00476a48() {
    nDraw::releaseDrawResource(unkA4[0]);
    nDraw::releaseDrawResource(unkA4[1]);
    nDraw::releaseDrawResource(unkA4[2]);
    // Each colour's part, then the steps between them.
    f32 r[16];
    f32 g[16];
    f32 b[16];
    for (u32 i = 0; i < 8; i++) {
        MtColor color = mColor[i];
        f32 red = color.c.r * (1.0f / 255.0f);
        f32 green = color.c.g * (1.0f / 255.0f);
        f32 blue = color.c.b * (1.0f / 255.0f);
        r[i] = red;
        g[i] = green;
        b[i] = blue;
    }
    for (u32 i = 0; i < 8; i++) {
        r[i + 8] = r[i + 1] - r[i];
        g[i + 8] = g[i + 1] - g[i];
        b[i + 8] = b[i + 1] - b[i];
    }
    unkA4[0] = new (16) nDraw::Texture(16, 1, 1, 13, 0, 0, 1, 0, 0, r);
    unkA4[1] = new (16) nDraw::Texture(16, 1, 1, 13, 0, 0, 1, 0, 0, g);
    unkA4[2] = new (16) nDraw::Texture(16, 1, 1, 13, 0, 0, 1, 0, 0, b);
    unkA0 = false;
}
#endif

// Matches up to "Color0", whose loads are in another order. From "Color5" on the original keeps the address of the
// member pointer table in a register, and this loads it again for the "Gas" group.
#ifdef NON_MATCHING
// The braces are needed: the original builds the properties inside them in another place on the stack than those
// outside.
void uGas::vf10(MtPropertyList* list) {
    cUnit::vf10(list);
    list->FUN_002234b8(
        MtProperty(this, "Distance table", MtProperty::TYPE_GROUP, MtProperty::ATTR_GROUP | MtProperty::ATTR_4));
    {
        list->FUN_002234b8(MtProperty(this, "mViewportNo", &mViewportNo));
        list->FUN_002234b8(
            MtProperty(this, "mDistanceType", MtProperty::TYPE_U32, &uGas::getDistanceType, &uGas::setDistanceType));
        list->FUN_002234b8(MtProperty(this, "mDensity", MtProperty::TYPE_F32, &uGas::getDensity, &uGas::setDensity));
        list->FUN_002234b8(MtProperty(this, "mExponentDensity", MtProperty::TYPE_F32, &uGas::getExponentDensity,
                                      &uGas::setExponentDensity));
        list->FUN_002234b8(MtProperty(this, "mStart", MtProperty::TYPE_F32, &uGas::getStart, &uGas::setStart));
        list->FUN_002234b8(MtProperty(this, "mEnd", MtProperty::TYPE_F32, &uGas::getEnd, &uGas::setEnd));
        list->FUN_002234b8(MtProperty(this, "mDeltaZ", MtProperty::TYPE_F32, &uGas::getDeltaZ, &uGas::setDeltaZ));
        list->FUN_002234b8(MtProperty(this, "mZFlip", MtProperty::TYPE_BOOL, &uGas::isZFlip, &uGas::FUN_004769ec));
        list->FUN_002234b8(MtProperty(this, "mCurve", MtProperty::TYPE_HERMITE_CURVE, &uGas::FUN_006f0ba8,
                                      &uGas::FUN_00477bf4, MtProperty::ATTR_800));
    }
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "Accumulation color table", MtProperty::TYPE_GROUP,
                                  MtProperty::ATTR_GROUP | MtProperty::ATTR_4));
    {
        list->FUN_002234b8(
            MtProperty(this, "Color0", MtProperty::TYPE_COLOR, &uGas::FUN_007fd13c<0>, &uGas::FUN_007f48e8<0>));
        list->FUN_002234b8(
            MtProperty(this, "Color1", MtProperty::TYPE_COLOR, &uGas::FUN_007fd13c<1>, &uGas::FUN_007f48e8<1>));
        list->FUN_002234b8(
            MtProperty(this, "Color2", MtProperty::TYPE_COLOR, &uGas::FUN_007fd13c<2>, &uGas::FUN_007f48e8<2>));
        list->FUN_002234b8(
            MtProperty(this, "Color3", MtProperty::TYPE_COLOR, &uGas::FUN_007fd13c<3>, &uGas::FUN_007f48e8<3>));
        list->FUN_002234b8(
            MtProperty(this, "Color4", MtProperty::TYPE_COLOR, &uGas::FUN_007fd13c<4>, &uGas::FUN_007f48e8<4>));
        list->FUN_002234b8(
            MtProperty(this, "Color5", MtProperty::TYPE_COLOR, &uGas::FUN_007fd13c<5>, &uGas::FUN_007f48e8<5>));
        list->FUN_002234b8(
            MtProperty(this, "Color6", MtProperty::TYPE_COLOR, &uGas::FUN_007fd13c<6>, &uGas::FUN_007f48e8<6>));
        list->FUN_002234b8(
            MtProperty(this, "Color7", MtProperty::TYPE_COLOR, &uGas::FUN_007fd13c<7>, &uGas::FUN_007f48e8<7>));
        list->FUN_002234b8(
            MtProperty(this, "Color8", MtProperty::TYPE_COLOR, &uGas::FUN_007fd13c<8>, &uGas::FUN_007f48e8<8>));
    }
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "Gas", MtProperty::TYPE_GROUP, MtProperty::ATTR_GROUP | MtProperty::ATTR_4));
    {
        list->FUN_002234b8(
            MtProperty(this, "mDensitySrc", MtProperty::TYPE_U32, &uGas::FUN_006f0be0, &uGas::FUN_00477ef0));
        list->FUN_002234b8(MtProperty(this, "mColorLUT", MtProperty::TYPE_U32, &uGas::getColorLUT, &uGas::setColorLUT));
        list->FUN_002234b8(MtProperty(this, "mAccumulationMax", MtProperty::TYPE_F32, &uGas::getAccumulationMax,
                                      &uGas::setAccumulationMax));
        list->FUN_002234b8(
            MtProperty(this, "LightColor", MtProperty::TYPE_COLOR, &uGas::getLightColor, &uGas::setLightColor));
        list->FUN_002234b8(MtProperty(this, "LightMin", MtProperty::TYPE_F32, &uGas::getLightMin, &uGas::setLightMin));
        list->FUN_002234b8(MtProperty(this, "LightMax", MtProperty::TYPE_F32, &uGas::getLightMax, &uGas::setLightMax));
        list->FUN_002234b8(MtProperty(this, "LightAttenuation", MtProperty::TYPE_F32, &uGas::getLightAttenuation,
                                      &uGas::setLightAttenuation));
        list->FUN_002234b8(
            MtProperty(this, "ScatteringMin", MtProperty::TYPE_F32, &uGas::getScatteringMin, &uGas::setScatteringMin));
        list->FUN_002234b8(
            MtProperty(this, "ScatteringMax", MtProperty::TYPE_F32, &uGas::getScatteringMax, &uGas::setScatteringMax));
        list->FUN_002234b8(MtProperty(this, "ScatteringAttenuation", MtProperty::TYPE_F32,
                                      &uGas::getScatteringAttenuation, &uGas::setScatteringAttenuation));
        list->FUN_002234b8(MtProperty(this, "ScatteringDepth", MtProperty::TYPE_F32, &uGas::getScatteringDepth,
                                      &uGas::setScatteringDepth));
        list->FUN_002234b8(
            MtProperty(this, "mAttenuation", MtProperty::TYPE_F32, &uGas::getAttenuation, &uGas::setAttenuation));
    }
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END, MtProperty::ATTR_GROUP));
}
#endif

void uGas::setAttenuation(f32 attenuation) {
    unk60 = true;
    mAttenuation = attenuation;
}

void uGas::FUN_00477bf4(const MtHermiteCurve& curve) {
    mCurve = curve;
    unk58 = true;
}

void uGas::setDistanceType(u32 type) {
    mDistanceType = type;
    unk58 = true;
}

void uGas::FUN_00477c40() {
    unk1A4 ^= 1;
    Unk006ab59c& info = unk14C[unk1A4];
    info.unk00_0 = 7;
    info.unk00_3 = mDensitySrc;
    info.unk00_16 = mZFlip != 0;
    info.unk04[0] = getLightColor().c.r;
    info.unk04[1] = getLightColor().c.g;
    info.unk04[2] = getLightColor().c.b;
    info.unk08 = toFloat16(mAttenuation);
    info.unk0C = toFloat16(mAccumulationMax);
    info.unk10[0] = static_cast<u32>(unk78.x * 255.0f + 0.5f);
    info.unk10[1] = static_cast<u32>(unk78.y * 255.0f + 0.5f);
    info.unk10[2] = static_cast<u32>(unk78.z * 255.0f + 0.5f);
    info.unk14[0] = static_cast<u32>(unk88.x * 255.0f + 0.5f);
    info.unk14[1] = static_cast<u32>(unk88.y * 255.0f + 0.5f);
    info.unk14[2] = static_cast<u32>(unk88.z * 255.0f + 0.5f);
    info.unk18_0 = static_cast<u32>(unk88.w * 255.0f + 0.5f);
    info.unk18_8 = mColorLUT;
    info.unk1C = unk5C;
    info.unk20[0] = unkA4[0];
    info.unk20[1] = unkA4[1];
    info.unk20[2] = unkA4[2];
    unk60 = false;
}

void uGas::FUN_00477ef0(u32 source) {
    unk60 = true;
    mDensitySrc = source;
}

void uGas::setScatteringMax(f32 value) {
    unk88.y = value;
    unk60 = true;
}

void uGas::setScatteringMin(f32 value) {
    unk88.x = value;
    unk60 = true;
}

void uGas::setAccumulationMax(f32 value) {
    unk60 = true;
    mAccumulationMax = value;
}

void uGas::setExponentDensity(f32 density) {
    mExponentDensity = density;
    unk58 = true;
}

void uGas::setScatteringDepth(f32 depth) {
    unk88.w = depth;
    unk60 = true;
}

void uGas::setLightAttenuation(f32 attenuation) {
    unk78.z = attenuation;
    unk60 = true;
}

void uGas::setScatteringAttenuation(f32 attenuation) {
    unk88.z = attenuation;
    unk60 = true;
}

void uGas::setEnd(f32 end) {
    mEnd = end;
    unk58 = true;
}

void uGas::setStart(f32 start) {
    mStart = start;
    unk58 = true;
}

// The original loads the camera system's pointer before the viewport number; seven words differ.
#ifdef NON_MATCHING
void uGas::vf24() {
    uCamera* camera = DAT_008be7a8->getViewport(mViewportNo & 0xff).mpCamera;
    bool dirty = false;
    if (camera) {
        MtMatrix proj = camera->vf44();
        if (unkB0 != proj) {
            unkB0 = proj;
            unk58 = true;
        }
    }
    if (unk58) {
        FUN_00478464(camera);
        dirty = true;
    }
    if (unkA0) {
        FUN_00476a48();
        dirty = true;
    }
    if (dirty || unk60) {
        FUN_00477c40();
    }
    if (unk1A8) {
        nDraw::releaseDrawResource(unk1AC);
        nDraw::releaseDrawResource(unk1B0);
        nDraw::RasterizerState::Desc desc = sGasRasterizerDesc;
        desc.unk00_24 = 2;
        desc.unk10 = 1;
        desc.unk20 = mDeltaZ;
        unk1AC = new (16) nDraw::RasterizerState(desc);
        desc.unk00_24 = 0;
        unk1B0 = new (16) nDraw::RasterizerState(desc);
        unk1A8 = false;
    }
}
#endif

void uGas::setDeltaZ(f32 delta) {
    unk1A8 = true;
    mDeltaZ = delta;
}
