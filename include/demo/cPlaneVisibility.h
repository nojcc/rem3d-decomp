#ifndef DEMO_C_PLANE_VISIBILITY_H
#define DEMO_C_PLANE_VISIBILITY_H

#include "engine/MtArray.h"
#include "engine/MtObject.h"
#include "engine/Unk001de250.h"

namespace app {

class cUnitVisibility;

// Probably the visibility of each unit from one plane. The members' names are the property labels with m in front.
class cPlaneVisibility : public MtObject {
    MT_CLASS(cPlaneVisibility)

    cPlaneVisibility() : mPlaneNo(0xffffffff) {
    }
    virtual ~cPlaneVisibility();
    virtual void vf10(MtPropertyList* list);
    virtual void vf18(); // empties the list

    // It has no address: the name is ours.
    u32 getPlaneNo() const {
        return mPlaneNo;
    }
    cUnitVisibility* FUN_0044911c(const char* name); // the unit of that name, or null
    bool FUN_00449184(Unk001de250& in);
    cUnitVisibility* FUN_004495d4(u32 index);

    u32 mPlaneNo;
    MtArray mUnitList; // of cUnitVisibility
};

} // namespace app

#endif
