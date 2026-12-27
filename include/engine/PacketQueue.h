#ifndef ENGINE_PACKET_QUEUE_H
#define ENGINE_PACKET_QUEUE_H

#include "engine/FlexBuffer.h"
#include "engine/MtPropertyList.h"
#include "engine/QueueBase.h"

namespace nNetwork {

// The two buffers of a protocol's queue: the packets' bytes, and one Header for each packet. It registers no class,
// so its name and its members' names are ours.
template <class Header> class PacketQueue : public QueueBase {
  public:
    PacketQueue(u32 size, u32 maxSize)
        : mpData(new(16) FlexBuffer(size, maxSize)),
          mpHeader(new(16) FlexBuffer(0x40 * sizeof(Header), 0x4000 * sizeof(Header))) {
    }
    virtual ~PacketQueue() {
        if (mpData) {
            delete mpData;
            mpData = 0;
        }
        if (mpHeader) {
            delete mpHeader;
            mpHeader = 0;
        }
    }
    // Not matched yet, so its three copies are not placed.
    virtual void vf10(MtPropertyList* list) {
        list->FUN_002234b8(countProperty("Count", static_cast<Getter>(&PacketQueue::getCount)));
        list->FUN_002234b8(countProperty("Length", static_cast<Getter>(&PacketQueue::getLength)));
    }

    u32 getCount() const {
        return mpHeader->getSize() / sizeof(Header);
    }
    u32 getLength() const {
        return mpData->getSize();
    }

    FlexBuffer* mpData;
    FlexBuffer* mpHeader;
};

} // namespace nNetwork

#endif
