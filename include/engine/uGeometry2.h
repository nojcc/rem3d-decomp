#ifndef ENGINE_U_GEOMETRY2_H
#define ENGINE_U_GEOMETRY2_H

#include "engine/cOwnerSystem.h"
#include "engine/rGeometry2.h"
#include "engine/uGeometry2Base.h"

class uGeometry2Group;

// A unit with the shapes of one rGeometry2. Where a property's label lacks the m, the member's name adds it.
class uGeometry2 : public uGeometry2Base {
    MT_CLASS(uGeometry2)

    uGeometry2();
    virtual ~uGeometry2();
    virtual void vf10(MtPropertyList* list);
    virtual void vf18();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C(cDraw* context);
    virtual const char* getName();
    virtual void vf40(); // copies the resource's shapes

    // Takes the resource and copies its shapes.
    bool FUN_001883b8(rGeometry2* resource);
    void FUN_00145034(MtObject* owner); // registers the owner and attaches the shapes to it

    // The functions of the properties.
    cResource* FUN_00188a04();
    void FUN_00188a0c(cResource* resource);
    bool FUN_006bc8e4() const; // "Active"
    void FUN_00188a88(bool active);
    bool FUN_006b63ec() const; // "Disp"
    void FUN_0013140c(bool disp);
    u32 FUN_006b6484() const; // "Num"
    void FUN_001883b4(u32 num);

    // Lets go of the resource, unless it came with a group.
    void releaseGeometry() {
        if (mpRGeometry2 && !mpRGeometry2->FUN_006b75cc()) {
            releaseResource(mpRGeometry2);
        }
    }
    // What both ways of giving a resource do. The names are ours.
    void changeGeometry(rGeometry2* resource) {
        releaseGeometry();
        mpRGeometry2 = resource;
        vf40();
        if (mpRGeometry2 && !mpRGeometry2->FUN_006b75cc()) {
            mpRGeometry2->FUN_00697924();
        }
    }

    nCollisionUtil::cOwnerSystem mOwnerSystem;
    rGeometry2::cGeometryArray mGeometryArray;
    rGeometry2* mpRGeometry2;
    uGeometry2Group* mpGeometryGroupUnit;
};

#endif
