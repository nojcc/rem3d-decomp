#ifndef GAME_U_BARRED_DOOR_H
#define GAME_U_BARRED_DOOR_H

#include "game/uDoorBase.h"

namespace mercs {

// Probably a door with bars.
class uBarredDoor : public uDoorBase {
    MT_CLASS(uBarredDoor)

    virtual ~uBarredDoor();
    virtual void vf10(MtPropertyList* list);
    virtual void vf3C();
    virtual Unk004e8b24List vf70() const;
    virtual void vf78();
};

} // namespace mercs

#endif
