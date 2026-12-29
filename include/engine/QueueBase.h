#ifndef ENGINE_QUEUE_BASE_H
#define ENGINE_QUEUE_BASE_H

#include "engine/MtAllocator.h"
#include "engine/MtObject.h"
#include "engine/MtPropertyList.h"

namespace nNetwork {

// The registered base of the protocols' queues. Not MT_CLASS: operator delete is not inline here, and the queues that
// declare none of their own call it.
class QueueBase : public MtObject {
    MT_CLASS_COMMON;
    static MyDTI DTI;
    static void operator delete(void* p);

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
