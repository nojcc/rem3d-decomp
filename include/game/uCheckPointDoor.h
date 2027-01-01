#ifndef GAME_U_CHECK_POINT_DOOR_H
#define GAME_U_CHECK_POINT_DOOR_H

#include "game/uDoorBase.h"

namespace mercs {

// Probably the door at a check point.
class uCheckPointDoor : public uDoorBase {
    MT_CLASS(uCheckPointDoor)

    virtual ~uCheckPointDoor();
    virtual void vf10(MtPropertyList* list);
    virtual void vf3C();
    virtual Unk004e8b24List vf70() const;
    virtual void vf78();
};

} // namespace mercs

#endif
