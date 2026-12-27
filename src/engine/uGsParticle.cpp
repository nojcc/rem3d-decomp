#include "engine/sLtGpuParticle.h"
#include "engine/sMain.h"
#include "engine/uGsParticle.h"

MT_NEW_INSTANCE(uGsParticle)

inline uGsParticle::uGsParticle() : unk30(0), mDrawPass(6), mpTexture(0), mpProcTex(0), unk40(DAT_008be760) {
    mDrawMode = 1;
    unk30 = sLtGpuParticle::getInstance()->FUN_002352b4(0);
    unk30->FUN_002348a4();
}

uGsParticle::~uGsParticle() {
    sLtGpuParticle::getInstance()->FUN_00233620(unk30);
    if (mpTexture) {
        mpTexture->FUN_00697960();
        mpTexture = 0;
    }
    if (mpProcTex) {
        mpProcTex->FUN_00697960();
        mpProcTex = 0;
    }
}

void uGsParticle::FUN_00234884(u32 preset) {
    switch (preset) {
        case 1:
            unk30->FUN_00234a98();
            break;
        case 2:
            unk30->FUN_00234c8c();
            break;
        case 3:
            unk30->FUN_00234e70();
            break;
        default:
            unk30->FUN_002348a4();
            break;
    }
}

void uGsParticle::FUN_001d7f40(bool clip) {
    unk30->setClip(clip);
}

void uGsParticle::setTexture(cResource* texture) {
    if (mpTexture != texture) {
        if (mpTexture) {
            mpTexture->FUN_00697960();
            mpTexture = 0;
        }
        if (texture) {
            texture->FUN_00697924();
        }
        mpTexture = texture;
    }
}

void uGsParticle::FUN_001d7f9c(bool useColor) {
    unk30->setUseColor(useColor);
}

void uGsParticle::FUN_001d7fb8(u32 type) {
    MtVector4 prng;
    switch (type) {
        case 0:
            prng = MtVector4(17.0f, 37.0f, 16777215.0f, 1.0f / 16777215.0f);
            break;
        case 1:
            prng = MtVector4(147.0f, 17.0f, 256847.0f, 1.0f / 256847.0f);
            break;
    }
    unk30->setPrng(prng);
}

void uGsParticle::setPosition(const MtVector3& position) {
    unk30->setPosition(position);
}

void uGsParticle::setRotation(const MtVector3& rotation) {
    unk30->setRotation(rotation);
}

void uGsParticle::FUN_001d8088(bool textureRotation) {
    unk30->setTextureRotation(textureRotation);
}

void uGsParticle::setIntensity(u32 intensity) {
    unk40.mIntensity = intensity;
}

void uGsParticle::setBlendState(u32 blendState) {
    unk40.mBlendState = blendState;
}

void uGsParticle::FUN_001d9ddc(bool multiTexture) {
    unk30->setMultiTexture(multiTexture);
}

void uGsParticle::FUN_001d9df8(f32 maxSize) {
    unk30->setMaxSize(maxSize);
}

void uGsParticle::FUN_001d9e04(f32 minSize) {
    unk30->setMinSize(minSize);
}

void uGsParticle::FUN_001d9e10(u32 quantity) {
    unk30->setQuantity(quantity);
}

void uGsParticle::FUN_001d9e24(bool depthTest) {
    unk40.setDepthTest(depthTest);
}

void uGsParticle::FUN_001d9e3c(bool depthWrite) {
    unk40.setDepthWrite(depthWrite);
}

void uGsParticle::FUN_001d9e54(bool pointSampling) {
    unk40.setPointSampling(pointSampling);
}

void uGsParticle::FUN_001d9e6c(cResource* procTex) {
    if (mpProcTex != procTex) {
        if (mpProcTex) {
            mpProcTex->FUN_00697960();
            mpProcTex = 0;
        }
        if (procTex) {
            procTex->FUN_00697924();
        }
        mpProcTex = procTex;
    }
}

void uGsParticle::vf2C(void* context) {
    if (mpProcTex) {
        unk30->vf04(context, mpProcTex, Unk0023543c());
    } else {
        unk30->vf00(context, mpTexture, Unk0023543c());
    }
    unk30->vf10(context, mDrawPass, 0, &unk40, DAT_0083997c);
}

void uGsParticle::vf20() {
    unk30->vf28(sMain::getInstance()->mDeltaTime);
}

void uGsParticle::setPRNG(const MtVector3& prng) {
    unk30->setPrng(prng.x, prng.y, prng.z);
}

void uGsParticle::setScale(const MtVector3& scale) {
    unk30->setScale(scale);
}

cResource* uGsParticle::getTexture() const {
    return mpTexture;
}

MtVector3 uGsParticle::getPosition() const {
    return unk30->getPosition();
}

MtVector3 uGsParticle::getRotation() const {
    return unk30->getRotation();
}

bool uGsParticle::FUN_006bed14() const {
    return unk40.isDepthTest();
}

f32 uGsParticle::getDeltaTime() const {
    return unk30->getDeltaTime();
}

MtVector3 uGsParticle::FUN_006bed30() const {
    return unk30->getDistanceAttenuation();
}

u32 uGsParticle::getIntensity() const {
    return unk40.mIntensity;
}

bool uGsParticle::FUN_006bed6c() const {
    return unk40.isDepthWrite();
}

void uGsParticle::setDeltaTime(f32 deltaTime) const {
    unk30->setDeltaTime(deltaTime);
}

void uGsParticle::FUN_006bed9c(const MtVector3& attenuation) const {
    unk30->setDistanceAttenuation(attenuation);
}

u32 uGsParticle::getBlendState() const {
    return unk40.mBlendState;
}

bool uGsParticle::FUN_006beddc() const {
    return unk30->isClip();
}

f32 uGsParticle::FUN_006bedf0() const {
    return unk30->getMaxSize();
}

f32 uGsParticle::FUN_006bedfc() const {
    return unk30->getMinSize();
}

u32 uGsParticle::FUN_006bee08() const {
    return unk30->getQuantity();
}

bool uGsParticle::FUN_006bee1c() const {
    return unk30->isUseColor();
}

bool uGsParticle::FUN_006bee30() const {
    return unk30->isTextureRotation();
}

bool uGsParticle::FUN_006bee44() const {
    return unk40.isPointSampling();
}

f32 uGsParticle::FUN_006bee54() const {
    return unk30->getSimulationTime();
}

bool uGsParticle::FUN_006bee60() const {
    return unk30->isMultiTexture();
}

void uGsParticle::FUN_006bee70(f32 simulationTime) const {
    unk30->setSimulationTime(simulationTime);
}

cResource* uGsParticle::FUN_006bee7c() const {
    return mpProcTex;
}

MtVector3 uGsParticle::getPRNG() const {
    MtVector4 prng = unk30->getPrng();
    return MtVector3(prng.x, prng.y, prng.z);
}

f32 uGsParticle::getSeed() const {
    return unk30->getSeed();
}

void uGsParticle::setSeed(f32 seed) const {
    unk30->setSeed(seed);
}

MtVector3 uGsParticle::getScale() const {
    return unk30->getScale();
}

f32 uGsParticle::getSpeed() const {
    return unk30->getSpeed();
}

void uGsParticle::setSpeed(f32 speed) const {
    unk30->setSpeed(speed);
}

template <u32 N> f32 uGsParticle::FUN_007fbdb4() const {
    return unk30->mNode[N].z;
}

template <u32 N> void uGsParticle::FUN_007b0ecc(f32 scale) {
    MtVector4 node = unk30->getNode(N);
    node.z = scale;
    unk30->setNode(N, node);
}

template <u32 N> MtVector3 uGsParticle::FUN_007fbde4() const {
    MtVector4 v = unk30->mBoundingBox[N];
    return MtVector3(v.x, v.y, v.z);
}

template <u32 N> void uGsParticle::FUN_007fbea4(const MtVector3& value) const {
    unk30->setBoundingBox(N, MtVector4(value.x, value.y, value.z, 1.0f));
}

template <u32 N> MtVector3 uGsParticle::FUN_007fbf64() const {
    MtVector4 v = unk30->mCenter[N];
    return MtVector3(v.x, v.y, v.z);
}

template <u32 N> void uGsParticle::FUN_007b0f8c(const MtVector3& value) {
    unk30->setCenter(N, MtVector4(value.x, value.y, value.z, 1.0f));
}

template <u32 N> f32 uGsParticle::FUN_007fc024() const {
    return unk30->mNode[N].x;
}

template <u32 N> void uGsParticle::FUN_007b104c(f32 size) {
    MtVector4 node = unk30->getNode(N);
    node.x = size < 1.0f ? 1.0f : size;
    unk30->setNode(N, node);
}

template <u32 N> f32 uGsParticle::FUN_007fc054() const {
    return unk30->mNode[N].w;
}

template <u32 N> void uGsParticle::FUN_007b114c(f32 alpha) {
    MtVector4 node = unk30->getNode(N);
    if (alpha > 1.0f) {
        alpha = 1.0f;
    }
    if (alpha < 0.0f) {
        alpha = 0.0f;
    }
    node.w = alpha;
    unk30->setNode(N, node);
}

template <u32 N> f32 uGsParticle::FUN_007fc084() const {
    return unk30->mNode[N].y * (180.0f / 3.14159265f);
}

template <u32 N> void uGsParticle::FUN_007b129c(f32 angle) {
    MtVector4 node = unk30->getNode(N);
    angle -= floorf(angle * (1.0f / 360.0f)) * 360.0f;
    node.y = angle * (1.0f / 180.0f) * 3.14159265f;
    unk30->setNode(N, node);
}

template <u32 N> MtColor uGsParticle::FUN_007fc0e4() const {
    return unk30->getColor(N).FUN_0071b398();
}

template <u32 N> void uGsParticle::FUN_007b147c(const MtColor& color) {
    unk30->setColor(N, MtColorF((color.rgba & 0xff) * (1.0f / 255.0f), ((color.rgba >> 8) & 0xff) * (1.0f / 255.0f),
                                ((color.rgba >> 16) & 0xff) * (1.0f / 255.0f), (color.rgba >> 24) * (1.0f / 255.0f)));
}

// One of each node accessor for each of the four nodes. vf10, below, is what uses them, and it is not built yet, so
// they are instantiated here.
#define INSTANTIATE_NODE(N)                                             \
    template f32 uGsParticle::FUN_007fbdb4<N>() const;                  \
    template void uGsParticle::FUN_007b0ecc<N>(f32);                    \
    template MtVector3 uGsParticle::FUN_007fbde4<N>() const;            \
    template void uGsParticle::FUN_007fbea4<N>(const MtVector3&) const; \
    template MtVector3 uGsParticle::FUN_007fbf64<N>() const;            \
    template void uGsParticle::FUN_007b0f8c<N>(const MtVector3&);       \
    template f32 uGsParticle::FUN_007fc024<N>() const;                  \
    template void uGsParticle::FUN_007b104c<N>(f32);                    \
    template f32 uGsParticle::FUN_007fc054<N>() const;                  \
    template void uGsParticle::FUN_007b114c<N>(f32);                    \
    template f32 uGsParticle::FUN_007fc084<N>() const;                  \
    template void uGsParticle::FUN_007b129c<N>(f32);                    \
    template MtColor uGsParticle::FUN_007fc0e4<N>() const;              \
    template void uGsParticle::FUN_007b147c<N>(const MtColor&);

INSTANTIATE_NODE(0)
INSTANTIATE_NODE(1)
INSTANTIATE_NODE(2)
INSTANTIATE_NODE(3)

// 001d80e4. Differs in two events that pass a number, the third preset and the first type, where the compiler picks
// other registers; the preset's code is two instructions longer for it. The braces are needed: the original builds
// the properties inside them in another place on the stack than those outside.
#ifdef NON_MATCHING
void uGsParticle::vf10(MtPropertyList* list) {
    cUnit::vf10(list);
    list->FUN_002234b8(MtProperty(this, "mDrawPass", &mDrawPass));
    list->FUN_002234b8(MtProperty(this, "Transform", MtProperty::TYPE_GROUP, 4));
    {
        list->FUN_002234b8(MtProperty(this, "Position", MtProperty::TYPE_VECTOR3, &uGsParticle::getPosition,
                                      &uGsParticle::setPosition));
        list->FUN_002234b8(MtProperty(this, "Rotation", MtProperty::TYPE_VECTOR3, &uGsParticle::getRotation,
                                      &uGsParticle::setRotation));
        list->FUN_002234b8(
            MtProperty(this, "Scale", MtProperty::TYPE_VECTOR3, &uGsParticle::getScale, &uGsParticle::setScale));
    }
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_SEPARATOR));
    list->FUN_002234b8(MtProperty(this, "Material", MtProperty::TYPE_GROUP, 4));
    {
        list->FUN_002234b8(
            MtProperty(this, "Clip", MtProperty::TYPE_BOOL, &uGsParticle::FUN_006beddc, &uGsParticle::FUN_001d7f40));
        list->FUN_002234b8(MtProperty(this, "Texture rotation", MtProperty::TYPE_BOOL, &uGsParticle::FUN_006bee30,
                                      &uGsParticle::FUN_001d8088));
        list->FUN_002234b8(MtProperty(this, "Use color", MtProperty::TYPE_BOOL, &uGsParticle::FUN_006bee1c,
                                      &uGsParticle::FUN_001d7f9c));
        list->FUN_002234b8(MtProperty(this, "Multi-texture", MtProperty::TYPE_BOOL, &uGsParticle::FUN_006bee60,
                                      &uGsParticle::FUN_001d9ddc));
        list->FUN_002234b8(MtProperty(this, "Blend state", MtProperty::TYPE_U32, &uGsParticle::getBlendState,
                                      &uGsParticle::setBlendState));
        list->FUN_002234b8(MtProperty(this, "Intensity", MtProperty::TYPE_U32, &uGsParticle::getIntensity,
                                      &uGsParticle::setIntensity));
        list->FUN_002234b8(MtProperty(this, "Texture", "resource",
                                      static_cast<MtProperty::GetResource>(&uGsParticle::getTexture),
                                      static_cast<MtProperty::SetResource>(&uGsParticle::setTexture)));
        list->FUN_002234b8(MtProperty(this, "Proc. Tex", "resource",
                                      static_cast<MtProperty::GetResource>(&uGsParticle::FUN_006bee7c),
                                      static_cast<MtProperty::SetResource>(&uGsParticle::FUN_001d9e6c)));
        list->FUN_002234b8(MtProperty(this, "Point sampling", MtProperty::TYPE_BOOL, &uGsParticle::FUN_006bee44,
                                      &uGsParticle::FUN_001d9e54));
        list->FUN_002234b8(MtProperty(this, "Depth test", MtProperty::TYPE_BOOL, &uGsParticle::FUN_006bed14,
                                      &uGsParticle::FUN_001d9e24));
        list->FUN_002234b8(MtProperty(this, "Depth write", MtProperty::TYPE_BOOL, &uGsParticle::FUN_006bed6c,
                                      &uGsParticle::FUN_001d9e3c));
    }
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "Preset", MtProperty::TYPE_GROUP));
    {
        list->FUN_002234b8(
            MtProperty(this, "Basic", static_cast<MtProperty::Event32>(&uGsParticle::FUN_00234884), 0, 0));
        list->FUN_002234b8(
            MtProperty(this, "Falling flocon", static_cast<MtProperty::Event32>(&uGsParticle::FUN_00234884), 0, 1));
        list->FUN_002234b8(
            MtProperty(this, "Explosion-1", static_cast<MtProperty::Event32>(&uGsParticle::FUN_00234884), 0, 2));
        list->FUN_002234b8(
            MtProperty(this, "Explosion-2", static_cast<MtProperty::Event32>(&uGsParticle::FUN_00234884), 0, 3));
    }
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "Particle", MtProperty::TYPE_GROUP, 4));
    {
        list->FUN_002234b8(
            MtProperty(this, "Quantity", MtProperty::TYPE_U32, &uGsParticle::FUN_006bee08, &uGsParticle::FUN_001d9e10));
        list->FUN_002234b8(
            MtProperty(this, "Speed", MtProperty::TYPE_F32, &uGsParticle::getSpeed, &uGsParticle::setSpeed));
        list->FUN_002234b8(MtProperty(this, "Simulation time", MtProperty::TYPE_F32, &uGsParticle::FUN_006bee54,
                                      &uGsParticle::FUN_006bee70));
        list->FUN_002234b8(MtProperty(this, "Delta time", MtProperty::TYPE_F32, &uGsParticle::getDeltaTime,
                                      &uGsParticle::setDeltaTime));
        list->FUN_002234b8(MtProperty(this, "Distance attenuation", MtProperty::TYPE_VECTOR3,
                                      &uGsParticle::FUN_006bed30, &uGsParticle::FUN_006bed9c));
    }
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_SEPARATOR));
    list->FUN_002234b8(MtProperty(this, "Size", MtProperty::TYPE_GROUP, 4));
    {
        list->FUN_002234b8(MtProperty(this, "Min. Size", MtProperty::TYPE_F32, &uGsParticle::FUN_006bedfc,
                                      &uGsParticle::FUN_001d9e04));
        list->FUN_002234b8(MtProperty(this, "Max. Size", MtProperty::TYPE_F32, &uGsParticle::FUN_006bedf0,
                                      &uGsParticle::FUN_001d9df8));
    }
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "Node-0", MtProperty::TYPE_GROUP, 4));
    {
        list->FUN_002234b8(MtProperty(this, "Center-0", MtProperty::TYPE_VECTOR3, &uGsParticle::FUN_007fbf64<0>,
                                      &uGsParticle::FUN_007b0f8c<0>));
        list->FUN_002234b8(MtProperty(this, "Bounding box-0", MtProperty::TYPE_VECTOR3, &uGsParticle::FUN_007fbde4<0>,
                                      &uGsParticle::FUN_007fbea4<0>));
        list->FUN_002234b8(MtProperty(this, "Color-0", MtProperty::TYPE_COLOR, &uGsParticle::FUN_007fc0e4<0>,
                                      &uGsParticle::FUN_007b147c<0>));
        list->FUN_002234b8(MtProperty(this, "Size-0", MtProperty::TYPE_F32, &uGsParticle::FUN_007fc024<0>,
                                      &uGsParticle::FUN_007b104c<0>));
        list->FUN_002234b8(MtProperty(this, "Angle-0", MtProperty::TYPE_F32, &uGsParticle::FUN_007fc084<0>,
                                      &uGsParticle::FUN_007b129c<0>));
        list->FUN_002234b8(MtProperty(this, "Scale-0", MtProperty::TYPE_F32, &uGsParticle::FUN_007fbdb4<0>,
                                      &uGsParticle::FUN_007b0ecc<0>));
        list->FUN_002234b8(MtProperty(this, "Alpha-0", MtProperty::TYPE_F32, &uGsParticle::FUN_007fc054<0>,
                                      &uGsParticle::FUN_007b114c<0>));
    }
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "Node-1", MtProperty::TYPE_GROUP, 4));
    {
        list->FUN_002234b8(MtProperty(this, "Center-1", MtProperty::TYPE_VECTOR3, &uGsParticle::FUN_007fbf64<1>,
                                      &uGsParticle::FUN_007b0f8c<1>));
        list->FUN_002234b8(MtProperty(this, "Bounding box-1", MtProperty::TYPE_VECTOR3, &uGsParticle::FUN_007fbde4<1>,
                                      &uGsParticle::FUN_007fbea4<1>));
        list->FUN_002234b8(MtProperty(this, "Color-1", MtProperty::TYPE_COLOR, &uGsParticle::FUN_007fc0e4<1>,
                                      &uGsParticle::FUN_007b147c<1>));
        list->FUN_002234b8(MtProperty(this, "Size-1", MtProperty::TYPE_F32, &uGsParticle::FUN_007fc024<1>,
                                      &uGsParticle::FUN_007b104c<1>));
        list->FUN_002234b8(MtProperty(this, "Angle-1", MtProperty::TYPE_F32, &uGsParticle::FUN_007fc084<1>,
                                      &uGsParticle::FUN_007b129c<1>));
        list->FUN_002234b8(MtProperty(this, "Scale-1", MtProperty::TYPE_F32, &uGsParticle::FUN_007fbdb4<1>,
                                      &uGsParticle::FUN_007b0ecc<1>));
        list->FUN_002234b8(MtProperty(this, "Alpha-1", MtProperty::TYPE_F32, &uGsParticle::FUN_007fc054<1>,
                                      &uGsParticle::FUN_007b114c<1>));
    }
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "Node-2", MtProperty::TYPE_GROUP, 4));
    {
        list->FUN_002234b8(MtProperty(this, "Center-2", MtProperty::TYPE_VECTOR3, &uGsParticle::FUN_007fbf64<2>,
                                      &uGsParticle::FUN_007b0f8c<2>));
        list->FUN_002234b8(MtProperty(this, "Bounding box-2", MtProperty::TYPE_VECTOR3, &uGsParticle::FUN_007fbde4<2>,
                                      &uGsParticle::FUN_007fbea4<2>));
        list->FUN_002234b8(MtProperty(this, "Color-2", MtProperty::TYPE_COLOR, &uGsParticle::FUN_007fc0e4<2>,
                                      &uGsParticle::FUN_007b147c<2>));
        list->FUN_002234b8(MtProperty(this, "Size-2", MtProperty::TYPE_F32, &uGsParticle::FUN_007fc024<2>,
                                      &uGsParticle::FUN_007b104c<2>));
        list->FUN_002234b8(MtProperty(this, "Angle-2", MtProperty::TYPE_F32, &uGsParticle::FUN_007fc084<2>,
                                      &uGsParticle::FUN_007b129c<2>));
        list->FUN_002234b8(MtProperty(this, "Scale-2", MtProperty::TYPE_F32, &uGsParticle::FUN_007fbdb4<2>,
                                      &uGsParticle::FUN_007b0ecc<2>));
        list->FUN_002234b8(MtProperty(this, "Alpha-2", MtProperty::TYPE_F32, &uGsParticle::FUN_007fc054<2>,
                                      &uGsParticle::FUN_007b114c<2>));
    }
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "Node-3", MtProperty::TYPE_GROUP, 4));
    {
        list->FUN_002234b8(MtProperty(this, "Center-3", MtProperty::TYPE_VECTOR3, &uGsParticle::FUN_007fbf64<3>,
                                      &uGsParticle::FUN_007b0f8c<3>));
        list->FUN_002234b8(MtProperty(this, "Bounding box-3", MtProperty::TYPE_VECTOR3, &uGsParticle::FUN_007fbde4<3>,
                                      &uGsParticle::FUN_007fbea4<3>));
        list->FUN_002234b8(MtProperty(this, "Color-3", MtProperty::TYPE_COLOR, &uGsParticle::FUN_007fc0e4<3>,
                                      &uGsParticle::FUN_007b147c<3>));
        list->FUN_002234b8(MtProperty(this, "Size-3", MtProperty::TYPE_F32, &uGsParticle::FUN_007fc024<3>,
                                      &uGsParticle::FUN_007b104c<3>));
        list->FUN_002234b8(MtProperty(this, "Angle-3", MtProperty::TYPE_F32, &uGsParticle::FUN_007fc084<3>,
                                      &uGsParticle::FUN_007b129c<3>));
        list->FUN_002234b8(MtProperty(this, "Scale-3", MtProperty::TYPE_F32, &uGsParticle::FUN_007fbdb4<3>,
                                      &uGsParticle::FUN_007b0ecc<3>));
        list->FUN_002234b8(MtProperty(this, "Alpha-3", MtProperty::TYPE_F32, &uGsParticle::FUN_007fc054<3>,
                                      &uGsParticle::FUN_007b114c<3>));
    }
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "Pseudo random number generator", MtProperty::TYPE_GROUP));
    {
        list->FUN_002234b8(
            MtProperty(this, "PRNG", MtProperty::TYPE_VECTOR3, &uGsParticle::getPRNG, &uGsParticle::setPRNG));
        list->FUN_002234b8(
            MtProperty(this, "Seed", MtProperty::TYPE_F32, &uGsParticle::getSeed, &uGsParticle::setSeed));
        list->FUN_002234b8(
            MtProperty(this, "Type-1", static_cast<MtProperty::Event32>(&uGsParticle::FUN_001d7fb8), 0, 0));
        list->FUN_002234b8(
            MtProperty(this, "Type-2", static_cast<MtProperty::Event32>(&uGsParticle::FUN_001d7fb8), 0, 1));
    }
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
}
#endif
