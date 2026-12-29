#ifndef ENGINE_MT_FILE_STREAM_H
#define ENGINE_MT_FILE_STREAM_H

#include "engine/MtStream.h"

class MtFile;

// A stream over a file. Its functions call the file's, and do nothing without one. The names of the members are ours.
class MtFileStream : public MtStream {
    MT_CLASS(MtFileStream)

    MtFileStream();
    MtFileStream(MtFile* file);
    virtual ~MtFileStream();
    virtual bool vf18();
    virtual bool vf1C();
    virtual void vf24();
    virtual u32 vf28();
    virtual void vf2C(); // closes the file and lets go of it
    virtual void vf30();
    virtual u32 vf34(void* dst, u32 size);
    virtual u32 vf38(void* dst, u32 size);
    virtual void vf3C();
    virtual u32 vf40(const void* src, u32 size);
    virtual u32 vf48();
    virtual u32 vf4C(s32 offset, u32 origin);
    // Slots the vtable has; nothing is known of these functions.
    virtual void vf50();
    virtual void vf54();

    MtFile* mpFile;
};

#endif
