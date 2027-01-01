#include "game/uDoor102B.h"

// Only declared: the values are the game's data.
extern const mercs::Unk004e8b24Entry DAT_008b42d0[13];

namespace mercs {

MT_NEW_INSTANCE(uDoor102B)

uDoor102B::~uDoor102B() {
}

void uDoor102B::vf10(MtPropertyList* list) {
    uDoorBase::vf10(list);
}

void uDoor102B::vf3C() {
    uDoorBase::vf3C();
}

Unk004e8b24List uDoor102B::vf70() const {
    Unk004e8b24List list;
    list.begin = DAT_008b42d0;
    list.end = DAT_008b42d0 + 13;
    return list;
}

void uDoor102B::vf78() {
    uDoorBase::vf78();
}

} // namespace mercs
