#ifndef ENGINE_PROTOCOL_BROADCAST_H
#define ENGINE_PROTOCOL_BROADCAST_H

#include "engine/PacketQueue.h"
#include "engine/Protocol.h"
#include "engine/Unk00267658.h"

namespace nNetwork {

// Probably the protocol that sends to all: one queue that the eight indices share.
class ProtocolBroadcast : public Protocol {
    MT_CLASS(ProtocolBroadcast)

    // What the queue keeps for each packet. The names are ours.
    struct Header {
        u32 mSize;
        u32 mPosition; // where its bytes were written
        u32 mType;     // sent in the packet's front
        u32 mFrom;     // the number of the player who sends it
    };

    class Queue : public PacketQueue<Header> {
        MT_CLASS(Queue)

        Queue() : PacketQueue<Header>(0x100, 0x10000) {
        }

        bool isEmpty() const {
            return mpData->isEmpty();
        }
        // Takes the first packet, if data's header.mSize bytes hold it; else leaves it, with header.mSize 0. The
        // names of these two are ours.
        void take(Header& header, void* data) {
            if (!isEmpty()) {
                Header next;
                mpHeader->FUN_006716ec(&next, sizeof(Header), 0);
                if (header.mSize < next.mSize) {
                    header.mSize = 0;
                } else {
                    mpHeader->FUN_00671828(0, sizeof(Header));
                    header = next;
                    mpData->FUN_00671828(data, next.mSize);
                }
            } else {
                header.mSize = 0;
            }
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
    virtual bool vf24(const void* data, u32 size, s32 index, u32 type, u32 priority);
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
