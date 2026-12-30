#ifndef ENGINE_MT_OBJECT_H
#define ENGINE_MT_OBJECT_H

#include "engine/MtDTI.h"

class MtPropertyList;

// The root of the engine's classes.
class MtObject {
  public:
    static void* operator new(size_t size) throw();
    static void operator delete(void* p);
    static void* operator new[](size_t size) throw(); // not written
    static void operator delete[](void* p);           // not written; calls the same allocator

    virtual ~MtObject() {
    }
    // The original has zero in the slot of vf08: nothing is known of its body. Declared inline,
    // without one, so that it is not the key function, which would move the vtable.
    inline virtual void vf08();
    virtual bool vf0C() const {
        return true;
    }
    virtual void vf10(MtPropertyList* list); // declares the class's properties
    virtual const MtDTI* getDTI() const {
        return &DTI;
    }

    // Whether the object's class is type or derives from it.
    bool FUN_0071b9a0(const MtDTI& type) const;
    // This object if its class is type or derives from it, else null.
    MtObject* FUN_0066dba0(const MtDTI& type);

    class MyDTI : public MtDTI {
      public:
        MyDTI(const char* name, const MtDTI* parent, u32 size, u32 id = 0, u32 attr = 0, u32 allocator = 0,
              u32 program = 0)
            : MtDTI(name, parent, size, id, attr, allocator, program) {
        }
        virtual MtObject* newInstance() const;
    };
    static MyDTI DTI;
};

// Whether the object is of the type, and the object as that type if it is; the names are ours.
template <class T> inline bool isA(const MtObject* object) {
    return object->getDTI()->isKindOf(T::DTI);
}

template <class T> inline T* toClass(MtObject* object) {
    if (isA<T>(object)) {
        return static_cast<T*>(object);
    }
    return 0;
}

#include "engine/MtAllocator.h"

inline void* MtObject::operator new(size_t size) throw() {
    return DAT_008ee120[1]->memAlloc(size, 16);
}

inline void MtObject::operator delete(void* p) {
    DAT_008ee120[1]->memFree(p);
}

#endif
