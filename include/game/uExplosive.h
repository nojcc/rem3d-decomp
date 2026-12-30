#ifndef GAME_U_EXPLOSIVE_H
#define GAME_U_EXPLOSIVE_H

#include "game/Unk005f22e0.h"
#include "game/uObjModel.h"

namespace mercs {

// The base of the gimmicks that explode. What the virtual functions from vfC0 on give is what each kind of them
// has of its own.
class uExplosive : public uObjModel {
    MT_CLASS(uExplosive)

    uExplosive();
    virtual ~uExplosive();
    virtual void vf10(MtPropertyList* list);
    virtual void vf24();
    virtual void vf2C(cDraw* context);
    virtual void vf78();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual u32 vf94(const Unk00498bf0& hit);
    virtual f32 vf98(const Unk00498bf0& hit);
    virtual f32 vfC0() const = 0;
    virtual f32 vfC4() const = 0;
    virtual f32 vfC8() const = 0; // probably how long it takes to fade
    virtual f32 vfCC() const = 0;
    virtual f32 vfD0() const = 0;
    virtual f32 vfD4() const = 0;
    virtual f32 vfD8() const = 0;
    virtual MtVector3 vfDC() const = 0;
    virtual f32 vfE0() const = 0;
    virtual u32 vfE4() const = 0;
    virtual u32 vfE8() const = 0;
    virtual u32 vfEC() const = 0;
    virtual u32 vfF0() const = 0;
    virtual u32 vfF4() const = 0;
    virtual u32 vfF8() const = 0;
    virtual u32 vfFC() const = 0;
    virtual u32 vf100() const = 0;

    void FUN_005a4438();                     // probably breaks it once its vitality is gone
    void FUN_005a4504();                     // probably starts the effects of the explosion
    void FUN_005a468c(uCharaBase* attacker); // probably says whose the explosion's hits are
    bool FUN_00710334() const;               // probably whether the effects have ended

    Unk005e535c unkD80;
    cCharaEffect::Handle unkD90; // probably holds the effects of the explosion
};

} // namespace mercs

#endif
