#include "engine/uSimpleEffect.h"

#include "engine/MtPropertyList.h"
#include "engine/cPrim.h"
#include "engine/cDraw.h"
#include "engine/rEffectAnim.h"
#include "engine/rVertices.h"
#include "engine/sEffect.h"

struct rVertices::Vertex {
    MtFloat3 unk00; // where a particle is put
    u32 unk0C;
};

MT_NEW_INSTANCE(uSimpleEffect)

uSimpleEffect::~uSimpleEffect() {
    deleteParticles();
    releaseResource(mpVertices);
}

void uSimpleEffect::vf68() {
}

void uSimpleEffect::vf74() {
}

u32 uSimpleEffect::getListNo() const {
    return mListNo;
}

bool uSimpleEffect::getOfsInvalidMode() const {
    return mOfsInvalidMode;
}

void uSimpleEffect::setOfsInvalidMode(bool mode) {
    if (mode) {
        mOfsInvalidMode = 1;
    } else {
        mOfsInvalidMode = 0;
    }
}

rVertices* uSimpleEffect::getVertices() {
    return mpVertices;
}

#ifdef NON_MATCHING
// Not matching: the compiler here puts the whole of FUN_0021a97c in the loop, where the original calls it.
void uSimpleEffect::setVertices(rVertices* vertices) {
    deleteParticles();
    setResource(mpVertices, vertices);
    if (mpVertices) {
        for (u32 i = 0, num = mpVertices->mVertexNum; i < num; i++) {
            const MtFloat3& point = mpVertices->mpVertex[i].unk00;
            MtVector3 pos(point.x, point.y, point.z);
            Particle* particle = FUN_0021a97c();
            if (!particle) {
                return;
            }
            particle->mPos = pos;
            if (particle->mNo == 0xffffffff) {
                return;
            }
        }
        if (!mpEffectList) {
            unk1C4_28 = 1;
        }
    }
}
#endif

#ifdef NON_MATCHING
// Not matching: the load from the table of offsets has its two registers the other way round (1 word).
bool uSimpleEffect::FUN_00219548() {
    vf78();
    u32 num = mpEffectList->unk70_0;
    if (num != 0 && mListNo < num) {
        const rEffectList::Unk64& entry = mpEffectList->getEntries()[mListNo];
        reset();
        unk1C4_0 = entry.unk04_0;
        u32 type = unk1C4_0;
        if (type == 0 || type == 2 || type == 20) {
            unk1B0 = &mpEffectList->unk6C[mListNo];
            unk1B4 = mpEffectList->getUnk00(entry);
            unk1B8 = mpEffectList->getParticleParam(entry);
            unk1BC = mpEffectList->getUnk74(entry.unk00_0);
            FUN_00219ac0();
            unk118_24 = 1;
            return true;
        }
    }
    mFlag |= 0x4000000;
    return false;
}
#endif

#ifdef NON_MATCHING
// Not matching: the original stores unk30 from a copy of the frame (one instruction more), loads the flags for
// FUN_001d1788 later and keeps the unit, the particle and others in other registers.
void uSimpleEffect::FUN_00219678(Particle* particle) {
    particle->unk24_24 = 1;
    const rEffectList::ParticleParam* param = unk1B8;
    u32 value = DAT_008b6588[++unk1D8 & 0xfff];
    f32 frame = static_cast<u32>(param->unk54_16 ? param->unk54_0 + value % (param->unk54_16 + 1) : param->unk54_0);
    u32 flags = FUN_001d13cc(param->unk50_0, &unk1D8);
    rEffectAnim* anim = unk1B0->unk14;
    f32 step = unk1B8->unk58 * unk1C8;
    u32 value2 = DAT_008b6588[++unk1D8 & 0xfff];
    u32 no = unk1B8->unk50_24 ? unk1B8->unk50_16 + value2 % (unk1B8->unk50_24 + 1) : unk1B8->unk50_16;
    particle->unk28 = flags;
    particle->unk2A = no;
    if (!anim) {
        particle->unk2C = 1;
    } else {
        particle->unk2C = anim->getSequence(no)->unk04;
    }
    particle->unk2E = particle->unk2C - 1;
    particle->unk30 = frame;
    particle->unk34 = MtFmod(step, static_cast<u32>(particle->unk2C));
    particle->unk40 = frame;
    const cPrimTagList::Tag::Head& head = FUN_001d1788(unk1B8->unk00_24, flags, unk1CC);
    particle->unk38.set(head);
    particle->unk38.bits.mIntensity = unk1B8->unk18_12;
    particle->unk24_0 = 0x100;
    particle->unk44 = FUN_001d142c(unk1B8->unk48, unk1B8->unk40_0, &unk1D8);
    particle->unk48 = particle->unk44.rgba >> 24;
    particle->unk4C = 1.0f;
    particle->unk24_25 = 0;
    if (mFlag & 0x100) {
        particle->unk24_16 = 0;
    } else {
        const rEffectList::ParticleParam* life = unk1B8;
        if (life->unk14_24) {
            u32 value3 = DAT_008b6588[++unk1D8 & 0xfff];
            particle->unk24_16 = life->unk14_16 + value3 % life->unk14_24;
        } else {
            particle->unk24_16 = life->unk14_16;
        }
    }
    switch (unk1C4_0) {
        case 0: {
            const rEffectList::ParticleParam0* param0 = static_cast<const rEffectList::ParticleParam0*>(unk1B8);
            particle->unk50[2] = random(param0->unk170);
            particle->unk60 = random(param0->unk28);
            particle->unk64 = random(param0->unk180);
            break;
        }
        case 2:
            FUN_0021bae4(particle);
            break;
        case 20:
            FUN_0021d400(particle);
            break;
    }
}
#endif

#ifdef NON_MATCHING
// Not matching: where an animation that does not repeat stops, the original also tests bit 3 of the flags and does
// nothing with the result.
void uSimpleEffect::vf84(Particle* particle) {
    particle->unk34 = MtFmod(unk1B8->unk58 * unk1C8, static_cast<u32>(particle->unk2C));
    if (particle->unk28 & 1) {
        if (particle->unk28 & 4) {
            particle->unk30 -= particle->unk34;
            if (particle->unk30 < 0.0f) {
                if (particle->unk28 & 2) {
                    particle->unk30 += static_cast<u32>(particle->unk2C);
                } else {
                    particle->unk30 = 0.0f;
                }
            }
        } else {
            particle->unk30 += particle->unk34;
            if (particle->unk30 >= static_cast<u32>(particle->unk2C)) {
                if (particle->unk28 & 2) {
                    particle->unk30 -= static_cast<u32>(particle->unk2C);
                } else {
                    particle->unk30 = static_cast<u32>(particle->unk2E) + 0.999999f;
                }
            }
        }
    }
    particle->unk40 = particle->unk30;
    if (particle->unk24_25) {
        particle->unk44.c.a = static_cast<u32>(particle->unk48 * particle->unk4C);
        particle->unk24_25 = 0;
    }
}
#endif

void uSimpleEffect::FUN_00219ac0() {
    s32 seed;
    if (unk1B4->unk0C_24 < 2) {
        seed = unk1B4->unk10[0];
    } else {
        u32 index = sEffect::mpInstance->getRandom(mFlag);
        seed = unk1B4->unk10[index % unk1B4->unk0C_24];
    }
    if (seed < 0) {
        seed = sEffect::mpInstance->getRandom(mFlag) & 0xfff;
    }
    unk1D8 = seed;
    unk1C2 = seed;
    switch (unk1C4_0) {
        case 0:
            if (unk1B8->unk04 & 0x10000) {
                unk1C4_16 = 1;
            } else {
                unk1C4_16 = 0;
            }
            break;
        case 2:
            if (!(static_cast<const rEffectList::ParticleParam2*>(unk1B8)->unk1A0 & 0xf00000)) {
                unk1C4_16 = 2;
            } else {
                unk1C4_16 = 3;
            }
            break;
        case 20:
            if (unk1B8->unk04 & 0x10000) {
                unk1C4_16 = 5;
            } else {
                unk1C4_16 = 4;
            }
            break;
        default:
            unk1C4_16 = 0;
            break;
    }
    if (unk1B8->unk00_16) {
        const rEffectList::DistanceFade* fade = unk1B8->getDistanceFade();
        if (fade && (fade->mFlags & 0x2000)) {
            unk1C4_16 += 6;
        }
    }
    switch (unk1B8->unk00_8) {
        case 0:
            unk1C4_8 = 6;
            break;
        case 1:
            unk1C4_8 = 10;
            break;
        case 2:
            unk1C4_8 = 8;
            break;
        case 3:
            unk1C4_8 = 4;
            break;
        default:
            unk1C4_8 = 6;
            break;
    }
    unk1CC = 0;
    unk1D4 = 0;
    if (!(mFlag & 0x80)) {
        unk1D4 = unk1B8->unk08;
        if (unk1D4) {
            unk1CC = 0x80;
        }
        if (unk1B0->unk10) {
            unk1CC |= 0x10000;
        }
    }
    unk1CC |= FUN_006be484(unk1B8);
    mDrawMode |= unk1B8->unk00_0;
}

void uSimpleEffect::setEffectList(rEffectList* list) {
    reset();
    uBaseEffect::setEffectList(list);
    if (mpEffectList) {
        FUN_00219548();
    }
    if (mParticleNum) {
        unk1C4_28 = 1;
    }
}

void uSimpleEffect::vf10(MtPropertyList* list) {
    cUnit::vf10(list);
    list->FUN_002234b8(MtProperty(this, "Coord", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mPos", &mPos, MtProperty::ATTR_200 | MtProperty::ATTR_400));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END, 0));
    list->FUN_002234b8(MtProperty(this, "Mode", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "SleepMode", MtProperty::TYPE_BOOL, &uSimpleEffect::getSleepMode,
                                  &uSimpleEffect::setSleepMode));
    list->FUN_002234b8(MtProperty(this, "SchedulerMode", MtProperty::TYPE_BOOL, &uSimpleEffect::getSchedulerMode,
                                  &uSimpleEffect::setSchedulerMode));
    list->FUN_002234b8(MtProperty(this, "EventMode", MtProperty::TYPE_BOOL, &uSimpleEffect::getEventMode,
                                  &uSimpleEffect::setEventMode));
    list->FUN_002234b8(MtProperty(this, "TimerControlMode", MtProperty::TYPE_BOOL, &uSimpleEffect::getTimerControlMode,
                                  &uSimpleEffect::setTimerControlMode));
    list->FUN_002234b8(MtProperty(this, "TextureOmitMode", MtProperty::TYPE_BOOL, &uSimpleEffect::getTextureOmitMode,
                                  &uSimpleEffect::setTextureOmitMode));
    list->FUN_002234b8(MtProperty(this, "VBInvalidMode", MtProperty::TYPE_BOOL, &uSimpleEffect::getVBInvalidMode,
                                  &uSimpleEffect::setVBInvalidMode));
    list->FUN_002234b8(MtProperty(this, "NoFogMode", MtProperty::TYPE_BOOL, &uSimpleEffect::getNoFogMode,
                                  &uSimpleEffect::setNoFogMode));
    list->FUN_002234b8(MtProperty(this, "OfsInvalidMode", MtProperty::TYPE_BOOL, &uSimpleEffect::getOfsInvalidMode,
                                  &uSimpleEffect::setOfsInvalidMode));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END, 0));
    list->FUN_002234b8(MtProperty(this, "Flag", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END, 0));
    list->FUN_002234b8(MtProperty(this, "VFR", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mDeltaTimeCoef", MtProperty::TYPE_F32, &uSimpleEffect::getDeltaTimeCoef,
                                  &uSimpleEffect::setDeltaTimeCoef));
    list->FUN_002234b8(MtProperty(this, "mDeltaTimeRate", &mDeltaTimeRate, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mTimeInterpolationRate", &mTimeInterpolationRate, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mBaseFps", &mBaseFps, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END, 0));
    list->FUN_002234b8(MtProperty(this, "Control", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(
        MtProperty(this, "mTimer", MtProperty::TYPE_U32, &uSimpleEffect::getTimer, &uSimpleEffect::setTimer));
    list->FUN_002234b8(MtProperty(this, "mLoopFrame", MtProperty::TYPE_U32, &uSimpleEffect::getLoopFrame,
                                  &uSimpleEffect::setLoopFrame));
    list->FUN_002234b8(
        MtProperty(this, "mKillNo", MtProperty::TYPE_U32, &uSimpleEffect::getKillNo, &uSimpleEffect::setKillNo));
    list->FUN_002234b8(MtProperty(this, "mCullingGroup", MtProperty::TYPE_U32, &uSimpleEffect::getCullingGroup,
                                  &uSimpleEffect::setCullingGroup));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END, 0));
    list->FUN_002234b8(MtProperty(this, "Resource", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mpEffectList", "resource",
                                  reinterpret_cast<MtProperty::GetResource>(&uSimpleEffect::getEffectList),
                                  reinterpret_cast<MtProperty::SetResource>(&uSimpleEffect::setEffectList)));
    list->FUN_002234b8(
        MtProperty(this, "mListNo", MtProperty::TYPE_U32, &uSimpleEffect::getListNo, &uSimpleEffect::setListNo));
    list->FUN_002234b8(MtProperty(this, "mpVertices", "resource",
                                  reinterpret_cast<MtProperty::GetResource>(&uSimpleEffect::getVertices),
                                  reinterpret_cast<MtProperty::SetResource>(&uSimpleEffect::setVertices)));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END, 0));
    list->FUN_002234b8(MtProperty(this, "Particle", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mParticleNum", &mParticleNum, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mParticleCreateNum", &mParticleCreateNum, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mParticleBuffSize", &mParticleBuffSize, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END, 0));
}

#ifdef NON_MATCHING
// Not matching: the compiler here loads the address of DAT_008edab0 before it stores the vtable (11 words).
uSimpleEffect::Particle* uSimpleEffect::FUN_0021a97c() {
    Particle* particle = new Particle;
    if (particle) {
        if (mpParticle) {
            mpParticle->mpPrev = particle;
            particle->mpNext = mpParticle;
        }
        mpParticle = particle;
        particle->mpPrev = 0;
        particle->mNo = mParticleCreateNum;
        mParticleCreateNum++;
        mParticleNum++;
        mParticleBuffSize = mParticleNum * sizeof(Particle);
        if (unk118_24) {
            FUN_00219678(particle);
        }
    }
    return particle;
}
#endif

void uSimpleEffect::FUN_0021bae4(Particle* particle) {
    const rEffectList::ParticleParam2* param = static_cast<const rEffectList::ParticleParam2*>(unk1B8);
    random3(particle, param, 0);
    f32 size = random(param->unk28);
    particle->unk60 = random(param->unk1C0) * size;
    particle->unk64 = random(param->unk1C8) * size;
}

void uSimpleEffect::FUN_0021d400(Particle* particle) {
    const rEffectList::ParticleParam20* param = static_cast<const rEffectList::ParticleParam20*>(unk1B8);
    MtVector2 scale = param->unk1A0;
    particle->unk50[2] = random(param->unk170);
    f32 size = random(param->unk28);
    particle->unk60 = random(param->unk180) * size;
    particle->unk64 = random(param->unk190) * size;
    particle->unk50[0] = particle->unk60 * scale.x;
    particle->unk50[1] = particle->unk64 * scale.y;
}

void uSimpleEffect::vf20() {
    if (unk118_24) {
        if (mKillNo) {
            u32 no = mKillNo;
            if (sEffect::mpInstance->mKillNoMin <= no && no <= sEffect::mpInstance->mKillNoMax) {
                FUN_001d3424();
                return;
            }
        }
        if (unk1C4_28) {
            mParticleNum = 0;
            for (Particle* particle = mpParticle; particle; particle = particle->mpNext, mParticleNum++) {
                FUN_00219678(particle);
            }
            mParticleBuffSize = mParticleNum * sizeof(Particle);
            unk1C4_28 = 0;
        }
        if (!getSleepMode()) {
            vf7C();
            if (mFlag & 1) {
                mFlag &= ~1;
                unk110_0 = static_cast<u32>(mTimeInterpolationRate) + mLoopFrame - 1;
            } else {
                mTimeInterpolationRate += mDeltaTimeRate;
                unk110_0 = static_cast<u32>(mTimeInterpolationRate);
            }
            mTimeInterpolationRate = MtFmod(mTimeInterpolationRate, 1.0f);
            unk108 = static_cast<s32>(mTimeInterpolationRate * 256.0f);
            unk1C8 = getDeltaTime() * (mBaseFps / sEffect::mpInstance->FUN_0065f954()) * mDeltaTimeCoef;
            for (Particle* particle = mpParticle; particle; particle = particle->mpNext) {
                if (particle->isAlive()) {
                    vf84(particle);
                }
            }
            if (!(mFlag & 0x40)) {
                mTimer += unk110_0;
            }
        }
    }
}

void uSimpleEffect::setListNo(u32 no) {
    if (mListNo != no) {
        u32 max = 0;
        if (mpEffectList && mpEffectList->unk70_0) {
            max = mpEffectList->unk70_0 - 1;
        }
        if (no <= max) {
            mListNo = no;
        } else {
            mListNo = mListNo ? 0 : max;
        }
        if (mpEffectList) {
            FUN_00219548();
        }
        if (mParticleNum) {
            unk1C4_28 = 1;
        }
    }
}

bool uSimpleEffect::FUN_006c29c0(cDraw* context, const Particle* particle, const MtVector3& pos) const {
    if (!particle->isAlive() || !(particle->unk44.rgba & 0xff000000)) {
        return false;
    }
    if (mCullingGroup != 8) {
        const MtMatrix* view = context->FUN_0048f538();
        const MtVector4& eye = view->v[3];
        MtVector3 offset = pos - MtVector3(eye.x, eye.y, eye.z);
        if (offset.lengthSq() > sEffect::mpInstance->getCullDistSq(mCullingGroup)) {
            return false;
        }
    }
    return true;
}

#ifdef NON_MATCHING
// Not matching: the compiler here gives the loads of the two vectors other registers (10 words).
MtVector3 uSimpleEffect::FUN_006c2a68() const {
    return mOfsInvalidMode ? mPos : mPos + MtVector3(unk1BC->unk20.x, unk1BC->unk20.y, unk1BC->unk20.z);
}
#endif

#ifdef NON_MATCHING
// 0021bbd4. Differs: the original calls cPrimTagList::FUN_001f04cc and has cPrimBuffer::FUN_001ca3a0 in place, where
// this does the reverse. It also copies the rectangle of the frame as a whole, and adds up the position and the depth
// along the view in other registers.
void uSimpleEffect::FUN_0021bbd4(cDraw* context, cPrim* prim) {
    const rEffectAnim* anim = unk1B0->unk14;
    u32 param = unk1B8->unk0C;
    MtVector3 offset = FUN_006c2a68();
    MtVector3 pos;
    for (Particle* particle = mpParticle; particle; particle = particle->mpNext) {
        pos = particle->mPos + offset;
        if (!FUN_006c29c0(context, particle, pos)) {
            continue;
        }
        const rEffectAnim::Frame* frame = anim ? anim->getFrame(particle->unk2A, static_cast<u32>(particle->unk40)) : 0;
        prim->drawPointSprite(pos, particle->unk60, particle->unk64, frame->mRect,
                              static_cast<s16>(particle->unk50[2] * (32768.0f / MT_PI)), param, particle->unk44,
                              particle->unk38);
    }
}
#endif

#ifdef NON_MATCHING
// 0021cfb4. Differs: the original calls FUN_006c2a68 and FUN_006c29c0, which are put in place here while this is
// the only drawing function of the file, and has cPrimBuffer::FUN_001ca3a0 in place, where this calls it. The frame
// is looked up and the depth along the view is summed in other registers, and the tag sits elsewhere on the stack.
void uSimpleEffect::FUN_0021cfb4(cDraw* context, cPrim* prim) {
    const rEffectAnim* anim = unk1B0->unk14;
    u32 param = unk1B8->unk0C;
    MtVector3 offset = FUN_006c2a68();
    MtVector3 pos;
    for (Particle* particle = mpParticle; particle; particle = particle->mpNext) {
        pos = particle->mPos + offset;
        if (!FUN_006c29c0(context, particle, pos)) {
            continue;
        }
        const rEffectAnim::Frame* frame = anim ? anim->getFrame(particle->unk2A, static_cast<u32>(particle->unk40)) : 0;
        prim->drawSprite(pos, particle->unk60, particle->unk64, frame->mRect,
                         static_cast<s16>(particle->unk50[2] * (32768.0f / MT_PI)), param, particle->unk44,
                         particle->unk38);
    }
}
#endif

#ifdef NON_MATCHING
// 0021fae4. Differs as FUN_0021bbd4 does, and the values of the tilt are loaded in other registers.
void uSimpleEffect::FUN_0021fae4(cDraw* context, cPrim* prim) {
    const rEffectAnim* anim = unk1B0->unk14;
    u32 param = unk1B8->unk0C;
    MtVector3 offset = FUN_006c2a68();
    MtVector3 pos;
    for (Particle* particle = mpParticle; particle; particle = particle->mpNext) {
        pos = particle->mPos + offset;
        if (!FUN_006c29c0(context, particle, pos)) {
            continue;
        }
        const rEffectAnim::Frame* frame = anim ? anim->getFrame(particle->unk2A, static_cast<u32>(particle->unk40)) : 0;
        prim->drawTiltedSprite(pos, particle->unk50[0], particle->unk50[1], particle->unk60, particle->unk64,
                               frame->mRect, static_cast<s16>(particle->unk50[2] * (32768.0f / MT_PI)), param,
                               particle->unk44, particle->unk38);
    }
}
#endif

#ifdef NON_MATCHING
// 0021ff54. Differs as FUN_0021bbd4 does, and has Particle::FUN_002213cc in place while the drawing functions here are
// too few for it to be called.
void uSimpleEffect::FUN_0021ff54(cDraw* context, cPrim* prim) {
    const rEffectList::DistanceFade* fade = unk1B8->getDistanceFade();
    MtVector3 eye(context->FUN_0048f538()->v[3]);
    const rEffectAnim* anim = unk1B0->unk14;
    u32 param = unk1B8->unk0C;
    MtVector3 offset = FUN_006c2a68();
    MtVector3 pos;
    for (Particle* particle = mpParticle; particle; particle = particle->mpNext) {
        pos = particle->mPos + offset;
        if (!FUN_006c29c0(context, particle, pos)) {
            continue;
        }
        MtColor color = particle->FUN_002213cc(fade, (eye - pos).length());
        if (!(color.rgba & 0xff000000)) {
            continue;
        }
        const rEffectAnim::Frame* frame = anim ? anim->getFrame(particle->unk2A, static_cast<u32>(particle->unk40)) : 0;
        prim->drawSprite(pos, particle->unk60, particle->unk64, frame->mRect,
                         static_cast<s16>(particle->unk50[2] * (32768.0f / MT_PI)), param, color, particle->unk38);
    }
}
#endif

MtColor uSimpleEffect::Particle::FUN_002213cc(const rEffectList::DistanceFade* fade, f32 distance) {
    u32 flags = fade->mFlags;
    MtColor color = unk44;
    if (fade->mNearStart >= distance || fade->mFarEnd <= distance) {
        color.c.a = 0;
    } else if (fade->mNearEnd > distance) {
        if (flags & 0x4000) {
            color.c.a = 0;
        } else {
            color.c.a = static_cast<u8>((distance - fade->mNearStart) / (fade->mNearEnd - fade->mNearStart) *
                                        (color.rgba >> 24));
        }
    } else if (fade->mFarStart < distance) {
        if (flags & 0x8000) {
            color.c.a = 0;
        } else {
            color.c.a = static_cast<u8>((1.0f - (distance - fade->mFarStart) / (fade->mFarEnd - fade->mFarStart)) *
                                        (color.rgba >> 24));
        }
    }
    return color;
}
