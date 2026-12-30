#ifndef ENGINE_MT_DTI_SELECTER_H
#define ENGINE_MT_DTI_SELECTER_H

#include "engine/MtObject.h"

// Holds one class, chosen by its registration. The member's name is ours.
class MtDtiSelecter : public MtObject {
    MT_CLASS(MtDtiSelecter)

    MtDtiSelecter();
    virtual ~MtDtiSelecter();
    virtual void vf10(MtPropertyList* list);

    void FUN_001fb874(MtDTI* dti); // sets the class

    MtDTI* mpDti;
};

namespace MtCollisionUtil {

// Neither of the two adds anything but its registration.
class MtDtiSelecterIntermediate : public ::MtDtiSelecter {
    MT_CLASS(MtDtiSelecterIntermediate)
};

class MtDtiSelecter : public MtDtiSelecterIntermediate {
    MT_CLASS(MtDtiSelecter)
};

} // namespace MtCollisionUtil

#endif
