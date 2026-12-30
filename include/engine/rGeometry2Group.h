#ifndef ENGINE_R_GEOMETRY2_GROUP_H
#define ENGINE_R_GEOMETRY2_GROUP_H

#include "engine/MtArray.h"
#include "engine/cResource.h"

class rGeometry2;

// A file of rGeometry2 resources.
class rGeometry2Group : public cResource {
    MT_CLASS(rGeometry2Group)

    rGeometry2Group() {
        mAttr = 22;
    }
    virtual ~rGeometry2Group();
    virtual void vf10(MtPropertyList* list);
    virtual const char* vf1C() const {
        return "geog";
    }
    virtual bool vf2C(MtStream& stream);
    virtual void vf3C(); // deletes the resources

    rGeometry2* FUN_006c88b4(u32 index) const; // the resource at index, unchecked

    u32 mMagic;
    u32 mVersion;
    MtArray mGeometryResourceArray; // of rGeometry2
};

#endif
