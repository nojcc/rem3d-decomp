#ifndef ENGINE_PROTOCOL_HYBRID_H
#define ENGINE_PROTOCOL_HYBRID_H

#include "engine/PacketQueue.h"
#include "engine/Protocol.h"
#include "engine/Unk00267658.h"

#include <string.h>

namespace nNetwork {

// Probably the protocol that resends some of its packets: a queue for each of eight indices.
class ProtocolHybrid : public Protocol {
    MT_CLASS(ProtocolHybrid)

    // What a queue keeps for each packet. Only its size is known; the name is ours.
    struct Header {
        u32 unk0[16];
    };

    class Queue : public PacketQueue<Header> {
        MT_CLASS(Queue)

        Queue();
        virtual void vf10(MtPropertyList* list);
        void FUN_00675368(); // probably updates the averages

        u16 mSendSequence;
        u16 mRecvSequence;
        u8 unk10;
        u8 unk11;
        u32 unk14;
        u64 unk18;
        u32 mCutoff;
        f32 mRandom;
        u32 mQueueDelay;
        u32 mSmoothedSpace;
        u32 mSmoothedUnrel;
        u32 mTotal[16];
        u32 unk74[32];
        u32 unkF4;
        u32 mRttQ1;
        u32 mRttQ2;
        u32 mRttQ3;
        u32 mRtt;
        u8 unk108;
        Unk00267658 unk10C;
    };

    // A block for each queue. The name is ours.
    struct Unk2C {
        Unk2C();

        void* unk0;
        u32 unk4;
    };

    ProtocolHybrid() {
        memset(mpQueue, 0, sizeof(mpQueue));
    }
    virtual ~ProtocolHybrid() {
        for (u32 i = 0; i < 8; i++) {
            vf20(i);
        }
    }
    virtual void vf10(MtPropertyList* list);
    virtual void vf18();
    virtual void vf1C(s32 index);
    virtual void vf20(s32 index);
    virtual void vf24(const void* data, u32 size, s32 index, u32 type, u32 priority);
    virtual u32 vf28(s32 index, Unk00672d34* packet);
    virtual u32 vf2C(s32 index) const {
        if (index >= 8 || !mpQueue[index]) {
            return 0;
        }
        return mpQueue[index]->getCount();
    }
    virtual u32 vf30(s32 index) const {
        if (index >= 8 || !mpQueue[index]) {
            return 0;
        }
        const Queue* queue = mpQueue[index];
        if (queue->getLength() == 0 && queue->unk10) {
            return 10;
        }
        return queue->getLength() + queue->getCount() * 10;
    }
    virtual void vf34(u32 arg0, Unk00678b94* packet);

    Queue* mpQueue[8];
    Unk2C unk2C[8];
};

} // namespace nNetwork

#endif
