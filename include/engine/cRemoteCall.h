#ifndef ENGINE_C_REMOTE_CALL_H
#define ENGINE_C_REMOTE_CALL_H

#include "engine/MtObject.h"

class cRemoteCall : public MtObject {
    MT_CLASS(cRemoteCall)

    virtual void vf10(MtPropertyList* list);
    virtual void vf18();
    virtual void vf1C();

    cRemoteCall();
    virtual ~cRemoteCall() {
    }

    u32 unk04;
};

// The calls that set unk04 to 1 or 2 store it before their own vtable's pointer, as a base's constructor would, and
// those that set 0 store it after. This layer has no registration; the name is ours.
template <u32 VALUE> class cRemoteCallWithUnk04 : public cRemoteCall {
  public:
    cRemoteCallWithUnk04() {
        unk04 = VALUE;
    }
};

#endif
