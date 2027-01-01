#include "game/uIronDoor2.h"

// Only declared: the values are the game's data.
extern const mercs::Unk004e8b24Entry DAT_008b44c0[13];

namespace mercs {

MT_NEW_INSTANCE(uIronDoor2)

uIronDoor2::~uIronDoor2() {
}

void uIronDoor2::vf10(MtPropertyList* list) {
    uDoorBase::vf10(list);
}

void uIronDoor2::vf3C() {
    uDoorBase::vf3C();
}

Unk004e8b24List uIronDoor2::vf70() const {
    Unk004e8b24List list;
    list.begin = DAT_008b44c0;
    list.end = DAT_008b44c0 + 13;
    return list;
}

void uIronDoor2::vf78() {
    uDoorBase::vf78();
}

} // namespace mercs
