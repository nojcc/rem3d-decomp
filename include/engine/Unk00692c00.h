#ifndef ENGINE_UNK_00692C00_H
#define ENGINE_UNK_00692C00_H

#include "engine/SessionListener.h"

// Takes a session's errors.
class Unk00693470 {
  public:
    void FUN_00693470(const MtNetObject::Fatal* error); // probably reports it
};

// A listener that passes the errors on. It registers no class of its own.
class Unk00692c00 : public nNetwork::SessionListener {
  public:
    virtual void vf18();
    virtual void vf1C(const MtNetObject::Fatal* error);
    virtual void vf20(u32 id, u32 arg1);
    virtual void vf24(u32 id, u32 arg1);
    virtual void vf34(bool succeeded, const MtNetObject::Fatal* error);
    virtual void vf38(bool succeeded, const MtNetObject::Fatal* error);
    virtual void vf3C(bool succeeded, const MtNetObject::Fatal* error);
    virtual void vf40(bool succeeded, u32 arg1, const MtNetObject::Fatal* error);

    Unk00693470* mpTarget; // the name is ours
};

#endif
