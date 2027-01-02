#include "game/uDoor102E.h"

extern const mercs::Unk004e8b24Entry DAT_008b4340[13];

namespace mercs {

MT_NEW_INSTANCE(uDoor102E)

uDoor102E::~uDoor102E() {
}

void uDoor102E::vf10(MtPropertyList* list) {
    uDoorBase::vf10(list);
}

void uDoor102E::vf3C() {
    uDoorBase::vf3C();
}

Unk004e8b24List uDoor102E::vf70() const {
    Unk004e8b24List list;
    list.set(DAT_008b4340);
    return list;
}

void uDoor102E::vf78() {
    uDoorBase::vf78();
}

} // namespace mercs
