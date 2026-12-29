// The file's static initialiser is not written yet.
#include "engine/MtAllocator.h"
#include "engine/ProtocolUnrel.h"
#include "engine/ProtocolHybrid.h"
#include "engine/ProtocolBroadcast.h"
#include "engine/Unk0066de50.h"
#include "engine/Unk008be7f0.h"
#include "engine/Unk0071f298.h"

#include <string.h>

namespace nNetwork {

MtObject* Protocol::MyDTI::newInstance() const {
    return 0;
}

void Protocol::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "Protocol", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mId", &mId, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mMode", &mMode, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
}

MT_NEW_INSTANCE(ProtocolUnrel)

void ProtocolUnrel::vf10(MtPropertyList* list) {
    Protocol::vf10(list);
    list->FUN_002234b8(MtProperty(this, "ProtocolUnrel", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mpQueue", reinterpret_cast<MtObject**>(mpQueue), MtProperty::ATTR_ARRAY, 8));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
}

void ProtocolUnrel::vf1C(s32 index) {
    if (!mpQueue[index]) {
        mpQueue[index] = new Queue;
    }
}

void ProtocolUnrel::vf20(s32 index) {
    if (mpQueue[index]) {
        delete mpQueue[index];
        mpQueue[index] = 0;
    }
}

bool ProtocolUnrel::vf24(const void* data, u32 size, s32 index, u32 type, u32 priority) {
    if (!mpQueue[index]) {
        return false;
    }
    Header header;
    header.mType = type;
    header.mSize = size;
    header.mTime = DAT_00916338.FUN_0071f298();
    header.mPriority = priority;
    bool queued = mpQueue[index]->push(data, header);
    if (queued) {
        mpQueue[index]->mTotal[header.mPriority] += header.mSize + 4;
    }
    return queued;
}

u32 ProtocolUnrel::vf28(s32 index, Unk00672d34* packet) {
    Queue* queue = mpQueue[index];
    if (!queue) {
        return 0;
    }
    queue->mSmoothedSpace = (packet->vf1C() + queue->mSmoothedSpace * 9) / 10;
    if (queue->mpData->isEmpty()) {
        return 0;
    }

    // The priorities from the last down that fit into the space are sent whole, the one that does not is sent in
    // part, and those below it are dropped.
    u32 space = queue->mSmoothedSpace;
    u32 cutoff = 0;
    u32 priority = 15;
    for (s32 i = 1; i < 16; i++) {
        priority--;
        if (queue->mTotal[priority] > space) {
            cutoff = priority;
            queue->mRandom = 1.0f - static_cast<f32>(space) / static_cast<f32>(queue->mTotal[priority]);
            break;
        }
        if (priority != 0) {
            space -= queue->mTotal[priority];
        } else {
            queue->mRandom = 0.0f;
        }
    }
    queue->mCutoff = cutoff;

    u32 count = 0;
    while (!queue->mpData->isEmpty() && queue->getNextLength() < packet->vf1C()) {
        u8 data[0x800];
        Header header;
        header.mSize = sizeof(data);
        queue->pop(header, data);
        queue->mTotal[header.mPriority] -= header.mSize + 4;

        PacketHead head;
        head.mSize = FUN_00222d34(header.mSize + 4);
        head.mProtocol = mId;
        head.mType = header.mType;
        if (header.mPriority & 0x20) {
            head.unk3 = 1;
        } else {
            head.unk3 = 0;
        }
        if (header.mPriority < queue->mCutoff) {
            continue;
        }
        if (header.mPriority == queue->mCutoff && queue->mRandom != 0.0f &&
            DAT_0090dc70.FUN_0066dd6c() * (1.0f / 4294967296.0f) < queue->mRandom) {
            continue;
        }
        packet->vf28(&head, sizeof(head), false);
        if (head.unk3 & 1) {
            packet->vf28(data, header.mSize, true);
        } else {
            packet->vf28(data, header.mSize, false);
        }
        count++;
    }

    {
        Header next;
        if (queue->peek(next, 0)) {
            queue->mQueueDelay = DAT_00916338.FUN_0071f298() - next.mTime;
        } else {
            queue->mQueueDelay = 0;
            queue->mCutoff = 0;
        }
    }
    return count;
}

#ifdef NON_MATCHING
// 140 bytes against 144: the original loads the pointer to what takes the packet before the call's other
// arguments, and gives the size and the type each other's registers.
void ProtocolUnrel::vf34(u32 arg0, Unk00678b94* packet) {
    const PacketHead* head = static_cast<const PacketHead*>(packet->FUN_00678b94(sizeof(PacketHead)));
    s32 size = FUN_00222d68(head->mSize) - 4;
    u32 type = head->mType;
    if (head->unk3 & 1) {
        const void* data = packet->FUN_00678dbc(size);
        if (data) {
            DAT_008be7f0->FUN_00693194(type, arg0, data, size);
        }
    } else {
        const void* data = packet->FUN_00678b94(size);
        if (data) {
            DAT_008be7f0->FUN_00693194(type, arg0, data, size);
        }
    }
}
#endif

MT_NEW_INSTANCE(ProtocolUnrel::Queue)

ProtocolUnrel::Queue::Queue() : PacketQueue<Header>(0x400, 0x10000) {
    mCutoff = mQueueDelay = 0;
    mRandom = 0.0f;
    mSmoothedSpace = 0x100;
    memset(mTotal, 0, sizeof(u32) * 15); // the last total is left as it is
}

void ProtocolUnrel::Queue::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mCutoff", &mCutoff));
    list->FUN_002234b8(MtProperty(this, "mRandom", &mRandom));
    list->FUN_002234b8(MtProperty(this, "mQueueDelay", &mQueueDelay));
    list->FUN_002234b8(MtProperty(this, "mSmoothedSpace", &mSmoothedSpace));
    list->FUN_002234b8(MtProperty(this, "mTotal", mTotal, MtProperty::ATTR_ARRAY, 16));
}

MT_NEW_INSTANCE(ProtocolHybrid)

void ProtocolHybrid::vf10(MtPropertyList* list) {
    Protocol::vf10(list);
    list->FUN_002234b8(MtProperty(this, "Queue", MtProperty::TYPE_GROUP));
    list->FUN_002234b8(MtProperty(this, "mpQueue", reinterpret_cast<MtObject**>(mpQueue), MtProperty::ATTR_ARRAY, 8));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
}

void ProtocolHybrid::vf18() {
    for (u32 i = 0; i < 8; i++) {
        if (mpQueue[i]) {
            mpQueue[i]->FUN_00675368();
        }
    }
}

void ProtocolHybrid::vf1C(s32 index) {
    if (!mpQueue[index]) {
        mpQueue[index] = new Queue;
    }
}

void ProtocolHybrid::vf20(s32 index) {
    if (mpQueue[index]) {
        delete mpQueue[index];
        mpQueue[index] = 0;
    }
    Unk2C& block = unk2C[index];
    if (block.unk0) {
        DAT_008ee120[6]->memFree(block.unk0);
        block.unk0 = 0;
        block.unk4 = 0;
    }
}

ProtocolHybrid::Unk2C::Unk2C() : unk0(0), unk4(0) {
}

MT_NEW_INSTANCE(ProtocolHybrid::Queue)

void ProtocolHybrid::Queue::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mSendSequence", &mSendSequence));
    list->FUN_002234b8(MtProperty(this, "mRecvSequence", &mRecvSequence));
    list->FUN_002234b8(MtProperty(this, "mCutoff", &mCutoff));
    list->FUN_002234b8(MtProperty(this, "mRandom", &mRandom));
    list->FUN_002234b8(MtProperty(this, "mQueueDelay", &mQueueDelay));
    list->FUN_002234b8(MtProperty(this, "mSmoothedSpace", &mSmoothedSpace));
    list->FUN_002234b8(MtProperty(this, "mSmoothedUnrel", &mSmoothedUnrel));
    list->FUN_002234b8(MtProperty(this, "mRttQ1", &mRttQ1));
    list->FUN_002234b8(MtProperty(this, "mRttQ2", &mRttQ2));
    list->FUN_002234b8(MtProperty(this, "mRttQ3", &mRttQ3));
    list->FUN_002234b8(MtProperty(this, "mRtt", &mRtt));
    list->FUN_002234b8(MtProperty(this, "mTotal", mTotal, MtProperty::ATTR_ARRAY, 16));
}

void ProtocolBroadcast::vf10(MtPropertyList* list) {
    Protocol::vf10(list);
    list->FUN_002234b8(MtProperty(this, "ProtocolBroadcast", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mpQueue", reinterpret_cast<MtObject**>(&mpQueue)));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
}

#ifdef NON_MATCHING
// Close: the original's return for the guards stands before the loop and not after its first jump, and it reads mId
// a little earlier, so that the packet's front is put together in other registers.
u32 ProtocolBroadcast::vf28(s32 index, Unk00672d34* packet) {
    if (index != 8) {
        return 0;
    }
    Queue* queue = mpQueue;
    if (!queue || queue->isEmpty()) {
        return 0;
    }
    u32 count = 0;
    while (!queue->mpData->isEmpty() && static_cast<u32>(queue->getPacketSize(0) + 4) < packet->vf1C()) {
        u8 data[0x400];
        Header header;
        header.mSize = sizeof(data);
        queue->take(header, data);

        PacketHead head;
        head.mSize = FUN_00222d34(header.mSize + 4);
        head.mProtocol = mId;
        head.mType = header.mType;
        head.unk3 = header.mFrom;
        packet->vf28(&head, sizeof(head), false);
        packet->vf28(data, header.mSize, false);
        count++;
    }
    return count;
}
#endif

#ifdef NON_MATCHING
// 104 bytes against 108: as ProtocolUnrel::vf34, the original loads the manager's pointer into ip before the call's
// other arguments.
void ProtocolBroadcast::vf34(u32 arg0, Unk00678b94* packet) {
    const PacketHead* head = static_cast<const PacketHead*>(packet->FUN_00678b94(sizeof(PacketHead)));
    s32 size = FUN_00222d68(head->mSize) - 4;
    u32 type = head->mType;
    u32 from = head->unk3;
    const void* data = packet->FUN_00678b94(size);
    if (data) {
        DAT_008be7f0->FUN_00693194(type, from, data, size);
    }
}
#endif

void ProtocolBroadcast::vf20(s32 index) {
    if (unk14[index]) {
        unk14[index] = false;
        if (--unk10 == 0 && mpQueue) {
            delete mpQueue;
            mpQueue = 0;
        }
    }
}

} // namespace nNetwork
