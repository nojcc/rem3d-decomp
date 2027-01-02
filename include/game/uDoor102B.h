#ifndef GAME_U_DOOR102B_H
#define GAME_U_DOOR102B_H

#include "game/uDoorBase.h"

namespace mercs {

class uDoor102B : public uDoorBase {
    MT_CLASS(uDoor102B)

    virtual ~uDoor102B();
    virtual void vf10(MtPropertyList* list);
    virtual void vf3C();
    virtual Unk004e8b24List vf70() const;
    virtual void vf78();
};

} // namespace mercs

#endif
