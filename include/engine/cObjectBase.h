#ifndef ENGINE_C_OBJECT_BASE_H
#define ENGINE_C_OBJECT_BASE_H

#include "engine/MtObject.h"

namespace nCollision {

// mbActive is the property Active with mb in front.
class cObjectBase : public MtObject {
    MT_CLASS(cObjectBase)

    cObjectBase() : mbActive(true) {
    }
    // The six below are removed from every vtable in the image.
    virtual void vf18() {
    }
    virtual void vf1C() {
    }
    virtual void vf20() {
    }
    virtual void vf24() {
    }
    virtual void vf28() {
    }
    virtual void vf2C(const MtObject* source) { // Probably copies source
    }
    virtual bool vf30() const; // whether it is active
    virtual void vf34(bool active);
    virtual void vf10(MtPropertyList* list);

    bool mbActive;
};

} // namespace nCollision

#endif
