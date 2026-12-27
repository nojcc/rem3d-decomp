#ifndef ENGINE_SESSION_LISTENER_H
#define ENGINE_SESSION_LISTENER_H

#include "engine/MtNetObject.h"

namespace nNetwork {

// Probably what a network session tells its events to. The errors' type is probably MtNetObject's.
class SessionListener : public MtObject {
    MT_CLASS(SessionListener)

    virtual ~SessionListener() {
    }
    virtual void vf18() = 0;
    virtual void vf1C(const MtNetObject::Fatal* error);
    virtual void vf20(u32 id, u32 arg1) = 0;
    virtual void vf24(u32 id, u32 arg1) = 0;
    virtual void vf28(u32 arg0, u32 arg1);
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34(bool succeeded, const MtNetObject::Fatal* error) = 0;
    virtual void vf38(bool succeeded, const MtNetObject::Fatal* error) = 0;
    virtual void vf3C(bool succeeded, const MtNetObject::Fatal* error) = 0;
    virtual void vf40(bool succeeded, u32 arg1, const MtNetObject::Fatal* error) = 0;
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
};

} // namespace nNetwork

#endif
