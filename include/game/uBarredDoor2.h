#ifndef GAME_U_BARRED_DOOR2_H
#define GAME_U_BARRED_DOOR2_H

#include "game/uDoorBase.h"

namespace mercs {

// Probably another door with bars.
class uBarredDoor2 : public uDoorBase {
    MT_CLASS(uBarredDoor2)

    virtual ~uBarredDoor2();
    virtual void vf10(MtPropertyList* list);
    virtual void vf3C();
    virtual Unk004e8b24List vf70() const;
    virtual void vf78();
};

} // namespace mercs

#endif
