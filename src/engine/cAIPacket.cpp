#include "engine/cAIPacket.h"

MT_NEW_INSTANCE(cAIPacketList)
MT_NEW_INSTANCE(cAIPacketQueue)

cAIPacket::~cAIPacket() {
}

#ifdef NON_MATCHING
// The file's table of constants is not the original's until the other classes of its source file
// are here: cAIPacketList, cAIPacketQueue, cAIGraph, cAIAStar, cAITreeBase and cAIQuadTree. The
// original also calls FUN_002234b8, which is inlined while the file has so few calls of it.
void cAIPacket::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mName", &mName));
    list->FUN_002234b8(mParam);
    list->FUN_002234b8(MtProperty(this, "mpNextPacket", &mpNextPacket, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "mpPrevPacket", &mpPrevPacket, MtProperty::ATTR_GROUP));
}
#endif

cAIPacketList::~cAIPacketList() {
}

#ifdef NON_MATCHING
void cAIPacketList::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mNumberOfPacket", &mNumberOfPacket));
    list->FUN_002234b8(MtProperty(this, "mpList", mpList, MtProperty::ATTR_ARRAY, 32));
}
#endif

cAIPacketQueue::~cAIPacketQueue() {
    cAIPacket* next = unk4;
    while (next) {
        cAIPacket* packet = next;
        next = static_cast<cAIPacket*>(packet->mpNextPacket);
        if (unkC) {
            delete packet;
        } else {
            packet->unlink();
        }
    }
    unk4 = 0;
    unk8 = 0;
}
