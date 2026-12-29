#ifndef ENGINE_C_GEOMETRY_EXPANSION_H
#define ENGINE_C_GEOMETRY_EXPANSION_H

#include "engine/cGeometry.h"

namespace nCollision {

// A collision shape that carries an attribute and data of its user. Where a property's label lacks the m, the member's
// name adds it; the names that no property gives are ours.
class cGeometryExpansion : public cGeometry {
    MT_CLASS(cGeometryExpansion)

    cGeometryExpansion() : mAttribute(0xffffffff), mUserID(0xffffffff), mpUserPtr(0), mAutoDelete(false) {
    }
    virtual ~cGeometryExpansion() {
        releaseUserPtr();
    }
    virtual void vf20();
    virtual void vf10(MtPropertyList* list);
    virtual void vf2C(const MtObject* source);

    // Drops the user's data, deleting it if "AutoDelete" says so. The name is ours.
    void releaseUserPtr() {
        if (mAutoDelete) {
            if (mpUserPtr) {
                delete mpUserPtr;
                mpUserPtr = 0;
            }
        } else {
            mpUserPtr = 0;
        }
    }
    void FUN_00138b00(MtObject* userPtr); // Probably sets "mpUserPtr"
    u32 FUN_00138e18();                   // "UserPtrAddr"

    u32 mAttribute;
    u32 mUserID;
    MtObject* mpUserPtr;
    bool mAutoDelete;
};

} // namespace nCollision

#endif
