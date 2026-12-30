#include "engine/uFog.h"
#include "engine/MtPropertyList.h"
#include "engine/nDrawTexture.h"
#ifdef NON_MATCHING
#include "engine/sCamera.h"
#include "engine/uCamera.h"

#include <math.h>
#endif

uFog::MyDTI uFog::DTI("uFog", dtiOf<cUnit>(), sizeof(uFog), 0, 1);
uColorFog::MyDTI uColorFog::DTI("uColorFog", dtiOf<uFog>(), sizeof(uColorFog));

uFog::~uFog() {
    sScene::getInstance()->FUN_0062133c(this);
}

MtObject* uFog::MyDTI::newInstance() const {
    return 0;
}

void uFog::vf10(MtPropertyList* list) {
    cUnit::vf10(list);
}

MT_NEW_INSTANCE(uColorFog)

uColorFog::uColorFog() {
    mColor = DAT_008edac0;
    mStart = 100.0f;
    mEnd = 3000.0f;
    mDistanceType = 0;
    mExponentDensity = 15.0f;
    mDensity = 1.0f;
    mDirty = false;
    mCurve = DAT_008e5740;
    unkA0 = DAT_008edb80; // identity
    mpTexture = 0;
    memset(&unkE0, 0, sizeof(unkE0));
    unkE0.unk00_0 = 5;
}

uColorFog::~uColorFog() {
    if (mpTexture) {
        mpTexture->FUN_006024dc();
        mpTexture = 0;
    }
}

void uColorFog::vf10(MtPropertyList* list) {
    uFog::vf10(list);
    list->FUN_002234b8(
        MtProperty(this, "DistanceFog", MtProperty::TYPE_GROUP, MtProperty::ATTR_GROUP | MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mDistanceType", MtProperty::TYPE_U32, &uColorFog::getDistanceType,
                                  &uColorFog::setDistanceType));
    list->FUN_002234b8(
        MtProperty(this, "mDensity", MtProperty::TYPE_F32, &uColorFog::getDensity, &uColorFog::setDensity));
    list->FUN_002234b8(MtProperty(this, "mExponentDensity", MtProperty::TYPE_F32, &uColorFog::getExponentDensity,
                                  &uColorFog::setExponentDensity));
    list->FUN_002234b8(MtProperty(this, "mStart", MtProperty::TYPE_F32, &uColorFog::getStart, &uColorFog::setStart));
    list->FUN_002234b8(MtProperty(this, "mEnd", MtProperty::TYPE_F32, &uColorFog::getEnd, &uColorFog::setEnd));
    list->FUN_002234b8(MtProperty(this, "mCurve", MtProperty::TYPE_HERMITE_CURVE, &uColorFog::FUN_007206f8,
                                  &uColorFog::FUN_006ab4a4, MtProperty::ATTR_800));
    list->FUN_002234b8(
        MtProperty(this, "FogColor", MtProperty::TYPE_GROUP, MtProperty::ATTR_GROUP | MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mColor", MtProperty::TYPE_VECTOR3, &uColorFog::getColor, &uColorFog::setColor,
                                  MtProperty::ATTR_800));
}

void uColorFog::setDistanceType(u32 type) {
    mDistanceType = type;
    mDirty = true;
}

void uColorFog::setDensity(f32 density) {
    mDensity = density;
    mDirty = true;
}

void uColorFog::setExponentDensity(f32 density) {
    mExponentDensity = density;
    mDirty = true;
}

void uColorFog::setStart(f32 start) {
    mStart = start;
    mDirty = true;
}

void uColorFog::setEnd(f32 end) {
    mEnd = end;
    mDirty = true;
}

// Registered as the accessors of mCurve; getCurve and setCurve would not lie where these do.
void uColorFog::FUN_006ab4a4(const MtHermiteCurve& curve) {
    mCurve = curve;
    mDirty = true;
}

void uColorFog::setColor(const MtVector3& color) {
    mColor = color;
}

#ifdef NON_MATCHING
// The update is not matched. It has the original's size and constants. It differs in the registers and order of the
// colour's clamps and stores; in cases 2 to 6, in registers and in the order of some products, and cases 2 and 3
// of the original keep the clamped value in a register of its own; and in case 4, whose subtraction and
// multiplication the original does not fuse.

namespace {

// MtMin() with the comparison the other way round, which changes the code. The name is ours.
inline u32 atMost(u32 a, u32 b) {
    return a > b ? b : a;
}

inline f32 MtSaturate(f32 v) {
    if (v < 0.0f) {
        v = 0.0f;
    }
    if (v > 1.0f) {
        v = 1.0f;
    }
    return v;
}

inline void setRgb(Unk006ab59c& info, const MtVector3& c) {
    info.unk04[0] = atMost(c.x, 255u);
    info.unk04[1] = atMost(c.y, 255u);
    info.unk04[2] = atMost(c.z, 255u);
}

} // namespace

void uColorFog::vf24() {
    uCamera* camera = DAT_008be7a8->mViewport[0].mpCamera;
    if (!camera) {
        return;
    }
    setRgb(unkE0, mColor * 127.5f);
    MtMatrix proj = camera->vf44();
    if (unkA0 != proj || mDirty) {
        if (mpTexture) {
            mpTexture->FUN_006024dc();
            mpTexture = 0;
        }
        unkA0 = proj;
        f32 table[256];
        f32 density = mDensity;
        s32 n = 128;
        f32 t = -1.0f;
        const f32 step = 2.0f / n;
        f32 v;
        switch (mDistanceType) {
            case 1:
                for (s32 i = 0; i <= n; i++) {
                    f32 k = 1.0f / (mEnd - mStart);
                    v = (proj.v[3].z * (1.0f / (t + proj.v[2].z)) - mStart) * k;
                    table[i] = 1.0f - MtSaturate(v) * density;
                    t += step;
                }
                break;
            case 2: {
                f32 k = 1.0f / powf(mExponentDensity, 4.0f);
                for (s32 i = 0; i <= n; i++) {
                    f32 depth = 1.0f / (t + proj.v[2].z) * proj.v[3].z;
                    v = 1.0f - expf(-depth * k);
                    t += step;
                    table[i] = 1.0f - MtSaturate(v) * density;
                }
                break;
            }
            case 3: {
                f32 k = 1.0f / powf(mExponentDensity, 4.0f);
                for (s32 i = 0; i <= n; i++) {
                    f32 x = 1.0f / (t + proj.v[2].z) * proj.v[3].z * k;
                    v = 1.0f - expf(-x * x);
                    t += step;
                    table[i] = 1.0f - MtSaturate(v) * density;
                }
                break;
            }
            case 5: {
                f32 k = 1.0f / powf(mExponentDensity, 4.0f);
                for (s32 i = 0; i <= n; i++) {
                    v = expf(-1.0f / (1.0f / (t + proj.v[2].z) * proj.v[3].z * k));
                    t += step;
                    table[i] = 1.0f - MtSaturate(v) * density;
                }
                break;
            }
            case 6: {
                f32 k = 1.0f / powf(mExponentDensity, 4.0f);
                for (s32 i = 0; i <= n; i++) {
                    f32 x = 1.0f / (1.0f / (t + proj.v[2].z) * proj.v[3].z * k);
                    v = expf(-x * x);
                    t += step;
                    table[i] = 1.0f - MtSaturate(v) * density;
                }
                break;
            }
            case 4: {
                f32 k = 1.0f / (mEnd - mStart);
                for (s32 i = 0; i <= n; i++) {
                    v = (1.0f / (t + proj.v[2].z) * proj.v[3].z - mStart) * k;
                    v = mCurve.FUN_002226fc(MtSaturate(v));
                    t += step;
                    table[i] = 1.0f - v * density;
                }
                break;
            }
        }
        for (s32 i = n - 1; i >= 0; i--) {
            table[n + i] = table[i + 1] - table[i];
        }
        mpTexture = new (16) nDraw::Texture(256, 1, 1, 13, 0, 0, 1, 0, 0, table);
        unkE0.unk1C = mpTexture;
        unkE0.unk00_16 = 0;
        mDirty = false;
    }
}

#endif

void uColorFog::vf40(cDraw* context) {
    if (mDistanceType) {
        context->setUnkE4(&unkE0);
    } else {
        context->setUnkE4(&DAT_00840058);
    }
}
