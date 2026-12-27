#ifndef ENGINE_RING_BUFFER_H
#define ENGINE_RING_BUFFER_H

#include "engine/MtObject.h"

namespace nNetwork {

// Probably a buffer that is read at one end and written at the other.
class RingBuffer : public MtObject {
    MT_CLASS(RingBuffer)

    virtual ~RingBuffer();

    // How many bytes wait to be read; the top bit of a position is not part of it. The original adds
    // that bit before masking it off. The name is ours.
    bool isEmpty() const {
        return mReadPos == mWritePos;
    }
    u32 getSize() const {
        return (mWritePos - mReadPos + 0x80000000) & 0x7fffffff;
    }

    u32 unk4;
    u32 unk8;
    u32 mReadPos;  // the name is ours
    u32 mWritePos; // the name is ours
};

} // namespace nNetwork

#endif
