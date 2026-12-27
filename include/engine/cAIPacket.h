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

#endif
