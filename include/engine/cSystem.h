#ifndef ENGINE_C_SYSTEM_H
#define ENGINE_C_SYSTEM_H

#include "engine/MtObject.h"
#include "engine/Unk00267658.h"

extern s8 DAT_008be744; // probably set when every system is shared between threads

// What MT_CLASS declares, written out: operator delete is not inline here. The systems that declare none of their own
// call it.
class cSystem : public MtObject {
  public:
    class MyDTI : public MtDTI {
      public:
        MyDTI(const char* name, const MtDTI* parent, u32 size, u32 id = 0, u32 attr = 0, u32 allocator = 0,
              u32 program = 0)
            : MtDTI(name, parent, size, id, attr, allocator, program) {
        }
        virtual MtObject* newInstance() const;
    };
    static MyDTI DTI;
    virtual const MtDTI* getDTI() const {
        return &DTI;
    }
    static void* operator new(size_t size) throw() {
        return DTI.getAllocator()->memAlloc(size, 16, DTI.mID);
    }
    static void operator delete(void* p);
    static void* operator new(size_t size, u32 align) throw();

    cSystem();
    virtual ~cSystem();
    virtual void vf10(MtPropertyList* list);
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20(); // arguments not known
    virtual void vf24(); // arguments not known

    // Probably enter and leave the critical section, if this system or every system is shared between threads.
    void FUN_0064eee4();
    void FUN_0064ef7c();

    Unk00267658 mCriticalSection;
    s8 unk10; // probably set for a system that several threads use
};

#endif
