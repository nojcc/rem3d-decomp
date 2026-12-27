#ifndef ENGINE_R_GEOMETRY2_H
#define ENGINE_R_GEOMETRY2_H

#include "engine/cResource.h"

class rGeometry2Group;

// A file of collision shapes.
class rGeometry2 : public cResource {
    MT_CLASS(rGeometry2)

    rGeometry2() {
        mAttr = 22;
        mpGeometry = 0;
        mpParentResource = 0;
    }
    virtual ~rGeometry2();
    virtual void vf10(MtPropertyList* list);
    virtual const char* getExt() const {
        return "geo2";
    }
    virtual bool vf2C(MtStream& stream);
    virtual void vf3C(); // deletes the shapes

    u32 mMagic;
    u32 mVersion;
    MtObject* mpGeometry;
    rGeometry2Group* mpParentResource; // the group that loaded it, else null
};

#endif
