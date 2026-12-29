#ifndef ENGINE_MT_MEMORY_STREAM_H
#define ENGINE_MT_MEMORY_STREAM_H

#include "engine/MtStream.h"

// A stream over a block of memory, its own or one it is given. The names of the members are ours.
class MtMemoryStream : public MtStream {
    MT_CLASS(MtMemoryStream)

    // The bits of mMode.
    enum Mode {
        MODE_READ = 0x01,
        MODE_WRITE = 0x02,
        MODE_GROW = 0x04, // the block is the stream's own and grows as it is written
        MODE_DEFAULT = MODE_WRITE | MODE_GROW
    };

    // Over a block that the stream is given.
    MtMemoryStream(void* buffer, u32 size, u32 mode);
    // With a block of its own.
    MtMemoryStream(u32 size = 0x1000, u32 mode = MODE_DEFAULT, MtAllocator* allocator = 0);
    virtual ~MtMemoryStream();

    virtual bool vf18();
    virtual bool vf1C();
    virtual u32 vf28();
    virtual void vf30();
    virtual u32 vf34(void* dst, u32 size);
    virtual u32 vf38(void* dst, u32 size);
    virtual u32 vf40(const void* src, u32 size);
    virtual u32 vf48();
    virtual u32 vf4C(s32 offset, u32 origin);
    virtual void vf50();  // removed from the vtable in the image
    virtual void* vf54(); // the block

    u8* mpBuffer;
    u32 mPos;
    u32 mSize;
    u32 mMode;
    MtAllocator* mpAllocator;
};

#endif
