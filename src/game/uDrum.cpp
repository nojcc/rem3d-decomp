#include "game/uDrum.h"

#include "engine/MtPropertyList.h"
#include "nex/Unk0039b810.h"

// Only declared: the values are the game's data.
extern const mercs::Unk004e8b24Entry DAT_008b43f0[8];

namespace mercs {

uDrum::MyDTI uDrum::DTI("uDrum", dtiOf<uExplosive>(), sizeof(uDrum), 0x80060003, 0, 0, 1);

f32 uDrum::smNearRange = 5.0f;
f32 uDrum::smMiddleRange = 22.5f;
f32 uDrum::smBreakFadeSec = 0.3f;
f32 uDrum::smAttackPlayerRadius = 5.0f;
f32 uDrum::smBlastPlayerRadius = 7.0f;
f32 uDrum::smAttackEnemyRadius = 2.0f;
f32 uDrum::smBlastEnemyRadius = 5.0f;
MtVector3 uDrum::smAttackPos(0.0f, 50.0f, 0.0f);
f32 uDrum::smAttackSec = 0.2f;
s32 uDrum::smBackEffectType = 1;
s32 uDrum::smNearEffectType = 0;
s32 uDrum::smMiddleEffectType = 0;
s32 uDrum::smFarEffectType = 1;
s32 uDrum::smBackSEType = 12;
s32 uDrum::smNearSEType = 11;
s32 uDrum::smMiddleSEType = 11;
s32 uDrum::smFarSEType = 12;

MT_NEW_INSTANCE(uDrum)

void uDrum::vf10(MtPropertyList* list) {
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

void uDrum::vf78() {
    uExplosive::vf78();
}

Unk004e8b24List uDrum::vf70() const {
    Unk004e8b24List list;
    list.begin = DAT_008b43f0;
    list.end = DAT_008b43f0 + 8;
    return list;
}

#ifdef NON_MATCHING
// The original adds the heights in s0 and the third components in s1; the compiler uses the two the other way round.
MtVector3 uDrum::vfA0() const {
    MtVector3 offset(0.0f, 75.0f, 0.0f);
    return offset + getPos();
}
#endif

f32 uDrum::vfC0() const {
    return smNearRange;
}

f32 uDrum::vfC4() const {
    return smMiddleRange;
}

f32 uDrum::vfC8() const {
    return smBreakFadeSec;
}

f32 uDrum::vfCC() const {
    return smAttackPlayerRadius;
}

f32 uDrum::vfD0() const {
    return smBlastPlayerRadius;
}

f32 uDrum::vfD4() const {
    return smAttackEnemyRadius;
}

f32 uDrum::vfD8() const {
    return smBlastEnemyRadius;
}

MtVector3 uDrum::vfDC() const {
    return smAttackPos;
}

f32 uDrum::vfE0() const {
    return smAttackSec;
}

s32 uDrum::vfE4() const {
    return smBackEffectType;
}

s32 uDrum::vfE8() const {
    return smNearEffectType;
}

s32 uDrum::vfEC() const {
    return smMiddleEffectType;
}

s32 uDrum::vfF0() const {
    return smFarEffectType;
}

s32 uDrum::vfF4() const {
    return smBackSEType;
}

s32 uDrum::vfF8() const {
    return smNearSEType;
}

s32 uDrum::vfFC() const {
    return smMiddleSEType;
}

s32 uDrum::vf100() const {
    return smFarSEType;
}

} // namespace mercs
