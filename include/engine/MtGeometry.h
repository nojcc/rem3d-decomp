#ifndef ENGINE_MT_GEOMETRY_H
#define ENGINE_MT_GEOMETRY_H

#include "engine/MtVector.h"
#include "engine/MtObject.h"

// The two vectors of a line, probably its ends. The name is ours.
struct MtLineEnds {
    MtVector3 unk00;
    MtVector3 unk10;
};

// The base of the shapes.
class MtGeometry : public MtObject {
    MT_CLASS(MtGeometry)

    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30(const MtGeometry& other); // copies the shape

    u32 unk04;
};

class MtGeomConvex : public MtGeometry {
    MT_CLASS(MtGeomConvex)

    virtual ~MtGeomConvex();

    char unk08[8];
};

class MtGeomAABB : public MtGeomConvex {
    MT_CLASS(MtGeomAABB)

    virtual ~MtGeomAABB();
    virtual void vf30(const MtGeometry& other);

    MtAABB unk10;
};

class MtGeomLine : public MtGeometry {
    MT_CLASS(MtGeomLine)

    virtual ~MtGeomLine();
    virtual void vf30(const MtGeometry& other);

    MtLineEnds unk08;
};

#endif
