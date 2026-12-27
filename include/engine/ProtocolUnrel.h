#ifndef ENGINE_PROTOCOL_UNREL_H
#define ENGINE_PROTOCOL_UNREL_H

#include "engine/PacketQueue.h"
#include "engine/Protocol.h"

#include <string.h>

namespace nNetwork {

// Probably the protocol that does not resend: a queue for each of eight indices.
class ProtocolUnrel : public Protocol {
    MT_CLASS(ProtocolUnrel)

    // What a queue keeps for each packet. Only its size is known; the name is ours.
    struct Header {
        u32 unk0[6];
    };

    class Queue : public PacketQueue<Header> {
        MT_CLASS(Queue)

        Queue();
        virtual void vf10(MtPropertyList* list);

        u32 mCutoff;
        f32 mRandom;
        u32 mQueueDelay;
        u32 mSmoothedSpace;
        u32 mTotal[16];
    };

    ProtocolUnrel() {
        memset(mpQueue, 0, sizeof(mpQueue));
    }
    virtual ~ProtocolUnrel() {
        for (u32 i = 0; i < 8; i++) {
            vf20(i);
        }
    }
    virtual void vf10(MtPropertyList* list);
    virtual void vf1C(s32 index);
    virtual void vf20(s32 index);
    virtual void vf24(const void* data, u32 size, s32 index, u32 arg3, u32 type);
    virtual void vf28();
    virtual u32 vf2C(s32 index) const {
        return mpQueue[index] ? mpQueue[index]->getCount() : 0;
    }
    virtual u32 vf30(s32 index) const {
        if (!mpQueue[index]) {
            return 0;
        }
        return mpQueue[index]->getLength() + mpQueue[index]->getCount() * 4;
    }
    virtual void vf34(u32 arg0, RingBuffer* buffer);

    Queue* mpQueue[8];
};

} // namespace nNetwork

#endif
