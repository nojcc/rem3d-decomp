#include "game/uCheckPointDoor.h"

// Only declared: the values are the game's data.
extern const mercs::Unk004e8b24Entry DAT_008b4260[13];

namespace mercs {

MT_NEW_INSTANCE(uCheckPointDoor)

uCheckPointDoor::~uCheckPointDoor() {
}

void uCheckPointDoor::vf10(MtPropertyList* list) {
    uDoorBase::vf10(list);
}

void uCheckPointDoor::vf3C() {
    uDoorBase::vf3C();
}

Unk004e8b24List uCheckPointDoor::vf70() const {
    Unk004e8b24List list;
    list.begin = DAT_008b4260;
    list.end = DAT_008b4260 + 13;
    return list;
}

void uCheckPointDoor::vf78() {
    uDoorBase::vf78();
}

} // namespace mercs
