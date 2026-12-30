#ifndef ENGINE_MT_GEOMETRY_H
#define ENGINE_MT_GEOMETRY_H

#include "engine/MtVector.h"
#include "engine/MtObject.h"
#include "engine/MtSphere.h"

// The shapes' types. MtCapsule's, MtLine's, MtLineSegment's and MtOBB's names are only known from the order of the
// functions that take them (see MtGeometry).
struct MtCapsule;
struct MtLine;
struct MtLineSegment;
struct MtMatrix;
struct MtOBB;
struct MtPlane;
struct MtPlaneXZ;
struct MtRay;
struct MtRayHit;
struct MtTriangle;

// Probably a source of numbers; only the function at +0x20 is used. Named after MtGeomTriangle::vf18, which uses
// it.
class Unk002223f4 {
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual f32 vf20(); // the next number
};

// The two vectors of a line, probably its ends. The name is ours.
struct MtLineEnds {
    MtVector3 unk00;
    MtVector3 unk10;
};

// Probably the base of the shapes. What vf20, vf24 and vf30 are said to do is what MtGeomAABB4's versions of
// them do.
class MtGeometry : public MtObject {
    MT_CLASS(MtGeometry)

    MtGeometry() {
    }
    MtGeometry(u32 type) : mType(type) {
    }
    virtual void vf10(MtPropertyList* list);
    virtual void vf18(Unk002223f4& source); // probably reads the shape
    virtual void vf1C();
    virtual void vf20(MtAABB* out) const;   // the box around the shape
    virtual void vf24(MtSphere* out) const; // the sphere around the shape
    virtual void vf28();
    virtual void vf2C(const MtGeometry& other, const MtMatrix& matrix); // probably a moved copy of other
    virtual void vf30(const MtGeometry& other);                         // copies the shape
    // The tests against each shape. vf34-vf5C, vf64-vf88 and vf9C-vfB4 are three overloaded names, whose functions
    // lie in the image in the order of their argument types; the slots follow one other order. vf34 to vf5C take a
    // shape; vf64 to vf88 (vf60 is in no vtable) also what was met; vf9C to vfB4 take before that how far this
    // shape moves. vf8C to vf98 lie apart from them, in the order a fourth such name would give. The
    // names are not known, so each keeps its slot's.
    virtual bool vf34(const MtVector3& point) const;
    virtual bool vf38(const MtLine& line) const;
    virtual bool vf3C(const MtRay& ray) const;
    virtual bool vf40(const MtLineSegment& segment) const;
    virtual bool vf44(const MtSphere& sphere) const;
    virtual bool vf48(const MtCapsule& capsule) const;
    virtual bool vf4C(const MtAABB& box) const;
    virtual bool vf50(const MtOBB& box) const;
    virtual bool vf54(const MtPlane& plane) const;
    virtual bool vf58(const MtPlaneXZ& plane) const;
    virtual bool vf5C(const MtTriangle& triangle) const;
    virtual void vf60();
    virtual bool vf64(const MtLine& line, MtRayHit* hit) const;
    virtual bool vf68(const MtRay& ray, MtRayHit* hit) const;
    virtual bool vf6C(const MtLineSegment& segment, MtRayHit* hit) const;
    virtual bool vf70(const MtSphere& sphere, MtRayHit* hit) const;
    virtual bool vf74(const MtCapsule& capsule, MtRayHit* hit) const;
    virtual bool vf78(const MtAABB& box, MtRayHit* hit) const;
    virtual bool vf7C(const MtOBB& box, MtRayHit* hit) const;
    virtual bool vf80(const MtPlane& plane, MtRayHit* hit) const;
    virtual bool vf84(const MtPlaneXZ& plane, MtRayHit* hit) const;
    virtual bool vf88(const MtTriangle& triangle, MtRayHit* hit) const;
    virtual bool vf8C(const MtSphere& sphere, MtRayHit* hit) const;
    virtual bool vf90(const MtCapsule& capsule, MtRayHit* hit) const;
    virtual bool vf94(const MtAABB& box, MtRayHit* hit) const;
    virtual bool vf98(const MtOBB& box, MtRayHit* hit) const;
    virtual bool vf9C(const MtSphere& sphere, const MtVector3& move, MtRayHit* hit) const;
    virtual bool vfA0(const MtCapsule& capsule, const MtVector3& move, MtRayHit* hit) const;
    virtual bool vfA4(const MtAABB& box, const MtVector3& move, MtRayHit* hit) const;
    virtual bool vfA8(const MtOBB& box, const MtVector3& move, MtRayHit* hit) const;
    virtual bool vfAC(const MtPlane& plane, const MtVector3& move, MtRayHit* hit) const;
    virtual bool vfB0(const MtPlaneXZ& plane, const MtVector3& move, MtRayHit* hit) const;
    virtual bool vfB4(const MtTriangle& triangle, const MtVector3& move, MtRayHit* hit) const;
    // Probably the tests of this shape and another, each moving; the hits may be null.
    virtual bool vfB8(const MtSphere& sphere, const MtVector3& move, const MtVector3& sphereMove, MtRayHit* hit,
                      MtRayHit* sphereHit) const;
    virtual bool vfBC(const MtCapsule& capsule, const MtVector3& move, const MtVector3& capsuleMove, MtRayHit* hit,
                      MtRayHit* capsuleHit) const;

    u32 mType; // Probably which shape it is
};

extern f32 DAT_008b6584; // probably the default margin

class MtGeomConvex : public MtGeometry {
    MT_CLASS(MtGeomConvex)

    MtGeomConvex() {
    }
    MtGeomConvex(u32 type) : MtGeometry(type) {
        mMargin = DAT_008b6584;
    }
    virtual ~MtGeomConvex() {
    }
    virtual void vf10(MtPropertyList* list);
    virtual void vf18(Unk002223f4& source);
    virtual void vf30(const MtGeometry& other);
    virtual void vfC0(); // removed from the vtables in the image
    virtual void vfC4(); // removed from the vtables in the image
    // Probably the point of the shape furthest along a direction; the origin here.
    virtual MtVector4 vfC8(const MtVector3& dir) const;
    // The table has five more slots, all empty in the image.
    virtual void vfCC();
    virtual void vfD0();
    virtual void vfD4();
    virtual void vfD8();
    virtual void vfDC();

    f32 mMargin;
    char unk0C[4]; // the registered size is 16
};

class MtGeomAABB : public MtGeomConvex {
    MT_CLASS(MtGeomAABB)

    MtGeomAABB() : MtGeomConvex(7) {
    }
    virtual ~MtGeomAABB() {
    }
    virtual void vf10(MtPropertyList* list);
    virtual void vf18(Unk002223f4& source);
    virtual void vf20(MtAABB* box) const;
    virtual void vf24(MtSphere* sphere) const;
    virtual void vf30(const MtGeometry& other);
    // See MtGeometry for the tests.
    virtual bool vf34(const MtVector3& point) const;
    virtual bool vf38(const MtLine& line) const;
    virtual bool vf3C(const MtRay& ray) const;
    virtual bool vf40(const MtLineSegment& segment) const;
    virtual bool vf44(const MtSphere& sphere) const;
    virtual bool vf48(const MtCapsule& capsule) const;
    virtual bool vf4C(const MtAABB& box) const;
    virtual bool vf50(const MtOBB& box) const;
    virtual bool vf54(const MtPlane& plane) const;
    virtual bool vf58(const MtPlaneXZ& plane) const;
    virtual bool vf5C(const MtTriangle& triangle) const;
    virtual bool vf64(const MtLine& line, MtRayHit* hit) const;
    virtual bool vf68(const MtRay& ray, MtRayHit* hit) const;
    virtual bool vf6C(const MtLineSegment& segment, MtRayHit* hit) const;
    virtual bool vf70(const MtSphere& sphere, MtRayHit* hit) const;
    virtual bool vf74(const MtCapsule& capsule, MtRayHit* hit) const;
    virtual bool vf78(const MtAABB& box, MtRayHit* hit) const;
    virtual bool vf7C(const MtOBB& box, MtRayHit* hit) const;
    virtual bool vf80(const MtPlane& plane, MtRayHit* hit) const;
    virtual bool vf84(const MtPlaneXZ& plane, MtRayHit* hit) const;
    virtual bool vf88(const MtTriangle& triangle, MtRayHit* hit) const;
    virtual bool vf8C(const MtSphere& sphere, MtRayHit* hit) const;
    virtual bool vf90(const MtCapsule& capsule, MtRayHit* hit) const;
    virtual bool vf94(const MtAABB& box, MtRayHit* hit) const;
    virtual bool vf98(const MtOBB& box, MtRayHit* hit) const;
    virtual bool vf9C(const MtSphere& sphere, const MtVector3& move, MtRayHit* hit) const;
    virtual bool vfA0(const MtCapsule& capsule, const MtVector3& move, MtRayHit* hit) const;
    virtual bool vfA4(const MtAABB& box, const MtVector3& move, MtRayHit* hit) const;
    virtual bool vfA8(const MtOBB& box, const MtVector3& move, MtRayHit* hit) const;
    virtual bool vfAC(const MtPlane& plane, const MtVector3& move, MtRayHit* hit) const;
    virtual bool vfB0(const MtPlaneXZ& plane, const MtVector3& move, MtRayHit* hit) const;
    virtual bool vfB4(const MtTriangle& triangle, const MtVector3& move, MtRayHit* hit) const;
    virtual MtVector4 vfC8(const MtVector3& dir) const;

    MtAABB mAABB;
};

class MtGeomLine : public MtGeometry {
    MT_CLASS(MtGeomLine)

    virtual ~MtGeomLine();
    virtual void vf30(const MtGeometry& other);

    MtLineEnds unk08;
};

#endif
