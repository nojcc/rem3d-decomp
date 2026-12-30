#include "game/uGasCylinder.h"

#include "engine/MtPropertyList.h"
#include "nex/Unk0039b810.h"

// Only declared: the values are the game's data.
extern const mercs::Unk004e8b24Entry DAT_008b4478[8];

namespace mercs {

uGasCylinder::MyDTI uGasCylinder::DTI("uGasCylinder", dtiOf<uExplosive>(), sizeof(uGasCylinder), 0x80060009, 0, 0, 1);

f32 uGasCylinder::smNearRange = 5.0f;
f32 uGasCylinder::smMiddleRange = 22.5f;
f32 uGasCylinder::smBreakFadeSec = 0.3f;
f32 uGasCylinder::smAttackPlayerRadius = 5.0f;
f32 uGasCylinder::smBlastPlayerRadius = 8.0f;
f32 uGasCylinder::smAttackEnemyRadius = 2.0f;
f32 uGasCylinder::smBlastEnemyRadius = 5.0f;
MtVector3 uGasCylinder::smAttackPos(0.0f, 50.0f, 0.0f);
f32 uGasCylinder::smAttackSec = 0.2f;
s32 uGasCylinder::smBackEffectType = 1;
s32 uGasCylinder::smNearEffectType = 0;
s32 uGasCylinder::smMiddleEffectType = 0;
s32 uGasCylinder::smFarEffectType = 1;
s32 uGasCylinder::smBackSEType = 11;
s32 uGasCylinder::smNearSEType = 11;
s32 uGasCylinder::smMiddleSEType = 11;
s32 uGasCylinder::smFarSEType = 11;

MT_NEW_INSTANCE(uGasCylinder)

void uGasCylinder::vf10(MtPropertyList* list) {
    uExplosive::vf10(list);
    list->FUN_002234b8(MtProperty(this, "smNearRange", &smNearRange));
    list->FUN_002234b8(MtProperty(this, "smMiddleRange", &smMiddleRange));
    list->FUN_002234b8(MtProperty(this, "smBreakFadeSec", &smBreakFadeSec));
    list->FUN_002234b8(MtProperty(this, "smAttackPlayerRadius", &smAttackPlayerRadius));
    list->FUN_002234b8(MtProperty(this, "smBlastPlayerRadius", &smBlastPlayerRadius));
    list->FUN_002234b8(MtProperty(this, "smAttackEnemyRadius", &smAttackEnemyRadius));
    list->FUN_002234b8(MtProperty(this, "smBlastEnemyRadius", &smBlastEnemyRadius));
    list->FUN_002234b8(MtProperty(this, "smAttackPos", &smAttackPos));
    list->FUN_002234b8(MtProperty(this, "smAttackSec", &smAttackSec));
    list->FUN_002234b8(MtProperty(this, "smBackEffectType", &smBackEffectType));
    list->FUN_002234b8(MtProperty(this, "smNearEffectType", &smNearEffectType));
    list->FUN_002234b8(MtProperty(this, "smMiddleEffectType", &smMiddleEffectType));
    list->FUN_002234b8(MtProperty(this, "smFarEffectType", &smFarEffectType));
    list->FUN_002234b8(MtProperty(this, "smBackSEType", &smBackSEType));
    list->FUN_002234b8(MtProperty(this, "smNearSEType", &smNearSEType));
    list->FUN_002234b8(MtProperty(this, "smMiddleSEType", &smMiddleSEType));
    list->FUN_002234b8(MtProperty(this, "smFarSEType", &smFarSEType));
}

void uGasCylinder::vf78() {
    uExplosive::vf78();
}

Unk004e8b24List uGasCylinder::vf70() const {
    Unk004e8b24List list;
    list.begin = DAT_008b4478;
    list.end = DAT_008b4478 + 8;
    return list;
}

#ifdef NON_MATCHING
// The original adds the heights in s0 and the third components in s1; the compiler uses the two the other way round.
MtVector3 uGasCylinder::vfA0() const {
    MtVector3 offset(0.0f, 75.0f, 0.0f);
    return offset + getPos();
}
#endif

f32 uGasCylinder::vfC0() const {
    return smNearRange;
}

f32 uGasCylinder::vfC4() const {
    return smMiddleRange;
}

f32 uGasCylinder::vfC8() const {
    return smBreakFadeSec;
}

f32 uGasCylinder::vfCC() const {
    return smAttackPlayerRadius;
}

f32 uGasCylinder::vfD0() const {
    return smBlastPlayerRadius;
}

f32 uGasCylinder::vfD4() const {
    return smAttackEnemyRadius;
}

f32 uGasCylinder::vfD8() const {
    return smBlastEnemyRadius;
}

MtVector3 uGasCylinder::vfDC() const {
    return smAttackPos;
}

f32 uGasCylinder::vfE0() const {
    return smAttackSec;
}

s32 uGasCylinder::vfE4() const {
    return smBackEffectType;
}

s32 uGasCylinder::vfE8() const {
    return smNearEffectType;
}

s32 uGasCylinder::vfEC() const {
    return smMiddleEffectType;
}

s32 uGasCylinder::vfF0() const {
    return smFarEffectType;
}

s32 uGasCylinder::vfF4() const {
    return smBackSEType;
}

s32 uGasCylinder::vfF8() const {
    return smNearSEType;
}

s32 uGasCylinder::vfFC() const {
    return smMiddleSEType;
}

s32 uGasCylinder::vf100() const {
    return smFarSEType;
}

} // namespace mercs
