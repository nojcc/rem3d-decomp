#ifndef ENGINE_C_GEOMETRY_H
#define ENGINE_C_GEOMETRY_H

#include "engine/MtGeometry.h"
#include "engine/cObjectBase.h"

// A new shape of the given type, else null.
MtGeometry* FUN_002441dc(u32 type);

namespace nCollision {

// A collision shape in the world, with the box around it. The members' names are the property labels with m, mp or mb
// in front.
class cGeometry : public cObjectBase {
    MT_CLASS(cGeometry)

    cGeometry();
    virtual ~cGeometry();
    virtual void vf20();
    virtual void vf10(MtPropertyList* list);
    virtual void vf2C(const MtObject* source);
    virtual void vf38(); // sets the box from the shape
    virtual void vf3C(); // called when the shape is replaced
    virtual void vf40(u32 type);

    // Drops the shape, deleting it if it is the object's own.
    void FUN_0013d08c();
    // Takes geometry itself, or with localAllocate a copy of it.
    void FUN_0013cf64(MtGeometry* geometry, bool localAllocate);
    MtGeometry* getGeometry();
    void setGeometry(MtGeometry* geometry);
    void FUN_0013e108(u32 type); // sets "Type"
    u32 FUN_006b711c() const;    // "Type": the shape's type, else 0
    // Whether the two boxes overlap.
    bool FUN_006b7130(const cGeometry* other) const;

    MtGeometry* mpGeometry;
    bool mbLocalAllocate;
    MtAABB mGeometryAABB;
};

} // namespace nCollision

#endif
