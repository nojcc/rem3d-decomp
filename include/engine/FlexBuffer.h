#ifndef ENGINE_FLEX_BUFFER_H
#define ENGINE_FLEX_BUFFER_H

#include "engine/RingBuffer.h"

namespace nNetwork {

// A ring buffer made with two sizes; the second is probably the size it may grow to.
class FlexBuffer : public RingBuffer {
    MT_CLASS(FlexBuffer)

    FlexBuffer(u32 size, u32 maxSize);
    virtual ~FlexBuffer();

    // None of these is inline.
    void FUN_006716ec(void* data, u32 size, u32 offset); // copies bytes that wait, without taking them
    void FUN_0067177c(const void* data, u32 size);       // writes
    void FUN_00671828(void* data, u32 size);             // reads
    bool FUN_006718c4(u32 size);                         // makes room for that many, if it may

    u8 unk14[0x20];
};

} // namespace nNetwork

#endif
