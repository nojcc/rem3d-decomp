#ifndef ENGINE_QUEUE_BASE_H
#define ENGINE_QUEUE_BASE_H

#include "engine/MtAllocator.h"
#include "engine/MtObject.h"
#include "engine/MtPropertyList.h"

namespace nNetwork {

// The registered base of the protocols' queues. What MT_CLASS declares is written out: operator delete is not inline
// here, and the queues that declare none of their own call it.
class QueueBase : public MtObject {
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

    virtual ~QueueBase() {
    }

    typedef u32 (QueueBase::*Getter)() const;

    // The property of a count that is only shown. The name is ours.
    MtProperty countProperty(const char* name, Getter get) {
        return MtProperty(this, name, MtProperty::TYPE_U32, get, &QueueBase::FUN_0067c610,
                          MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP);
    }

    // The setter of the queues' two counts, which does nothing.
    void FUN_0067c610(u32 value) {
    }
};

} // namespace nNetwork

#endif
