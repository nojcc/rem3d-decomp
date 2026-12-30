#ifndef ENGINE_MT_INTERSECT_H
#define ENGINE_MT_INTERSECT_H

#include "engine/MtVector.h"

struct MtAABB;
struct MtCapsule;
struct MtCylinder;
struct MtLine;
struct MtLineSegment;
struct MtOBB;
struct MtPlane;
struct MtPlaneXZ;
struct MtRay;
struct MtRayHit;
struct MtRayY;
struct MtSphere;
struct MtTriangle;

// The tests of one shape against another. No function without a class lies where these do in the link order, so a
// class holds them: the order shows they are members and not free functions. The class's name is ours.
class Unk001a0bcc {
  public:
    // The test of a ray against a plane; hit may be null.
    static bool FUN_001a0bcc(const MtRayY& ray, const MtPlane& plane, bool flag, MtRayHit* hit, bool flag2);
    // The tests of one shape against another, behind MtGeometry's virtual functions, which also tell what the argument
    // types are. The two MtRayHit pointers are what is told about the first and the second shape.

    static bool FUN_001befac(const MtTriangle& triangle, const MtRay& ray);
    static bool FUN_001bf2ac(const MtTriangle& triangle, const MtAABB& box);
    static bool FUN_001c0048(const MtTriangle& triangle, const MtTriangle& other);
    static bool FUN_001c4104(const MtAABB& box, const MtRay& ray);
    static bool FUN_001c43b0(const MtAABB& box, const MtLine& line);
    static bool FUN_001c461c(const MtAABB& box, const MtPlane& plane);
    static bool FUN_001c3fb8(const MtAABB& box, const MtOBB& other);
    // The first three of these pass a number on the stack to these, which take where to write it. Probably how far
    // along the line, the ray and the segment they meet.
    static bool FUN_001c43c0(const MtAABB& box, const MtLine& line, f32* t);
    static bool FUN_001c4114(const MtAABB& box, const MtRay& ray, f32* t);
    static bool FUN_001c3be0(const MtAABB& box, const MtLineSegment& segment, f32* t);

    // Whether a sphere and a shape meet.
    static bool FUN_001bfc80(const MtTriangle& triangle, const MtSphere& sphere);
    static bool FUN_001bf984(const MtTriangle& triangle, const MtLine& line);
    static bool FUN_001c46d0(const MtAABB& box, const MtSphere& sphere);
    static bool FUN_001c4aec(const MtSphere& sphere, const MtLineSegment& segment);
    static bool FUN_001c4b34(const MtSphere& sphere, const MtOBB& box);
    static bool FUN_001c52e0(const MtSphere& sphere, const MtRay& ray);
    static bool FUN_001c5324(const MtSphere& sphere, const MtLine& line);
    static bool FUN_001c53b4(const MtSphere& sphere, const MtSphere& other);
    static bool FUN_001c6204(const MtCapsule& capsule, const MtSphere& sphere);
    static bool FUN_001bfcf0(const MtTriangle& triangle, const MtCapsule& capsule);
    static bool FUN_001c5410(const MtCapsule& capsule, const MtLineSegment& segment);
    static bool FUN_001c54f8(const MtCapsule& capsule, const MtOBB& box);
    static bool FUN_001c5d54(const MtCapsule& capsule, const MtRay& ray);
    static bool FUN_001c5e34(const MtCapsule& capsule, const MtAABB& box);
    static bool FUN_001c5f20(const MtCapsule& capsule, const MtLine& line);
    static bool FUN_001c5ffc(const MtCapsule& capsule, const MtPlane& plane);
    static bool FUN_001c63b4(const MtCapsule& capsule, const MtCapsule& other);
    static bool FUN_001be7fc(const MtTriangle& triangle, const MtOBB& box);
    static bool FUN_001c0c70(const MtOBB& box, const MtLineSegment& segment);
    static bool FUN_001c13cc(const MtOBB& box, const MtRay& ray);
    static bool FUN_001c1b38(const MtOBB& box, const MtLine& line);
    static bool FUN_001c229c(const MtOBB& box, const MtPlane& plane);
    static bool FUN_001c2354(const MtOBB& box, const MtSphere& sphere);
    static bool FUN_001c2af0(const MtOBB& box, const MtCapsule& capsule);
    static bool FUN_001c3a00(const MtOBB& box, const MtOBB& other);
    static bool FUN_001c3fa8(const MtOBB& box, const MtAABB& other);
    static bool FUN_001bdf5c(const MtTriangle& triangle, const MtLineSegment& segment);
    static bool FUN_001bdf80(const MtTriangle& triangle, const MtLineSegment& segment, MtVector3* point);
    static bool FUN_001c0a94(const MtLineSegment& segment, const MtRay& ray);
    static bool FUN_001c0acc(const MtLineSegment& segment, const MtLine& line);
    static bool FUN_001c0af8(const MtLineSegment& segment, const MtPlane& plane);
    static bool FUN_001c0c08(const MtLineSegment& segment, const MtVector3& pos);
    static bool FUN_001c0c3c(const MtLineSegment& segment, const MtLineSegment& other);
    static bool FUN_001c3bd0(const MtAABB& box, const MtLineSegment& segment);
    static bool FUN_001bd6a0(const MtCylinder& cylinder, const MtLine& line);
    static bool FUN_001bd024(const MtCylinder& cylinder, const MtRay& ray);
    static bool FUN_001bc590(const MtCylinder& cylinder, const MtLineSegment& segment);
    static bool FUN_001bdbf8(const MtCylinder& cylinder, const MtSphere& sphere);
    static bool FUN_001bdcf4(const MtCylinder& cylinder, const MtCapsule& capsule);
    static bool FUN_001bd298(const MtCylinder& cylinder, const MtAABB& box);
    static bool FUN_001bc8c8(const MtCylinder& cylinder, const MtOBB& box);
    static bool FUN_001bd914(const MtCylinder& cylinder, const MtPlane& plane);
    static bool FUN_001bbfe8(const MtCylinder& cylinder, const MtTriangle& triangle);

    // Probably whether the position is on the plane; the point of the plane nearest to it is told.
    static bool FUN_001b4e14(const MtPlane& plane, const MtVector3& pos, MtRayHit* hit);

    // The same, telling where.
    static bool FUN_001a9f90(const MtTriangle& triangle, const MtSphere& sphere, MtRayHit* hit, MtRayHit* sphereHit);
    static bool FUN_001ad978(const MtOBB& box, const MtSphere& sphere, MtRayHit* hit, MtRayHit* sphereHit);
    static bool FUN_001b4f64(const MtSphere& sphere, const MtLineSegment& segment, MtRayHit* hit, f32* segmentT);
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
    static bool FUN_001aa0d4(const MtTriangle& triangle, const MtCapsule& capsule, MtRayHit* hit, MtRayHit* capsuleHit);
    static bool FUN_001ae2d0(const MtOBB& box, const MtCapsule& capsule, MtRayHit* hit, MtRayHit* capsuleHit);
    static bool FUN_001b1a14(const MtAABB& box, const MtCapsule& capsule, MtRayHit* hit, MtRayHit* capsuleHit);
    static bool FUN_001b5ba8(const MtCapsule& capsule, const MtLineSegment& segment, MtRayHit* hit, f32* segmentT);
    static bool FUN_001b5f20(const MtCapsule& capsule, const MtRay& ray, MtRayHit* hit, MtRayHit* rayHit);
    static bool FUN_001b6248(const MtCapsule& capsule, const MtLine& line, MtRayHit* hit, MtRayHit* lineHit);
    static bool FUN_001b6580(const MtCapsule& capsule, const MtPlane& plane, MtRayHit* hit, MtRayHit* planeHit);
    static bool FUN_001b6e74(const MtCapsule& capsule, const MtCapsule& other, MtRayHit* hit, MtRayHit* otherHit);
    static bool FUN_001bad0c(const MtCapsule& capsule, const MtOBB& box, MtRayHit* hit, MtRayHit* boxHit);
    static bool FUN_001bb190(const MtCapsule& capsule, const MtAABB& box, MtRayHit* hit, MtRayHit* boxHit);
    static bool FUN_001bba94(const MtCapsule& capsule, const MtCapsule& other, MtRayHit* hit, MtRayHit* otherHit);
    static bool FUN_001a7d58(const MtTriangle& triangle, const MtOBB& box, MtRayHit* hit, MtRayHit* boxHit);
    static bool FUN_001aae08(const MtOBB& box, const MtLineSegment& segment, MtRayHit* hit, f32* segmentT);
    static bool FUN_001ab688(const MtOBB& box, const MtRay& ray, MtRayHit* hit, MtRayHit* rayHit);
    static bool FUN_001abef0(const MtOBB& box, const MtLine& line, MtRayHit* hit, MtRayHit* lineHit);
    static bool FUN_001ac784(const MtOBB& box, const MtPlane& plane, MtRayHit* hit, MtRayHit* planeHit);
    static bool FUN_001aec6c(const MtOBB& box, const MtPlaneXZ& plane, MtRayHit* hit, MtRayHit* planeHit);
    static bool FUN_001b0640(const MtOBB& box, const MtOBB& other, MtRayHit* hit, MtRayHit* otherHit);
    static bool FUN_001b12c8(const MtAABB& box, const MtOBB& other, MtRayHit* hit, MtRayHit* otherHit);
    static bool FUN_001a7d00(const MtTriangle& triangle, const MtLineSegment& segment, MtRayHit* hit, f32* segmentT);
    // Probably the same for a ray and a line.
    static bool FUN_001befd4(const MtTriangle& triangle, const MtRay& ray, MtVector3* point, f32* unk0);
    static bool FUN_001bf9ac(const MtTriangle& triangle, const MtLine& line, MtVector3* point, f32* unk0);
    // Probably where the segment meets the plane, within the tolerance.
    static bool FUN_001c0b10(const MtLineSegment& segment, const MtPlane& plane, f32* t, f32 tolerance);
    // Probably the squared distance from the point to the triangle.
    static f32 FUN_00192554(const MtTriangle& triangle, const MtVector3& point);
    // point gets probably where they meet; what the other two numbers are is not known.
    static bool FUN_001966c0(const MtTriangle& triangle, const MtLineSegment& segment, MtVector3* point, f32* unk0,
                             f32* unk1, MtRayHit* hit, f32* segmentT, u32 unk2);
    static bool FUN_001a86f4(const MtTriangle& triangle, const MtRay& ray, MtRayHit* hit, f32* rayT);
    static bool FUN_001a990c(const MtTriangle& triangle, const MtLine& line, MtRayHit* hit, f32* lineT);
    static bool FUN_001aa9ac(const MtLineSegment& segment, const MtPlaneXZ& plane, f32* segmentT, MtRayHit* planeHit);
    static bool FUN_001b08d4(const MtAABB& box, const MtLineSegment& segment, MtRayHit* hit, f32* segmentT);
    static bool FUN_001b1518(const MtAABB& box, const MtLine& line, MtRayHit* hit, f32* lineT);
    static bool FUN_001b144c(const MtAABB& box, const MtRay& ray, MtRayHit* hit, f32* rayT);
    // Probably the squared distance from the box to the line or the ray; t gets how far along that is closest.
    static f32 FUN_001947f0(const MtAABB& box, const MtRay& ray, f32* t);
    static f32 FUN_001949b0(const MtAABB& box, const MtLine& line, f32* t);
    // Probably what a meeting at the point tells about the box.
    static bool FUN_001b1e94(const MtAABB& box, const MtVector3& point, MtRayHit* hit);
    static bool FUN_001a8db0(const MtTriangle& triangle, const MtAABB& box, MtRayHit* hit, MtRayHit* boxHit);
    // What the flags are for is not known.
    static bool FUN_001b15d8(const MtAABB& box, const MtPlane& plane, MtRayHit* hit, MtRayHit* planeHit, bool unk0);
    static bool FUN_001b1b58(const MtAABB& box, const MtPlaneXZ& plane, MtRayHit* hit, MtRayHit* planeHit);
    static bool FUN_001b21b0(const MtAABB& box, const MtAABB& other, MtRayHit* hit, MtRayHit* otherHit, bool unk0,
                             bool unk1);
    // The plane's test; what the numbers other than segmentT are is not known.
    static bool FUN_00196944(const MtPlane& plane, const MtLineSegment& segment, f32* unk0, f32* unk1, MtRayHit* hit,
                             f32* segmentT, u32 unk2);
    // How far apart two shapes are; the numbers along them are written where asked.
    static f32 FUN_00192b90(const MtLineSegment& segment, const MtVector3& point, f32* segmentT);
    static f32 FUN_00192814(const MtLineSegment& segment, const MtLine& line, f32* segmentT, f32* lineT);
    static f32 FUN_00192c88(const MtLineSegment& segment, const MtLineSegment& other, f32* segmentT, f32* otherT);
    static f32 FUN_00193998(const MtRay& ray, const MtLineSegment& segment, f32* rayT, f32* segmentT);
    static bool FUN_001a72a0(const MtCylinder& cylinder, const MtLine& line, MtRayHit* hit, MtRayHit* lineHit);
    static bool FUN_001a6a80(const MtCylinder& cylinder, const MtRay& ray, MtRayHit* hit, MtRayHit* rayHit);
    static bool FUN_001a5c94(const MtCylinder& cylinder, const MtLineSegment& segment, MtRayHit* hit, f32* segmentT);
    static bool FUN_001a75f4(const MtCylinder& cylinder, const MtSphere& sphere, MtRayHit* hit, MtRayHit* sphereHit);
    static bool FUN_001a7740(const MtCylinder& cylinder, const MtCapsule& capsule, MtRayHit* hit, MtRayHit* capsuleHit);

    // The tests of MtGeometry's vf9C to vfB4, of a first shape that moves against a second one that does not; t is
    // probably when they meet.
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
    static bool FUN_001a3c0c(const MtCapsule& capsule, const MtTriangle& triangle, const MtVector3& move, f32* t,
                             MtRayHit* hit, MtRayHit* triangleHit);
    static bool FUN_001a3f94(const MtCapsule& capsule, const MtOBB& box, const MtVector3& move, f32* t, MtRayHit* hit,
                             MtRayHit* boxHit);
    static bool FUN_001a42fc(const MtCapsule& capsule, const MtAABB& box, const MtVector3& move, f32* t, MtRayHit* hit,
                             MtRayHit* boxHit);
    static bool FUN_0019ea58(const MtAABB& box, const MtSphere& sphere, const MtVector3& move, f32* t, MtRayHit* hit,
                             MtRayHit* sphereHit);
    static bool FUN_0019ebf4(const MtAABB& box, const MtCapsule& capsule, const MtVector3& move, f32* t, MtRayHit* hit,
                             MtRayHit* capsuleHit);
    static bool FUN_0019ede0(const MtAABB& box, const MtAABB& other, const MtVector3& move, f32* t, MtRayHit* hit,
                             MtRayHit* otherHit);
    static bool FUN_0019e61c(const MtAABB& box, const MtOBB& other, const MtVector3& move, f32* t, MtRayHit* hit,
                             MtRayHit* otherHit);
    static bool FUN_0019e7b0(const MtAABB& box, const MtPlane& plane, const MtVector3& move, f32* t, MtRayHit* hit,
                             MtRayHit* planeHit);
    static bool FUN_0019ed88(const MtAABB& box, const MtPlaneXZ& plane, const MtVector3& move, f32* t, MtRayHit* hit,
                             MtRayHit* planeHit);
    // unk0 is probably how close counts as meeting.
    static bool FUN_0019e178(const MtAABB& box, const MtTriangle& triangle, const MtVector3& move, f32* t,
                             MtRayHit* hit, MtRayHit* triangleHit, f32 unk0);
    static bool FUN_001a4664(const MtCapsule& capsule, const MtSphere& sphere, const MtVector3& move, f32* t,
                             MtRayHit* hit, MtRayHit* sphereHit);
    static bool FUN_001a49c4(const MtCapsule& capsule, const MtCapsule& other, const MtVector3& move, f32* t,
                             MtRayHit* hit, MtRayHit* otherHit);
    static bool FUN_0019b244(const MtLineSegment& segment, const MtSphere& sphere, f32* t, MtRayHit* hit,
                             MtRayHit* sphereHit);
    static bool FUN_0019b6c0(const MtLineSegment& segment, const MtCapsule& capsule, f32* t, MtRayHit* hit,
                             MtRayHit* capsuleHit);
    static bool FUN_0019aacc(const MtLineSegment& segment, const MtAABB& box, f32* t, MtRayHit* hit, MtRayHit* boxHit);
    static bool FUN_00199f10(const MtLineSegment& segment, const MtOBB& box, f32* t, MtRayHit* hit, MtRayHit* boxHit);
    static bool FUN_0019be24(const MtLineSegment& segment, const MtPlaneXZ& plane, f32* t, MtRayHit* hit,
                             MtRayHit* planeHit);
    static bool FUN_001998b8(const MtLineSegment& segment, const MtTriangle& triangle, f32* t, MtRayHit* hit,
                             MtRayHit* triangleHit);

    // The same with both shapes moving.
    static bool FUN_001b743c(const MtSphere& sphere, const MtCapsule& capsule, const MtVector3& move,
                             const MtVector3& capsuleMove, f32* t, MtRayHit* hit, MtRayHit* capsuleHit);
    static bool FUN_001b7690(const MtSphere& sphere, const MtSphere& other, const MtVector3& move,
                             const MtVector3& otherMove, f32* t, MtRayHit* hit, MtRayHit* otherHit);
    static bool FUN_001b7a2c(const MtCapsule& capsule, const MtSphere& sphere, const MtVector3& move,
                             const MtVector3& sphereMove, f32* t, MtRayHit* hit, MtRayHit* sphereHit);
    static bool FUN_001b7c80(const MtCapsule& capsule, const MtCapsule& other, const MtVector3& move,
                             const MtVector3& otherMove, f32* t, MtRayHit* hit, MtRayHit* otherHit);
};

#endif
