#ifndef ENGINE_PROTOCOL_H
#define ENGINE_PROTOCOL_H

#include "engine/MtPropertyList.h"
#include "engine/Unk00672d34.h"
#include "engine/Unk00678b94.h"

namespace nNetwork {

// What goes before each packet that is sent. The names are ours.
struct PacketHead {
    u16 mSize; // with the four bytes of this, in network order
    u8 mType : 4;
    u8 mProtocol : 4;
    u8 unk3;
};

// Turn a 16-bit number around, from the machine's order to the network's and back. Not inline.
u16 FUN_00222d34(u16 value);
u16 FUN_00222d68(u16 value);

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
    virtual void vf1C(s32 index) = 0;                                                     // makes the queue
    virtual void vf20(s32 index) = 0;                                                     // releases it
    virtual bool vf24(const void* data, u32 size, s32 index, u32 type, u32 priority) = 0; // queues a packet, if it can
    virtual u32 vf28(s32 index, Unk00672d34* packet) = 0; // writes what is queued, and returns the count
    virtual u32 vf2C(s32 index) const = 0;                // the number of packets in the queue
    virtual u32 vf30(s32 index) const = 0;                // the bytes that they take
    virtual void vf34(u32 arg0, Unk00678b94* packet) = 0; // receives a packet

    s32 mId;
    s32 mMode;
};

} // namespace nNetwork

#endif
