#ifndef ENGINE_FLEX_BUFFER_H
#define ENGINE_FLEX_BUFFER_H

#include "engine/RingBuffer.h"

namespace nNetwork {

// A ring buffer made with two sizes; the second is probably the size it may grow to.
class FlexBuffer : public RingBuffer {
    MT_CLASS(FlexBuffer)

    FlexBuffer(u32 size, u32 maxSize);
    virtual ~FlexBuffer();

    u8 unk14[0x20];
};

} // namespace nNetwork

#endif
