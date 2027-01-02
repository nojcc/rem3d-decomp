#ifndef GAME_U_BREAK_BOX_H
#define GAME_U_BREAK_BOX_H

#include "game/Unk005f22e0.h"
#include "game/uObjModel.h"

namespace mercs {

class uBreakBox : public uObjModel {
    MT_CLASS(uBreakBox)

    virtual ~uBreakBox();
    virtual void vf10(MtPropertyList* list);
    virtual void vf24();
    virtual void vf2C(cDraw* context);
    virtual void vf78();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual u32 vf94(const Unk00498bf0& hit);
    virtual f32 vf98(const Unk00498bf0& hit);

    Unk005e535c unkD80;
    cCharaEffect::Handle unkD90; // probably holds its effects, as uExplosive's does
};

} // namespace mercs

#endif
