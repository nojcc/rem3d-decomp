#ifndef ENGINE_C_OWNER_SYSTEM_H
#define ENGINE_C_OWNER_SYSTEM_H

#include "engine/cUnit.h"

namespace nCollisionUtil {

// The object, usually a unit, that a collision object belongs to. Only "RegistOwner" is a property; the other names are
// ours.
class cOwnerSystem : public MtObject {
    MT_CLASS(cOwnerSystem)

    cOwnerSystem();
    virtual ~cOwnerSystem();
    virtual void vf10(MtPropertyList* list);

    // mpOwner. The original's linker replaced the calls of it with its one load; the name is ours.
    MtObject* getOwner() const;
    void FUN_0022f68c(MtObject* owner); // registers the owner, if it is given one
    void FUN_0022f728();                // forgets the owner
    // Whether there is no owner to wait for: false only if one was registered and is gone.
    bool FUN_006c5124() const;

    MtObject* mpOwner;
    bool mbRegistOwner;
    bool mbUnit; // whether the owner is taken for a unit, which in no move line counts as gone
};

} // namespace nCollisionUtil

#endif
