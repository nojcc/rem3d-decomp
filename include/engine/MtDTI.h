#ifndef ENGINE_MT_DTI_H
#define ENGINE_MT_DTI_H

#include "types.h"

class MtAllocator;
class MtObject;

extern bool DAT_008b6550; // set once the registration tree is sorted
// The running program: 1 in The Mercenaries, 2 in the Revelations demo.
extern u32 DAT_008b6554;

// A class registration. Each registered class has one, in a tree that follows inheritance. The names of the members are
// ours.
class MtDTI {
  public:
    MtDTI(const char* name, const MtDTI* parent, u32 size, u32 id, u32 attr, u32 allocator, u32 program);
    MtDTI(const MtDTI& other);
    virtual ~MtDTI() {
    }
    virtual MtObject* newInstance() const;

    MtAllocator* FUN_008048e0() const;
    const char* getName() const {
        return mName;
    }

    // Sorts the whole tree by class name, once.
    static void FUN_00478ca4();
    // Sorts the children of this registration and theirs.
    void FUN_00478d7c();

    // The number made from the class's name. The name of the function is ours.
    u32 getID() const {
        return mID;
    }
    // Whether this registration stands for the class that type registers, in the running program.
    bool isSame(const MtDTI& type) const {
        if ((unk20 == 0 || unk20 == DAT_008b6554) && mName == type.mName) {
            return true;
        }
        return false;
    }

    // Whether this class is type or derives from it. Forced: the image inlines it eight times in one function
    // (0x3e055c), where the compiler, left alone, calls it from the sixth use in a file on.
    __forceinline bool isKindOf(const MtDTI& type) const {
        if (isSame(type)) {
            return true;
        }
        for (const MtDTI* dti = mpParent; dti; dti = dti->mpParent) {
            if (dti->isSame(type)) {
                return true;
            }
        }
        return false;
    }

    const char* mName;
    MtDTI* mpNext;
    MtDTI* mpChild;
    MtDTI* mpParent;
    MtDTI* mpLink; // the next one with the same hash
    u32 mSize : 23;
    u32 mAllocator : 6;
    u32 mAttr : 3;
    u32 mID;
    u32 unk20; // the program that registered the class, 0 for both
};

// The registration of T, for naming a parent.
template <class T> inline const MtDTI* dtiOf() {
    return &T::DTI;
}

extern MtDTI DAT_008e5258; // the parent of registrations that name none

// Finds the registration of that name at root or below it.
MtDTI* FUN_008092d8(const char* name, MtDTI* root);
MtDTI* FUN_00478c4c(u32 id);
u32 FUN_00478bfc(const char* str, u32 crc);

// What a registered class declares: its registration, the factory it holds, and allocation through the allocator
// the registration names. MT_NEW_INSTANCE defines the factory. The allocation with an explicit alignment is not
// inline in the image; MT_ALIGNED_NEW defines it for a class that has it.
// MT_CLASS_COMMON is the part without DTI and operator delete, for a class whose delete is not inline.
#define MT_CLASS_COMMON                                                                                     \
  public:                                                                                                   \
    class MyDTI : public MtDTI {                                                                            \
      public:                                                                                               \
        MyDTI(const char* name, const MtDTI* parent, u32 size, u32 id = 0, u32 attr = 0, u32 allocator = 0, \
              u32 program = 0)                                                                              \
            : MtDTI(name, parent, size, id, attr, allocator, program) {                                     \
        }                                                                                                   \
        virtual MtObject* newInstance() const;                                                              \
    };                                                                                                      \
    virtual const MtDTI* getDTI() const {                                                                   \
        return &DTI;                                                                                        \
    }                                                                                                       \
    static void* operator new(size_t size) throw() {                                                        \
        return DTI.FUN_008048e0()->memAlloc(size, 16, DTI.mID);                                             \
    }                                                                                                       \
    static void* operator new(size_t size, u32 align) throw()

#define MT_CLASS(T)                        \
    MT_CLASS_COMMON;                       \
    static MyDTI DTI;                      \
    static void operator delete(void* p) { \
        DTI.FUN_008048e0()->memFree(p);    \
    }

// Allocation and release of an array of a registered class, for those that declare them.
#define MT_ARRAY_NEW                                            \
    static void* operator new[](size_t size) throw() {          \
        return DTI.FUN_008048e0()->memAlloc(size, 16, DTI.mID); \
    }

#define MT_ARRAY_DELETE                      \
    static void operator delete[](void* p) { \
        DTI.FUN_008048e0()->memFree(p);      \
    }

// The same allocation for an array, and its release, for a class that has them out of line.
#define MT_ALIGNED_ARRAY_NEW(T)                                    \
    void* T::operator new[](size_t size, u32 align) throw() {      \
        return DTI.FUN_008048e0()->memAlloc(size, align, DTI.mID); \
    }

#define MT_ARRAY_DELETE_OUT_OF_LINE(T)   \
    void T::operator delete[](void* p) { \
        DTI.FUN_008048e0()->memFree(p);  \
    }

#define MT_NEW_INSTANCE(T)                    \
    MtObject* T::MyDTI::newInstance() const { \
        return new T;                         \
    }

// The same for a class whose factory passes arguments to the constructor.
#define MT_NEW_INSTANCE_ARGS(T, args)         \
    MtObject* T::MyDTI::newInstance() const { \
        return new T args;                    \
    }

#define MT_ALIGNED_NEW(T)                                          \
    void* T::operator new(size_t size, u32 align) throw() {        \
        return DTI.FUN_008048e0()->memAlloc(size, align, DTI.mID); \
    }

#endif
