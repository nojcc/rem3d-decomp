// The file's static initialiser is not written yet.
#include "engine/MtAllocator.h"
#include "engine/ProtocolUnrel.h"
#include "engine/ProtocolHybrid.h"
#include "engine/ProtocolBroadcast.h"

#include <string.h>

namespace nNetwork {

MtObject* Protocol::MyDTI::newInstance() const {
    return 0;
}

void Protocol::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "Protocol", MtProperty::TYPE_GROUP, 4));
    list->FUN_002234b8(MtProperty(this, "mId", &mId, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mMode", &mMode, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
}

MT_NEW_INSTANCE(ProtocolUnrel)

void ProtocolUnrel::vf10(MtPropertyList* list) {
    Protocol::vf10(list);
    list->FUN_002234b8(MtProperty(this, "ProtocolUnrel", MtProperty::TYPE_GROUP, 4));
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
    list->FUN_002234b8(MtProperty(this, "ProtocolBroadcast", MtProperty::TYPE_GROUP, 4));
    list->FUN_002234b8(MtProperty(this, "mpQueue", reinterpret_cast<MtObject**>(&mpQueue)));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
}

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
