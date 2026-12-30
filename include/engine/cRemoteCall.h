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

#endif
