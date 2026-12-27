#ifndef ENGINE_C_AI_PACKET_H
#define ENGINE_C_AI_PACKET_H

#include "engine/MtPropertyList.h"
#include "engine/cAIObject.h"

// A named value in a list of packets.
class cAIPacket : public cAIObject {
    MT_CLASS(cAIPacket)

    virtual ~cAIPacket();
    virtual void vf10(MtPropertyList* list);

    cAIPacket();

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

#endif
