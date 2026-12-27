#ifndef ENGINE_PROTOCOL_H
#define ENGINE_PROTOCOL_H

#include "engine/MtPropertyList.h"
#include "engine/RingBuffer.h"

namespace nNetwork {

// The base of the ways a session's packets are sent, each with its queues by index.
class Protocol : public MtObject {
    MT_CLASS(Protocol)

    Protocol() : mId(-1), mMode(1) {
    }
    virtual ~Protocol() {
    }
    virtual void vf10(MtPropertyList* list);
    virtual void vf18() {
    }
    virtual void vf1C(s32 index) = 0;                                                 // makes the queue
    virtual void vf20(s32 index) = 0;                                                 // releases it
    virtual void vf24(const void* data, u32 size, s32 index, u32 arg3, u32 type) = 0; // queues a packet to send
    virtual void vf28() = 0;
    virtual u32 vf2C(s32 index) const = 0;               // the number of packets in the queue
    virtual u32 vf30(s32 index) const = 0;               // the bytes that they take
    virtual void vf34(u32 arg0, RingBuffer* buffer) = 0; // receives a packet

    s32 mId;
    s32 mMode;
};

} // namespace nNetwork

#endif
