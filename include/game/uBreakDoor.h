#ifndef GAME_U_BREAK_DOOR_H
#define GAME_U_BREAK_DOOR_H

#include "game/uDoorBase.h"

namespace mercs {

// Probably a door that can be broken.
class uBreakDoor : public uDoorBase {
    MT_CLASS(uBreakDoor)

    virtual ~uBreakDoor();
    virtual void vf10(MtPropertyList* list);
    virtual void vf3C();
    virtual Unk004e8b24List vf70() const;
    virtual void vf78();
};

} // namespace mercs

#endif
