#include "engine/MtIntersect.h"
#include "engine/MtCapsule.h"
#include "engine/MtSphere.h"
#include "engine/MtLineSegment.h"
#include "engine/MtLine.h"
#include "engine/MtRay.h"
#include "engine/MtRayY.h"

#include <float.h>

bool Unk001a0bcc::FUN_001b144c(const MtAABB& box, const MtRay& ray, MtRayHit* hit, f32* rayT) {
    f32 t = 0.0f;
    bool result = false;
    if (FUN_001947f0(box, ray, &t) < FLT_EPSILON) {
        result = true;
    }
    if (hit) {
        MtVector3 point;
        point = ray.dir * t + ray.from;
        if (FUN_001b1e94(box, point, hit)) {
            result = true;
        }
    }
    if (rayT) {
        *rayT = t;
    }
    return result;
}

bool Unk001a0bcc::FUN_001b1518(const MtAABB& box, const MtLine& line, MtRayHit* hit, f32* lineT) {
    f32 t = 0.0f;
    bool result = false;
    if (FUN_001949b0(box, line, &t) < FLT_EPSILON) {
        result = true;
    }
    if (hit) {
        MtVector3 point;
        point = line.dir * t + line.from;
        if (FUN_001b1e94(box, point, hit)) {
            result = true;
        }
    }
    if (lineT) {
        *lineT = t;
    }
    return result;
}

bool Unk001a0bcc::FUN_001c3bd0(const MtAABB& box, const MtLineSegment& segment) {
    f32 t;
    return FUN_001c3be0(box, segment, &t);
}

bool Unk001a0bcc::FUN_001c3fa8(const MtOBB& box, const MtAABB& other) {
    return FUN_001c3fb8(other, box);
}

bool Unk001a0bcc::FUN_001c4104(const MtAABB& box, const MtRay& ray) {
    f32 t;
    return FUN_001c4114(box, ray, &t);
}

bool Unk001a0bcc::FUN_001c43b0(const MtAABB& box, const MtLine& line) {
    f32 t;
    return FUN_001c43c0(box, line, &t);
}

bool Unk001a0bcc::FUN_001a7d00(const MtTriangle& triangle, const MtLineSegment& segment, MtRayHit* hit, f32* segmentT) {
    f32 unk0, unk1;
    MtVector3 point;
    return FUN_001966c0(triangle, segment, &point, &unk0, &unk1, hit, segmentT, 0);
}

bool Unk001a0bcc::FUN_001bdf5c(const MtTriangle& triangle, const MtLineSegment& segment) {
    MtVector3 point;
    return FUN_001bdf80(triangle, segment, &point);
}

bool Unk001a0bcc::FUN_001c0c08(const MtLineSegment& segment, const MtVector3& pos) {
    f32 t = 0.0f;
    return Unk001a0bcc::FUN_00192b90(segment, pos, &t) < FLT_EPSILON;
}

bool Unk001a0bcc::FUN_001c0c3c(const MtLineSegment& segment, const MtLineSegment& other) {
    return FUN_00192c88(segment, other, 0, 0) < FLT_EPSILON;
}

bool Unk001a0bcc::FUN_001befac(const MtTriangle& triangle, const MtRay& ray) {
    f32 unk0;
    MtVector3 point;
    return FUN_001befd4(triangle, ray, &point, &unk0);
}

bool Unk001a0bcc::FUN_001bf984(const MtTriangle& triangle, const MtLine& line) {
    f32 unk0;
    MtVector3 point;
    return FUN_001bf9ac(triangle, line, &point, &unk0);
}

bool Unk001a0bcc::FUN_001bfc80(const MtTriangle& triangle, const MtSphere& sphere) {
    MtVector3 center = sphere.getPos();
    return FUN_00192554(triangle, center) - sphere.r * sphere.r <= 0.001f;
}

bool Unk001a0bcc::FUN_001c0af8(const MtLineSegment& segment, const MtPlane& plane) {
    f32 t;
    return FUN_001c0b10(segment, plane, &t, FLT_EPSILON);
}
