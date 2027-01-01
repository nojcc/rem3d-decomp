#ifndef GAME_U_TREASURE_BOX_BASE_H
#define GAME_U_TREASURE_BOX_BASE_H

#include "game/Unk005f22e0.h"
#include "game/uObjModel.h"

namespace mercs {

// The base of the treasure boxes.
class uTreasureBoxBase : public uObjModel {
    MT_CLASS(uTreasureBoxBase)

    uTreasureBoxBase();
    virtual ~uTreasureBoxBase();
    virtual void vf10(MtPropertyList* list);
    virtual void vf24();
    virtual void vf2C(cDraw* context);
    virtual void vf78();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual u32 vfC0(); // probably which kind of box it is

    Unk005e535c unkD80;
    u32 unkD90;
    u32 unkD94;
};

} // namespace mercs

#endif
