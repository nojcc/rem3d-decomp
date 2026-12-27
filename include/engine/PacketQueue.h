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

    // Queues a packet's bytes and its header, if both buffers have room. The names of these five are ours.
    bool push(const void* data, Header& header) {
        header.mPosition = mpData->mWritePos;
        if (!mpData->FUN_006718c4(mpData->getSize() + header.mSize)) {
            return false;
        }
        if (!mpHeader->FUN_006718c4(mpHeader->getSize() + sizeof(Header))) {
            return false;
        }
        mpData->FUN_0067177c(data, header.mSize);
        mpHeader->FUN_0067177c(&header, sizeof(Header));
        return true;
    }
    // The header of a packet that waits, counted from the first.
    bool peek(Header& header, u32 index) {
        if (index < getCount()) {
            mpHeader->FUN_006716ec(&header, sizeof(Header), index * sizeof(Header));
            return true;
        }
        return false;
    }
    s32 getPacketSize(u32 index) {
        if (index < getCount()) {
            Header header;
            mpHeader->FUN_006716ec(&header, sizeof(Header), index * sizeof(Header));
            return header.mSize;
        }
        return -1;
    }
    // The bytes that the first packet takes where it is sent: its own and four in front.
    u32 getNextLength() {
        Header header;
        peek(header, 0);
        return header.mSize + 4;
    }
    // Takes the first packet. header.mSize says how many bytes data has room for.
    bool pop(Header& header, void* data) {
        s32 size = getPacketSize(0);
        if (size >= 0 && static_cast<s32>(header.mSize) >= size) {
            mpHeader->FUN_00671828(&header, sizeof(Header));
            mpData->FUN_00671828(data, header.mSize);
            return true;
        }
        return false;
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
