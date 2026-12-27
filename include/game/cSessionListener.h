#ifndef GAME_C_SESSION_LISTENER_H
#define GAME_C_SESSION_LISTENER_H

#include "engine/SessionListener.h"

namespace mercs {

// The program's listener to its network session.
class cSessionListener : public nNetwork::SessionListener {
    MT_CLASS(cSessionListener)

    virtual void vf18();
    virtual void vf20(u32 id, u32 arg1);
    virtual void vf24(u32 id, u32 arg1);
    virtual void vf28(u32 arg0, u32 arg1);
    virtual void vf34(bool succeeded, const MtNetObject::Fatal* error);
    virtual void vf38(bool succeeded, const MtNetObject::Fatal* error);
    virtual void vf3C(bool succeeded, const MtNetObject::Fatal* error);
    virtual void vf40(bool succeeded, u32 arg1, const MtNetObject::Fatal* error);
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
};

} // namespace mercs

#endif
