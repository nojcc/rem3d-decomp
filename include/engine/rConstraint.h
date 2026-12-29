#ifndef ENGINE_R_CONSTRAINT_H
#define ENGINE_R_CONSTRAINT_H

#include "engine/cResource.h"

// The base of the constraint resources; its factory makes nothing.
class rConstraint : public cResource {
    MT_CLASS(rConstraint)

    rConstraint();
    virtual ~rConstraint() {
    } // inline: the image has no plain destructor of this class for the derived ones to call
    virtual void vf10(MtPropertyList* list);
    // The original has zero in the slot of vf40: nothing is known of its body.
    virtual void vf40();

    u32 mID; // hides cResource's mID; the property list shows this one
    u32 mPri;
};

#endif
