#ifndef ENGINE_C_OBJECT_BASE_H
#define ENGINE_C_OBJECT_BASE_H

#include "engine/MtObject.h"

namespace nCollision {

// mbActive is the property Active with mb in front.
class cObjectBase : public MtObject {
    MT_CLASS(cObjectBase)

    cObjectBase() : mbActive(true) {
    }
    // The original has zero in the slots of vf18, vf1C, vf20, vf24, vf28 and vf2C: nothing is known of their
    // bodies. Declared inline, without them, so that none is the key function, which would move the vtable.
    inline virtual void vf18();
    inline virtual void vf1C();
    inline virtual void vf20();
    inline virtual void vf24();
    inline virtual void vf28();
    inline virtual void vf2C(const MtObject* source);
    virtual bool vf30() const; // whether it is active
    virtual void vf34(bool active);
    virtual void vf10(MtPropertyList* list);

    bool mbActive;
};

} // namespace nCollision

#endif
