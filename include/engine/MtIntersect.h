#ifndef ENGINE_MT_INTERSECT_H
#define ENGINE_MT_INTERSECT_H

#include "engine/MtVector.h"

struct MtAABB;
struct MtSphere;
struct MtPlaneXZ;
struct MtOBB;
struct MtLineSegment;
struct MtLine;
struct MtCapsule;
struct MtPlane;
struct MtRay;
struct MtRayHit;
struct MtRayY;
struct MtTriangle;

// The tests of one shape against another. No function without a class lies where these do in the link order, so a
// class holds them: the order shows they are members and not free functions. The class's name is ours.
class Unk001a0bcc {
  public:
    // The triangle's tests against a box and another triangle.
    static bool FUN_001bf2ac(const MtTriangle& triangle, const MtAABB& box);
    static bool FUN_001c0048(const MtTriangle& triangle, const MtTriangle& other);
    // The test of a ray against a plane; hit may be null.
    static bool FUN_001a0bcc(const MtRayY& ray, const MtPlane& plane, bool flag, MtRayHit* hit, bool flag2);
    // The ray's tests against the box and the triangle.
    static bool FUN_001c4104(const MtAABB& box, const MtRay& ray);
    static bool FUN_001befac(const MtTriangle& triangle, const MtRay& ray);
    // Whether a sphere and a shape meet.
    static bool FUN_001bfc80(const MtTriangle& triangle, const MtSphere& sphere);
    static bool FUN_001c46d0(const MtAABB& box, const MtSphere& sphere);
    static bool FUN_001c4aec(const MtSphere& sphere, const MtLineSegment& segment);
    static bool FUN_001c4b34(const MtSphere& sphere, const MtOBB& box);
    static bool FUN_001c52e0(const MtSphere& sphere, const MtRay& ray);
    static bool FUN_001c5324(const MtSphere& sphere, const MtLine& line);
    static bool FUN_001c53b4(const MtSphere& sphere, const MtSphere& other);
    static bool FUN_001c6204(const MtCapsule& capsule, const MtSphere& sphere);
    // The same, telling where.
    static bool FUN_001a9f90(const MtTriangle& triangle, const MtSphere& sphere, MtRayHit* hit, MtRayHit* sphereHit);
    static bool FUN_001ad978(const MtOBB& box, const MtSphere& sphere, MtRayHit* hit, MtRayHit* sphereHit);
    static bool FUN_001b4f64(const MtSphere& sphere, const MtLineSegment& segment, MtRayHit* hit, MtRayHit* segmentHit);
    static bool FUN_001b50dc(const MtSphere& sphere, const MtRay& ray, MtRayHit* hit, MtRayHit* rayHit);
    static bool FUN_001b5224(const MtSphere& sphere, const MtAABB& box, MtRayHit* hit, MtRayHit* boxHit);
    static bool FUN_001b5358(const MtSphere& sphere, const MtLine& line, MtRayHit* hit, MtRayHit* lineHit);
    static bool FUN_001b5498(const MtSphere& sphere, const MtPlane& plane, MtRayHit* hit, MtRayHit* planeHit);
    static bool FUN_001b5704(const MtSphere& sphere, const MtPlaneXZ& plane, MtRayHit* hit, MtRayHit* planeHit);
    static bool FUN_001b5a20(const MtSphere& sphere, const MtSphere& other, MtRayHit* hit, MtRayHit* otherHit);
    static bool FUN_001b67e0(const MtCapsule& capsule, const MtSphere& sphere, MtRayHit* hit, MtRayHit* sphereHit);
    static bool FUN_001b9d8c(const MtOBB& box, const MtSphere& sphere, MtRayHit* hit, MtRayHit* sphereHit);
    static bool FUN_001ba1a8(const MtAABB& box, const MtSphere& sphere, MtRayHit* hit, MtRayHit* sphereHit);
    static bool FUN_001ba9ac(const MtSphere& sphere, const MtSphere& other, MtRayHit* hit, MtRayHit* otherHit);
    static bool FUN_001bb658(const MtCapsule& capsule, const MtSphere& sphere, MtRayHit* hit, MtRayHit* sphereHit);
    // The tests of MtGeometry's vf9C to vfB4: a number of unknown meaning for each shape, then what was met.
    static bool FUN_001a0d50(const MtSphere& sphere, const MtTriangle& triangle, const MtVector3& move, f32* t,
                             MtRayHit* hit, MtRayHit* triangleHit);
    static bool FUN_001a15b4(const MtSphere& sphere, const MtOBB& box, const MtVector3& move, f32* t, MtRayHit* hit,
                             MtRayHit* boxHit);
    static bool FUN_001a201c(const MtSphere& sphere, const MtAABB& box, const MtVector3& move, f32* t, MtRayHit* hit,
                             MtRayHit* boxHit);
    static bool FUN_001a30a4(const MtSphere& sphere, const MtPlane& plane, const MtVector3& move, f32* t, MtRayHit* hit,
                             MtRayHit* planeHit);
    static bool FUN_001a33f0(const MtSphere& sphere, const MtCapsule& capsule, const MtVector3& move, f32* t,
                             MtRayHit* hit, MtRayHit* capsuleHit);
    static bool FUN_001a3704(const MtSphere& sphere, const MtPlaneXZ& plane, const MtVector3& move, f32* t,
                             MtRayHit* hit, MtRayHit* planeHit);
    static bool FUN_001a395c(const MtSphere& sphere, const MtSphere& other, const MtVector3& move, f32* t,
                             MtRayHit* hit, MtRayHit* otherHit);
    // Moving shapes; t is probably when they meet.
    static bool FUN_001b743c(const MtSphere& sphere, const MtCapsule& capsule, const MtVector3& move,
                             const MtVector3& capsuleMove, f32* t, MtRayHit* hit, MtRayHit* capsuleHit);
    static bool FUN_001b7690(const MtSphere& sphere, const MtSphere& other, const MtVector3& move,
                             const MtVector3& otherMove, f32* t, MtRayHit* hit, MtRayHit* otherHit);
    static bool FUN_001bfcf0(const MtTriangle& triangle, const MtCapsule& capsule);
    static bool FUN_001c5410(const MtCapsule& capsule, const MtLineSegment& segment);
    static bool FUN_001c54f8(const MtCapsule& capsule, const MtOBB& box);
    static bool FUN_001c5d54(const MtCapsule& capsule, const MtRay& ray);
    static bool FUN_001c5e34(const MtCapsule& capsule, const MtAABB& box);
    static bool FUN_001c5f20(const MtCapsule& capsule, const MtLine& line);
    static bool FUN_001c5ffc(const MtCapsule& capsule, const MtPlane& plane);
    static bool FUN_001c63b4(const MtCapsule& capsule, const MtCapsule& other);
    static bool FUN_001aa0d4(const MtTriangle& triangle, const MtCapsule& capsule, MtRayHit* hit, MtRayHit* capsuleHit);
    static bool FUN_001ae2d0(const MtOBB& box, const MtCapsule& capsule, MtRayHit* hit, MtRayHit* capsuleHit);
    static bool FUN_001b1a14(const MtAABB& box, const MtCapsule& capsule, MtRayHit* hit, MtRayHit* capsuleHit);
    static bool FUN_001b5ba8(const MtCapsule& capsule, const MtLineSegment& segment, MtRayHit* hit,
                             MtRayHit* segmentHit);
    static bool FUN_001b5f20(const MtCapsule& capsule, const MtRay& ray, MtRayHit* hit, MtRayHit* rayHit);
    static bool FUN_001b6248(const MtCapsule& capsule, const MtLine& line, MtRayHit* hit, MtRayHit* lineHit);
    static bool FUN_001b6580(const MtCapsule& capsule, const MtPlane& plane, MtRayHit* hit, MtRayHit* planeHit);
    static bool FUN_001b6e74(const MtCapsule& capsule, const MtCapsule& other, MtRayHit* hit, MtRayHit* otherHit);
    static bool FUN_001bad0c(const MtCapsule& capsule, const MtOBB& box, MtRayHit* hit, MtRayHit* boxHit);
    static bool FUN_001bb190(const MtCapsule& capsule, const MtAABB& box, MtRayHit* hit, MtRayHit* boxHit);
    static bool FUN_001bba94(const MtCapsule& capsule, const MtCapsule& other, MtRayHit* hit, MtRayHit* otherHit);
    static bool FUN_001a3c0c(const MtCapsule& capsule, const MtTriangle& triangle, const MtVector3& move, f32* t,
                             MtRayHit* hit, MtRayHit* triangleHit);
    static bool FUN_001a3f94(const MtCapsule& capsule, const MtOBB& box, const MtVector3& move, f32* t, MtRayHit* hit,
                             MtRayHit* boxHit);
    static bool FUN_001a42fc(const MtCapsule& capsule, const MtAABB& box, const MtVector3& move, f32* t, MtRayHit* hit,
                             MtRayHit* boxHit);
    static bool FUN_001a4664(const MtCapsule& capsule, const MtSphere& sphere, const MtVector3& move, f32* t,
                             MtRayHit* hit, MtRayHit* sphereHit);
    static bool FUN_001a49c4(const MtCapsule& capsule, const MtCapsule& other, const MtVector3& move, f32* t,
                             MtRayHit* hit, MtRayHit* otherHit);
    static bool FUN_001b7a2c(const MtCapsule& capsule, const MtSphere& sphere, const MtVector3& move,
                             const MtVector3& sphereMove, f32* t, MtRayHit* hit, MtRayHit* sphereHit);
    static bool FUN_001b7c80(const MtCapsule& capsule, const MtCapsule& other, const MtVector3& move,
                             const MtVector3& otherMove, f32* t, MtRayHit* hit, MtRayHit* otherHit);
    static bool FUN_001be7fc(const MtTriangle& triangle, const MtOBB& box);
    static bool FUN_001c0c70(const MtOBB& box, const MtLineSegment& segment);
    static bool FUN_001c13cc(const MtOBB& box, const MtRay& ray);
    static bool FUN_001c1b38(const MtOBB& box, const MtLine& line);
    static bool FUN_001c229c(const MtOBB& box, const MtPlane& plane);
    static bool FUN_001c2354(const MtOBB& box, const MtSphere& sphere);
    static bool FUN_001c2af0(const MtOBB& box, const MtCapsule& capsule);
    static bool FUN_001c3a00(const MtOBB& box, const MtOBB& other);
    static bool FUN_001c3fa8(const MtOBB& box, const MtAABB& other);
    static bool FUN_001a7d58(const MtTriangle& triangle, const MtOBB& box, MtRayHit* hit, MtRayHit* boxHit);
    static bool FUN_001aae08(const MtOBB& box, const MtLineSegment& segment, MtRayHit* hit, MtRayHit* segmentHit);
    static bool FUN_001ab688(const MtOBB& box, const MtRay& ray, MtRayHit* hit, MtRayHit* rayHit);
    static bool FUN_001abef0(const MtOBB& box, const MtLine& line, MtRayHit* hit, MtRayHit* lineHit);
    static bool FUN_001ac784(const MtOBB& box, const MtPlane& plane, MtRayHit* hit, MtRayHit* planeHit);
    static bool FUN_001aec6c(const MtOBB& box, const MtPlaneXZ& plane, MtRayHit* hit, MtRayHit* planeHit);
    static bool FUN_001b0640(const MtOBB& box, const MtOBB& other, MtRayHit* hit, MtRayHit* otherHit);
    static bool FUN_001b12c8(const MtAABB& box, const MtOBB& other, MtRayHit* hit, MtRayHit* otherHit);
};

#endif
