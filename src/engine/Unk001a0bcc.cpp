#include "engine/MtIntersect.h"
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
