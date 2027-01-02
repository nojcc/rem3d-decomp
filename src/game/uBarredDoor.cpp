#include "game/uBarredDoor.h"

extern const mercs::Unk004e8b24Entry DAT_008b4180[13];

namespace mercs {

MT_NEW_INSTANCE(uBarredDoor)

uBarredDoor::~uBarredDoor() {
}

void uBarredDoor::vf10(MtPropertyList* list) {
    uDoorBase::vf10(list);
}

void uBarredDoor::vf3C() {
    uDoorBase::vf3C();
}

Unk004e8b24List uBarredDoor::vf70() const {
    Unk004e8b24List list;
    list.set(DAT_008b4180);
    return list;
}

void uBarredDoor::vf78() {
    uDoorBase::vf78();
}

} // namespace mercs
