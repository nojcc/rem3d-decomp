#include "engine/MtPropertyList.h"
#include "engine/MtSphere.h"
#include "engine/cGUIFontFilter.h"
#include "engine/sEffect.h"
#include "engine/sLtPrimitive.h"
#include "engine/sMain.h"
#include "engine/uEffect2D.h"

MT_NEW_INSTANCE(uEffect2D)

uEffect2D::MyDTI uEffect2D::DTI("uEffect2D", dtiOf<uCoord>(), sizeof(uEffect2D), 0, 0, 0, 0);

#ifdef NON_MATCHING
// 30 of 76 words differ: the same stores, with constants and pooled words loaded in another order.
uEffect2D::uEffect2D() {
    mDrawMode = 0;
    mFlags = 1;
    mBaseFps = sMain::getInstance()->mFps;
    mDeltaTimeCoef = 1.0f;
    unkF3 = 1;
    unkF2 = 6;
    mTimeInterpolationRate = 1.0f;
    mTimer = 0;
    unk110 = 0;
    mLoopFrame = 1;
    mLifeFrame = 0;
    mWaitFrame = 0;
    mGeneratorNum = 0;
    mGeneratorMoveNum = 0;
    mGeneratorBuffSize = 0;
    mpGenerator = 0;
    mpEffect2D = 0;
    mMaterialFlag = -1;
    mGroupFlag = -1;
    mScreenPos = MtFloat2(0.0f, 0.0f);
    mKillNo = 0;
    unk138_28 = false;
    unk138_29 = false;
    mEndType = 0;
    mEffectScale = 1.0f;
    unk108 = 0;
    mDrawPriority = 0;
    mSizeAdjustType = sEffect::getInstance()->mDefaultSizeAdjustType;
    mAlphaRate = 1.0f;
    unk150 = 0;
    unk154 = 0;
    unk158 = 0;
    unk15C = 0;
    unk138_16 = 1;
    mRTBaseMapColor = DAT_008b6494;
    mRTNormalMapColor = DAT_008b6490;
    mRTMaskMapAlpha = 0;
    unk104 = 256;
}
#endif

uEffect2D::~uEffect2D() {
    vf6C();
    release();
}

rEffect2D* uEffect2D::FUN_006abf48() {
    return mpEffect2D;
}

void uEffect2D::FUN_006abf50(u32 value) {
}

#ifdef NON_MATCHING
// 10 of 57 words differ: the draw view is read as a halfword where the original shifts a word, and the
// new resource is tested before it is moved into place for the call.
void uEffect2D::FUN_006abf54(rEffect2D* effect) {
    vf6C();
    unk138_28 = false;
    unk138_29 = false;
    if (mpEffect2D) {
        mpEffect2D->FUN_00697960();
        mpEffect2D = 0;
    }
    mpEffect2D = effect;
    if (effect) {
        effect->FUN_00697924();
        mBaseFps = mpEffect2D->mBaseFps;
        rEffect2D::Header* header = mpEffect2D->mpData;
        if (header) {
            mDrawPriority = header->drawPriority;
            if (header->flags & 0x20000) {
                mDrawView = header->drawView;
            }
        }
        if (!(mFlags & FLAG_SCHEDULER)) {
            vf68();
        }
    } else {
        mFlags |= FLAG_NO_FILE;
        mBaseFps = sMain::getInstance()->mFps;
    }
}
#endif

void uEffect2D::FUN_006abf00(u32 type) {
    mEndType = type;
}

u32 uEffect2D::FUN_007207bc() const {
    return mEndType;
}

bool uEffect2D::vf30(MtSphere* sphere) {
    sphere->pos = mPos;
    sphere->r = 100.0f;
    return true;
}

void uEffect2D::FUN_006ac7c8(bool on) {
    if (on) {
        mFlags |= FLAG_EVENT;
    } else {
        mFlags &= ~FLAG_EVENT;
    }
}

bool uEffect2D::FUN_007207cc() const {
    return (mFlags & FLAG_EVENT) != 0;
}

void uEffect2D::FUN_006ac7e0(u32 frame) {
    if (mLifeFrame != frame) {
        unk110 = frame;
        mLifeFrame = unk110;
    }
}

u32 uEffect2D::FUN_007207dc() const {
    return mLifeFrame;
}

void uEffect2D::FUN_006ac804(u32 frame) {
    if (mLoopFrame != frame) {
        mLoopFrame = frame;
    }
}

u32 uEffect2D::FUN_007207e8() const {
    return mLoopFrame;
}

void uEffect2D::vf58(bool on) {
    if (on) {
        mFlags |= FLAG_SLEEP;
    } else {
        mFlags &= ~FLAG_SLEEP;
    }
}

bool uEffect2D::vf54() const {
    return (mFlags & FLAG_SLEEP) != 0;
}

void uEffect2D::FUN_006ac830(u32 frame) {
    mWaitFrame = frame;
}

u32 uEffect2D::FUN_00720804() const {
    return mWaitFrame;
}

bool uEffect2D::vf64() {
    return true;
}

void uEffect2D::FUN_006ac844() {
    for (u32 i = 0; i < mGeneratorNum; i++) {
        Generator& generator = mpGenerator[i];
        generator.unk8C_31 = false;
    }
}

#ifdef NON_MATCHING
// 448 of 1234 words differ. The properties and the table of member pointers they are made from are the
// original's. Registers are given out differently (the table's address and zero swap, and so do the constants for
// a type and for an attribute), and the original is two words longer.
void uEffect2D::vf10(MtPropertyList* list) {
    cUnit::vf10(list);
    list->FUN_002234b8(MtProperty(this, "Coord", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mPos", &mPos, MtProperty::ATTR_200 | MtProperty::ATTR_400));
    list->FUN_002234b8(MtProperty(this, "mParentNo", &mParentNo));
    list->FUN_002234b8(MtProperty(this, "mpParent", MtProperty::TYPE_CLASS_REF, &uCoord::getParent, &uEffect2D::vf50,
                                  MtProperty::ATTR_10));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END, 0));
    list->FUN_002234b8(MtProperty(this, "mScreenPos", &mScreenPos, MtProperty::ATTR_200 | MtProperty::ATTR_400));
    list->FUN_002234b8(MtProperty(this, "Mode", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "SleepMode", MtProperty::TYPE_BOOL, &uEffect2D::vf54, &uEffect2D::vf58));
    list->FUN_002234b8(
        MtProperty(this, "SchedulerMode", MtProperty::TYPE_BOOL, &uEffect2D::FUN_00720988, &uEffect2D::FUN_006ae484));
    list->FUN_002234b8(
        MtProperty(this, "EventMode", MtProperty::TYPE_BOOL, &uEffect2D::FUN_007207cc, &uEffect2D::FUN_006ac7c8));
    list->FUN_002234b8(MtProperty(this, "TimerControlMode", MtProperty::TYPE_BOOL, &uEffect2D::FUN_007209d4,
                                  &uEffect2D::FUN_006ae7d4));
    list->FUN_002234b8(
        MtProperty(this, "WorldPosMode", MtProperty::TYPE_BOOL, &uEffect2D::FUN_0072085c, &uEffect2D::FUN_006ae400));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END, 0));
    list->FUN_002234b8(MtProperty(this, "Flag", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "RestartFlag", MtProperty::TYPE_BOOL, &uEffect2D::vf5C, &uEffect2D::vf60));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END, 0));
    list->FUN_002234b8(MtProperty(this, "Control", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(
        MtProperty(this, "mDeltaTimeCoef", MtProperty::TYPE_F32, &uEffect2D::FUN_0072086c, &uEffect2D::FUN_006ae47c));
    list->FUN_002234b8(MtProperty(this, "mBaseFps", &mBaseFps, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mTimeInterpolationRate", &mTimeInterpolationRate, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(
        MtProperty(this, "mTimer", MtProperty::TYPE_U32, &uEffect2D::FUN_00720a38, &uEffect2D::FUN_006aed08));
    list->FUN_002234b8(
        MtProperty(this, "mLoopFrame", MtProperty::TYPE_U32, &uEffect2D::FUN_007207e8, &uEffect2D::FUN_006ac804));
    list->FUN_002234b8(
        MtProperty(this, "mLifeFrame", MtProperty::TYPE_U32, &uEffect2D::FUN_007207dc, &uEffect2D::FUN_006ac7e0));
    list->FUN_002234b8(
        MtProperty(this, "mWaitFrame", MtProperty::TYPE_U32, &uEffect2D::FUN_00720804, &uEffect2D::FUN_006ac830));
    list->FUN_002234b8(MtProperty(this, "Finish", reinterpret_cast<MtProperty::Func>(&uEffect2D::FUN_006aecb0),
                                  MtProperty::ATTR_GROUP | MtProperty::ATTR_BUTTON));
    list->FUN_002234b8(MtProperty(this, "Restart", reinterpret_cast<MtProperty::Func>(&uEffect2D::FUN_006aed18),
                                  MtProperty::ATTR_GROUP | MtProperty::ATTR_BUTTON));
    list->FUN_002234b8(MtProperty(this, "Clear", reinterpret_cast<MtProperty::Func>(&uEffect2D::FUN_006aeb0c),
                                  MtProperty::ATTR_GROUP | MtProperty::ATTR_BUTTON));
    list->FUN_002234b8(MtProperty(this, "KeepHoldOff", reinterpret_cast<MtProperty::Func>(&uEffect2D::FUN_006ac844),
                                  MtProperty::ATTR_GROUP | MtProperty::ATTR_BUTTON));
    list->FUN_002234b8(
        MtProperty(this, "mKillNo", MtProperty::TYPE_U32, &uEffect2D::FUN_00720a40, &uEffect2D::FUN_006af11c));
    list->FUN_002234b8(
        MtProperty(this, "mEndType", MtProperty::TYPE_U32, &uEffect2D::FUN_007207bc, &uEffect2D::FUN_006abf00));
    list->FUN_002234b8(
        MtProperty(this, "mSizeAdjustType", MtProperty::TYPE_U32, &uEffect2D::FUN_007209a0, &uEffect2D::FUN_006ae4a4));
    list->FUN_002234b8(MtProperty(this, "mEffectScale", &mEffectScale));
    list->FUN_002234b8(MtProperty(this, "mDrawPriority", &mDrawPriority));
    list->FUN_002234b8(MtProperty(this, "mAlphaRate", &mAlphaRate));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END, 0));
    list->FUN_002234b8(MtProperty(this, "Resource", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mpEffect2D", "resource",
                                  reinterpret_cast<MtProperty::GetResource>(&uEffect2D::FUN_006abf48),
                                  reinterpret_cast<MtProperty::SetResource>(&uEffect2D::FUN_006abf54)));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END, 0));
    list->FUN_002234b8(MtProperty(this, "ResourceFlag", MtProperty::TYPE_GROUP, 0));
    list->FUN_002234b8(MtProperty(this, "Group", MtProperty::TYPE_BOOL, &uEffect2D::FUN_00720844,
                                  &uEffect2D::FUN_006ae3dc, MtProperty::ATTR_GROUP, &uEffect2D::FUN_00720810,
                                  &uEffect2D::FUN_006abf50));
    list->FUN_002234b8(MtProperty(this, "Material", MtProperty::TYPE_BOOL, &uEffect2D::FUN_007209b0,
                                  &uEffect2D::FUN_006ae744, MtProperty::ATTR_GROUP, &uEffect2D::FUN_00720810,
                                  &uEffect2D::FUN_006abf50));
    list->FUN_002234b8(MtProperty(this, "mGroupFlag", &mGroupFlag));
    list->FUN_002234b8(MtProperty(this, "mMaterialFlag", &mMaterialFlag));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END, 0));
    list->FUN_002234b8(MtProperty(this, "Generator", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mGeneratorNum", MtProperty::TYPE_U32, &uEffect2D::FUN_00720838,
                                  MtProperty::ATTR_READ_ONLY, &uEffect2D::FUN_006abf50));
    list->FUN_002234b8(MtProperty(this, "mGeneratorMoveNum", MtProperty::TYPE_U32, &uEffect2D::FUN_007209c8,
                                  MtProperty::ATTR_READ_ONLY, &uEffect2D::FUN_006abf50));
    list->FUN_002234b8(MtProperty(this, "mGeneratorBuffSize", MtProperty::TYPE_U32, &uEffect2D::FUN_007209e4,
                                  MtProperty::ATTR_READ_ONLY, &uEffect2D::FUN_006abf50));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END, 0));
    list->FUN_002234b8(MtProperty(this, "RenderTarget", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mRTBaseMapColor", &mRTBaseMapColor));
    list->FUN_002234b8(MtProperty(this, "mRTNormalMapColor", &mRTNormalMapColor));
    list->FUN_002234b8(
        MtProperty(this, "mRTMaskMapAlpha", MtProperty::TYPE_U32, &uEffect2D::FUN_00720998, &uEffect2D::FUN_006ae49c));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END, 0));
}
#endif

void uEffect2D::vf60(bool on) {
    if (on) {
        mFlags |= FLAG_RESTART;
    } else {
        mFlags &= ~FLAG_RESTART;
    }
}

bool uEffect2D::vf5C() const {
    return (mFlags & FLAG_RESTART) != 0;
}

u32 uEffect2D::FUN_006ae374(u32 type) {
    switch (type) {
        case 0:
        case 1:
            return 192;
        case 2:
            return 160;
        case 3:
            return 128;
        case 4:
            return 224;
    }
    return 0;
}

u32 uEffect2D::FUN_006ae6a8(u32 type, const Unk006ae6a8* param) {
    u32 size = 0;
    if (param) {
        u32 kind;
        u32 num = 0;
        switch (type) {
            case 1:
            case 2:
                num = param->unk170.num;
                kind = param->unk170.kind;
                break;
            case 3:
                num = param->unk50.num;
                kind = param->unk50.kind;
                break;
            case 4:
                if (param->unk118) {
                    size = 32;
                }
                return size;
        }
        if (num) {
            switch (kind) {
                case 1:
                    size = (num * 16 + 47) & ~15;
                    break;
                case 2:
                    size = (num * 16 + 31) & ~15;
                    break;
                default:
                    size = (num * 24 + 15) & ~15;
                    break;
            }
        }
    }
    return size;
}

u32 uEffect2D::FUN_006ae768(u32 type) {
    switch (type) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            return 16;
    }
    return 0;
}

u32 uEffect2D::FUN_006ae7a0(u32 type) {
    switch (type) {
        case 0:
            return 16;
        case 1:
        case 2:
            return 64;
        case 3:
            return 16;
    }
    return 0;
}

void uEffect2D::vf50(uCoord* parent) {
    if (parent) {
        mpParent = parent;
        mFlags |= FLAG_WORLD_POS;
    } else {
        mpParent = 0;
    }
}

void uEffect2D::FUN_006ae3dc(bool on, u32 no) {
    u32 bit = 1 << (no & 31);
    if (on) {
        mGroupFlag |= bit;
    } else {
        mGroupFlag &= ~bit;
    }
}

bool uEffect2D::FUN_00720844(u32 no) const {
    return (mGroupFlag & (1 << (no & 31))) != 0;
}

void uEffect2D::FUN_006ae400(bool on) {
    if (on) {
        mFlags |= FLAG_WORLD_POS;
    } else {
        mFlags &= ~FLAG_WORLD_POS;
    }
}

bool uEffect2D::FUN_0072085c() const {
    return (mFlags & FLAG_WORLD_POS) != 0;
}

void uEffect2D::vf6C() {
    if (mpGenerator) {
        DTI.getAllocator()->memFree(mpGenerator);
        mpGenerator = 0;
    }
    mGeneratorNum = mGeneratorMoveNum = 0;
    unk108 = 0;
    unk138_28 = false;
    mKillNo = 0;
}

void uEffect2D::FUN_006ae47c(f32 coef) {
    mDeltaTimeCoef = coef;
}

f32 uEffect2D::FUN_0072086c() const {
    return mDeltaTimeCoef;
}

void uEffect2D::FUN_006ae484(bool on) {
    if (on) {
        mFlags |= FLAG_SCHEDULER;
    } else {
        mFlags &= ~FLAG_SCHEDULER;
    }
}

bool uEffect2D::FUN_00720988() const {
    return (mFlags & FLAG_SCHEDULER) != 0;
}

void uEffect2D::FUN_006ae49c(u32 alpha) {
    mRTMaskMapAlpha = alpha;
}

u32 uEffect2D::FUN_00720998() const {
    return mRTMaskMapAlpha;
}

void uEffect2D::FUN_006ae4a4(u32 type) {
    mSizeAdjustType = type;
}

u32 uEffect2D::FUN_007209a0() const {
    return mSizeAdjustType;
}

void uEffect2D::FUN_006ae744(bool on, u32 no) {
    u32 bit = 1 << (no & 31);
    if (on) {
        mMaterialFlag |= bit;
    } else {
        mMaterialFlag &= ~bit;
    }
}

bool uEffect2D::FUN_007209b0(u32 no) const {
    return (mMaterialFlag & (1 << (no & 31))) != 0;
}

void uEffect2D::FUN_006ae7d4(bool on) {
    if (on) {
        mFlags |= FLAG_TIMER_CONTROL;
    } else {
        mFlags &= ~FLAG_TIMER_CONTROL;
    }
}

bool uEffect2D::FUN_007209d4() const {
    return (mFlags & FLAG_TIMER_CONTROL) != 0;
}

void uEffect2D::vf20() {
    if (!unk138_28) {
        if (mpParent && !mpParent->cUnit::vf0C()) {
            mpParent = 0;
            end();
            return;
        }
        if (mpEffect2D && !vf68()) {
            end();
            return;
        }
    }
    if (mKillNo) {
        u32 no = mKillNo;
        sEffect* effect = sEffect::getInstance();
        if (effect->mKillNoMin <= no && no <= effect->mKillNoMax) {
            end();
        }
    }
}

void uEffect2D::FUN_006aeb0c() {
    vf6C();
    unk138_28 = false;
    unk138_29 = false;
    release();
    mMaterialFlag = -1;
    mGroupFlag = -1;
}

const char* uEffect2D::getName() {
    if (!mpEffect2D) {
        return cUnit::getName();
    }
    const char* path = mpEffect2D->mPath;
    u32 i = 0;
    u32 start = 0;
    for (; path[i]; i++) {
        if (path[i] == '\\') {
            start = i + 1;
        }
    }
    return path + start;
}

#ifdef NON_MATCHING
// The original calls FUN_006aebec in both places; here the compiler inlines it, so the function is longer.
void uEffect2D::vf48() {
    if (!mpParent) {
        return;
    }
    u32 state = mpParent->getBeFlag();
    if (state == 2 || state == 1) {
        if (mParentNo < 0) {
            unkB0 = mpParent->unkB0;
        } else {
            unkB0 = mpParent->vf4C(mParentNo);
        }
        mPos = MtVector3(unkB0.v[3].x, unkB0.v[3].y, unkB0.v[3].z);
        if (!vf64() && FUN_006aebec()) {
            mFlags |= 0x20;
        }
    } else {
        vf50(0);
        if (FUN_006aebec()) {
            mFlags |= 0x20;
        }
    }
}
#endif

bool uEffect2D::FUN_006aebec() {
    switch (mEndType) {
        case 0:
            FUN_006aecb0();
            break;
        case 1:
            return true;
        case 2:
            FUN_006ac844();
            break;
    }
    return false;
}

void uEffect2D::FUN_006aecb0() {
    for (u32 i = 0; i < mGeneratorNum; i++) {
        mpGenerator[i].FUN_00311304();
        Generator& generator = mpGenerator[i];
        generator.unk8C_31 = false;
    }
}

void uEffect2D::FUN_006aed08(u32 timer) {
    if (mFlags & FLAG_TIMER_CONTROL) {
        mTimer = timer;
    }
}

void uEffect2D::FUN_006aed18() {
    for (u32 i = 0; i < mGeneratorNum; i++) {
        mpGenerator[i].FUN_00303a50();
        mpGenerator[i].FUN_003055d0();
    }
    mGeneratorMoveNum = mGeneratorNum;
    mFlags |= 1;
    mFlags &= ~0x7032;
    mTimeInterpolationRate = 1.0f;
    unk104 = 256;
    mTimer = 0;
    unk110 = mLifeFrame;
}

void uEffect2D::FUN_006af11c(u32 no) {
    mKillNo = no;
}

u32 uEffect2D::FUN_00720a40() const {
    return mKillNo;
}

u32 uEffect2D::FUN_00720838() const {
    return mGeneratorNum;
}

u32 uEffect2D::FUN_007209c8() const {
    return mGeneratorMoveNum;
}

u32 uEffect2D::FUN_007209e4() const {
    return mGeneratorBuffSize;
}

u32 uEffect2D::FUN_00720810() const {
    return 32;
}

u32 uEffect2D::FUN_00720a38() const {
    return mTimer;
}

void uEffect2D::vf2C(void* context) {
    if (!mpEffect2D || vf54()) {
        return;
    }
    if (unk138_29) {
        if (vf7C(static_cast<cDraw*>(context))) {
            FUN_006ac038(static_cast<cDraw*>(context));
        }
        return;
    }
    s32 alpha = FUN_00720874(static_cast<cDraw*>(context));
    if (!alpha) {
        return;
    }
    void* primitives = sLtPrimitive::getInstance()->FUN_001f7714(static_cast<cDraw*>(context), unkF2, this);
    void* buffer = 0;
    if (unk108) {
        buffer = sEffect::getInstance()->FUN_0065e38c(static_cast<cDraw*>(context)->unk48, unk108);
    }
    for (u32 i = 0; i < mGeneratorNum; i++) {
        mpGenerator[i].FUN_00310d78(static_cast<cDraw*>(context), primitives, alpha, 0, buffer);
    }
}

bool uEffect2D::vf7C(cDraw* context) const {
    if (context->unk1D4_16 & 1) {
        return true;
    }
    return false;
}

s32 uEffect2D::FUN_00720874(cDraw* context) const {
    const rEffect2D::Header* data = mpEffect2D->mpData;
    f32 rate = mAlphaRate;
    if (data->flags & 0x10000) {
        const MtVector4& camera = static_cast<const MtMatrix*>(context->FUN_0048f538())->v[3];
        f32 dist = (MtVector3(camera.x, camera.y, camera.z) - mPos).length();
        if (data->unk30 >= dist || !(data->unk3C > dist)) {
            rate = 0.0f;
        } else if (data->unk34 > dist) {
            if (data->flags & 0x4000000) {
                rate = 0.0f;
            } else {
                rate *= (dist - data->unk30) / (data->unk34 - data->unk30);
            }
        } else if (!(data->unk38 >= dist)) {
            if (data->flags & 0x8000000) {
                rate = 0.0f;
            } else {
                rate *= 1.0f - (dist - data->unk38) / (data->unk3C - data->unk38);
            }
        }
    }
    return static_cast<s32>(rate * 256.0f);
}

#ifdef NON_MATCHING
// 10 of 28 words differ: the stack frame is 4 bytes larger than the original's, and the two copies of the
// position are stored in the other order.
void uEffect2D::vf74(const Unk006ae7f0* param, Unk006ae860* particle, Unk006ae7f0_Offset* offset, const MtFloat2& pos,
                     const MtFloat2& arg4) {
    MtFloat2 result;
    MtFloat2 base = param->mPos;
    result = MtFloat2(base.x + pos.x, base.y + pos.y);
    particle->mPos[0] = particle->mPos[1] = result;
    offset->unk08 = pos;
    offset->unk00 = arg4;
}
#endif

bool uEffect2D::vf78(const Unk006ae7f0* param, Unk006ae860* particle, const Unk006ae7f0_Offset* offset) {
    MtFloat2 result;
    MtFloat2 base = param->mPos;
    MtFloat2 pos = offset->unk08;
    result = MtFloat2(base.x + pos.x, base.y + pos.y);
    particle->mPos[particle->mPosNo] = result;
    return true;
}
