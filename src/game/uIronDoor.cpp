#include "game/uIronDoor.h"

// Only declared: the values are the game's data.
extern const mercs::Unk004e8b24Entry DAT_008b4530[13];

namespace mercs {

MT_NEW_INSTANCE(uIronDoor)

uIronDoor::~uIronDoor() {
}

void uIronDoor::vf10(MtPropertyList* list) {
    uDoorBase::vf10(list);
}

void uIronDoor::vf3C() {
    uDoorBase::vf3C();
}

Unk004e8b24List uIronDoor::vf70() const {
    Unk004e8b24List list;
    list.begin = DAT_008b4530;
    list.end = DAT_008b4530 + 13;
    return list;
}

void uIronDoor::vf78() {
    uDoorBase::vf78();
}
} // namespace mercs
