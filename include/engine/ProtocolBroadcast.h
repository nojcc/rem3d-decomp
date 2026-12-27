#ifndef ENGINE_PROTOCOL_BROADCAST_H
#define ENGINE_PROTOCOL_BROADCAST_H

#include "engine/PacketQueue.h"
#include "engine/Protocol.h"
#include "engine/Unk00267658.h"

namespace nNetwork {

// Probably the protocol that sends to all: one queue that the eight indices share.
class ProtocolBroadcast : public Protocol {
    MT_CLASS(ProtocolBroadcast)

    // What the queue keeps for each packet. Only its size is known; the name is ours.
    struct Header {
        u32 unk0[4];
    };

    class Queue : public PacketQueue<Header> {
        MT_CLASS(Queue)

        Queue() : PacketQueue<Header>(0x100, 0x10000) {
        }
    };

    ProtocolBroadcast();
    virtual ~ProtocolBroadcast() {
        if (mpQueue) {
            delete mpQueue;
            mpQueue = 0;
        }
    }
    virtual void vf10(MtPropertyList* list);
    virtual void vf1C(s32 index) {
        if (!unk14[index]) {
            unk14[index] = true;
            if (++unk10 == 1) {
                mpQueue = new Queue;
            }
        }
    }
    virtual void vf20(s32 index);
    virtual void vf24(const void* data, u32 size, s32 index, u32 type, u32 priority);
    virtual u32 vf28(s32 index, Unk00672d34* packet);
    virtual u32 vf2C(s32 index) const {
        if (index != 8) {
            return 0;
        }
        return mpQueue ? mpQueue->getCount() : 0;
    }
    virtual u32 vf30(s32 index) const {
        if (index == 8 && mpQueue) {
            return mpQueue->getLength() + mpQueue->getCount() * 4;
        }
        return 0;
    }
    virtual void vf34(u32 arg0, Unk00678b94* packet);

    Queue* mpQueue;
    s32 unk10; // how many indices use the queue
    bool unk14[8];
    Unk00267658 unk1C;
};

} // namespace nNetwork

#endif
