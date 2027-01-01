#include "game/uBarredDoor2.h"

// Only declared: the values are the game's data.
extern const mercs::Unk004e8b24Entry DAT_008b4110[13];

namespace mercs {

MT_NEW_INSTANCE(uBarredDoor2)

uBarredDoor2::~uBarredDoor2() {
}

void uBarredDoor2::vf10(MtPropertyList* list) {
    uDoorBase::vf10(list);
}

void uBarredDoor2::vf3C() {
    uDoorBase::vf3C();
}

Unk004e8b24List uBarredDoor2::vf70() const {
    Unk004e8b24List list;
    list.begin = DAT_008b4110;
    list.end = DAT_008b4110 + 13;
    return list;
}

void uBarredDoor2::vf78() {
    uDoorBase::vf78();
}

} // namespace mercs
