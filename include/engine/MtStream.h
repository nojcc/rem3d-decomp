#ifndef ENGINE_MT_STREAM_H
#define ENGINE_MT_STREAM_H

#include "engine/MtObject.h"

// Probably the base of the engine's streams of bytes. What the virtual functions are said to do is what
// MtMemoryStream's versions of them do.
class MtStream : public MtObject {
    MT_CLASS(MtStream)

    virtual ~MtStream() {
    }
    virtual bool vf18(); // whether it can be read
    virtual bool vf1C(); // whether it can be written
    virtual void vf20(); // removed from every vtable in the image
    virtual void vf24();
    virtual u32 vf28();  // the position
    virtual void vf2C(); // removed from every vtable in the image
    virtual void vf30();
    virtual u32 vf34(void* dst, u32 size); // reads, and returns how much
    virtual u32 vf38(void* dst, u32 size); // probably another kind of read
    virtual void vf3C();
    virtual u32 vf40(const void* src, u32 size); // writes, and returns how much
    virtual void vf44();                         // removed from every vtable in the image
    virtual u32 vf48();                          // the length
    virtual u32 vf4C(s32 offset, u32 origin);    // moves the position, from origin 0 start, 1 current, 2 end
};

#endif
