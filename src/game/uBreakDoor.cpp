#include "game/uBreakDoor.h"

// Only declared: the values are the game's data.
extern const mercs::Unk004e8b24Entry DAT_008b41f0[13];

namespace mercs {

MT_NEW_INSTANCE(uBreakDoor)

uBreakDoor::~uBreakDoor() {
}

void uBreakDoor::vf10(MtPropertyList* list) {
    uDoorBase::vf10(list);
}

void uBreakDoor::vf3C() {
    uDoorBase::vf3C();
}

Unk004e8b24List uBreakDoor::vf70() const {
    Unk004e8b24List list;
    list.begin = DAT_008b41f0;
    list.end = DAT_008b41f0 + 13;
    return list;
}

void uBreakDoor::vf78() {
    uDoorBase::vf78();
}

} // namespace mercs
