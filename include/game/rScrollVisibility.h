#ifndef GAME_R_SCROLL_VISIBILITY_H
#define GAME_R_SCROLL_VISIBILITY_H

#include "engine/MtArray.h"
#include "engine/cResource.h"

namespace mercs {

class cPlaneVisibility;

// Probably which units are visible from where: a list of planes, loaded from a file. The members' names are the
// property labels with m in front.
class rScrollVisibility : public cResource {
    MT_CLASS(rScrollVisibility)

    rScrollVisibility() {
        mAttr = 0x16;
    }
    virtual ~rScrollVisibility();
    virtual void vf10(MtPropertyList* list);
    virtual const char* getExt() const {
        return "svd";
    }
    virtual bool vf2C(MtStream& stream);
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C(); // empties the list

    cPlaneVisibility* FUN_005cae84(u32 planeNo); // the plane of that number, or null
    cPlaneVisibility* FUN_005cb1ac(u32 index);

    MtArray mPlaneList; // of cPlaneVisibility
    char unk74[4];
};

} // namespace mercs

#endif
