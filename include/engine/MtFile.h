#ifndef ENGINE_MT_FILE_H
#define ENGINE_MT_FILE_H

#include "engine/MtObject.h"

// Probably a file. Only what MtFileStream calls is known of the virtual functions: what each is said to do is
// taken from the MtFileStream function that forwards to it.
class MtFile : public MtObject {
    MT_CLASS(MtFile)

    // With a path it also opens the file. In the mode, bit 0 asks to read and bit 1 to write.
    MtFile(const char* path = 0, u32 mode = 0);
    virtual ~MtFile();
    virtual void vf18();
    virtual void vf1C();                   // closes it
    virtual u32 vf20(void* dst, u32 size); // reads
    virtual u32 vf24(void* dst, u32 size);
    virtual void vf28();
    virtual u32 vf2C(const void* src, u32 size); // writes
    virtual u32 vf30(s32 offset, u32 origin);    // moves the position, from origin 1 start, 2 current, 3 end
    virtual u32 vf34();                          // the position
    virtual u32 vf38();                          // the length
    virtual void vf3C();
    virtual bool vf40(); // whether it can be read
    virtual bool vf44(); // whether it can be written
    virtual void vf48();

    // Probably opens the file of that path, and says whether it did.
    bool FUN_006101ec(const char* path, u32 mode);

    char unk04[0x130];
};

#endif
