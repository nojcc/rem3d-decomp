#ifndef ENGINE_C_AI_PACKET_H
#define ENGINE_C_AI_PACKET_H

#include "engine/MtPropertyList.h"
#include "engine/cAIObject.h"

// What a new packet's value is set from.
extern MtProperty DAT_008f1bb8;

// A named value in a list of packets.
class cAIPacket : public cAIObject {
    MT_CLASS(cAIPacket)

    virtual ~cAIPacket();
    virtual void vf10(MtPropertyList* list);

    cAIPacket() {
        mParam = DAT_008f1bb8;
        mName = MtString("none");
        unlink();
    }
    // Takes the packet out of its chain. The name is ours.
    void unlink() {
        mpNextPacket = 0;
        mpPrevPacket = 0;
    }

    MtObject* mpNextPacket; // a cAIPacket
    MtObject* mpPrevPacket;
    MtString mName;
    MtProperty mParam; // the value; the name is ours
};

// A list of at most 32 packets.
class cAIPacketList : public cAIObject {
    MT_CLASS(cAIPacketList)

    virtual ~cAIPacketList();
    virtual void vf10(MtPropertyList* list);

    cAIPacketList() : mNumberOfPacket(0) {
    }

    u32 mNumberOfPacket;
    MtObject* mpList[32]; // each a cAIPacket
};

// A chain of packets, linked through the packets themselves.
class cAIPacketQueue : public cAIObject {
    MT_CLASS(cAIPacketQueue)

    virtual ~cAIPacketQueue();

    cAIPacketQueue() : unk4(0), unk8(0), unkC(false) {
    }

    cAIPacket* unk4; // the first packet
    cAIPacket* unk8; // probably the last
    bool unkC;       // the queue deletes its packets
};

#endif
