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
    virtual const char* vf1C() const; // the file's extension
    virtual void vf20();
    virtual bool vf24();                 // probably fills it with default contents
    virtual bool vf28();                 // probably finishes loading, and says whether it did
    virtual bool vf2C(MtStream& stream); // probably loads the file
    // Slots the vtable has; nothing is known of these functions.
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C(); // probably frees what was loaded

    // Probably releases a loaded resource.
    void FUN_00697960();
    // Probably adds a reference to a loaded resource.
    void FUN_00697924();

    // The functions of the properties.
    const char* FUN_0071f9dc() const {
        return mPath;
    }
    void FUN_0069797c(const char* path);
    u32 FUN_0071f9d0() const;
    void FUN_00697940(u32 tag);
    u32 FUN_00697980() const;
    void FUN_0069798c(u32 state);
    u32 FUN_0071f9a0() const;
    void FUN_00697538(u32 quality);

    // The names are ours.
    u32 getState(u32 no) const {
        return (mState & (1 << no)) >> no;
    }
    bool isLoaded() const {
        return getState(0) || getState(4);
    }

    char mPath[0x40];
    s32 mRefCount;
    u32 mAttr;
    u32 mState : 8;
    u32 mQuality : 3;
    u32 mTag : 21; // set when the resource has been loaded, probably a serial number
    u32 mSize;
    u32 unk54;
    u64 mID;
};

// Releases the resource a pointer holds, if it holds one, and clears the pointer. The name is ours.
template <class T> inline void releaseResource(T*& resource) {
    if (resource) {
        resource->FUN_00697960();
        resource = 0;
    }
}

// Releases what a pointer holds and makes it hold another resource, adding a reference. The name is ours.
template <class T, class U> inline void setResource(T*& resource, U* value) {
    releaseResource(resource);
    resource = value;
    if (resource) {
        resource->FUN_00697924();
    }
}

#endif
