#ifndef GAME_U_IRON_DOOR2_H
#define GAME_U_IRON_DOOR2_H

#include "game/uDoorBase.h"

namespace mercs {

// Probably another door made of iron.
class uIronDoor2 : public uDoorBase {
    MT_CLASS(uIronDoor2)

    virtual ~uIronDoor2();
    virtual void vf10(MtPropertyList* list);
    virtual void vf3C();
    virtual Unk004e8b24List vf70() const;
    virtual void vf78();
};

} // namespace mercs

#endif
