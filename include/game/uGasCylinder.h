#ifndef GAME_U_GAS_CYLINDER_H
#define GAME_U_GAS_CYLINDER_H

#include "game/uExplosive.h"

namespace mercs {

class uGasCylinder : public uExplosive {
    MT_CLASS(uGasCylinder)

    virtual void vf10(MtPropertyList* list);
    virtual void vf78();
    virtual Unk004e8b24List vf70() const;
    virtual MtVector3 vfA0() const;
    virtual f32 vfC0() const;
    virtual f32 vfC4() const;
    virtual f32 vfC8() const;
    virtual f32 vfCC() const;
    virtual f32 vfD0() const;
    virtual f32 vfD4() const;
    virtual f32 vfD8() const;
    virtual MtVector3 vfDC() const;
    virtual f32 vfE0() const;
    virtual s32 vfE4() const;
    virtual s32 vfE8() const;
    virtual s32 vfEC() const;
    virtual s32 vfF0() const;
    virtual s32 vfF4() const;
    virtual s32 vfF8() const;
    virtual s32 vfFC() const;
    virtual s32 vf100() const;

    // The values of every gas cylinder.
    static f32 smNearRange;
    static f32 smMiddleRange;
    static f32 smBreakFadeSec;
    static f32 smAttackPlayerRadius;
    static f32 smBlastPlayerRadius;
    static f32 smAttackEnemyRadius;
    static f32 smBlastEnemyRadius;
    static MtVector3 smAttackPos;
    static f32 smAttackSec;
    static s32 smBackEffectType;
    static s32 smNearEffectType;
    static s32 smMiddleEffectType;
    static s32 smFarEffectType;
    static s32 smBackSEType;
    static s32 smNearSEType;
    static s32 smMiddleSEType;
    static s32 smFarSEType;
};

} // namespace mercs

#endif
