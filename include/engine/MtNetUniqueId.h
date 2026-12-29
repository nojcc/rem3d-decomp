#ifndef ENGINE_MT_NET_UNIQUE_ID_H
#define ENGINE_MT_NET_UNIQUE_ID_H

#include "engine/MtNetObject.h"

// Probably what tells one console or player of a network from another: a block of up to 64 bytes. The names of the
// members are ours.
class MtNetUniqueId : public MtNetObject {
    MT_CLASS(MtNetUniqueId)

    MtNetUniqueId();
    virtual ~MtNetUniqueId();

    void FUN_001c6c60(); // clears the buffer

    u8* mpData; // the names are ours
    u32 mCapacity;
    u32 mLength;
    u8 mData[0x40];
};

#endif
