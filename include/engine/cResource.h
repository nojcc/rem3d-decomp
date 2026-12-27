#ifndef ENGINE_C_RESOURCE_H
#define ENGINE_C_RESOURCE_H

#include "engine/MtObject.h"

class MtStream;

// The base of everything loaded from a file.
class cResource : public MtObject {
    MT_CLASS(cResource)

    cResource();
    virtual ~cResource();
    virtual void vf10(MtPropertyList* list);
    virtual void vf18();
    virtual const char* getExt() const; // the file's extension
    virtual void vf20();
    virtual bool vf24(); // probably fills it with default contents
    virtual void vf28();
    virtual bool vf2C(MtStream& stream); // probably loads the file

    char mPath[0x40];
    s32 mRefCount;
    u32 mAttr;
    u32 mState : 8;
    u32 mTag : 24;
    u32 mSize;
    u32 unk54;
    u64 mID;
};

// Probably releases a loaded resource.
void FUN_00697960(cResource* res);

// Probably adds a reference to a loaded resource.
void FUN_00697924(cResource* res);

#endif
