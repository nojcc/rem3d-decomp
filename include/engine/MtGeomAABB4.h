#ifndef ENGINE_MT_GEOM_AABB4_H
#define ENGINE_MT_GEOM_AABB4_H

#include "engine/MtGeometry.h"
#include "engine/MtVector3x4.h"

// Probably four axis-aligned boxes, one component to a register: the executable's type name is aabb4. The
// struct's name is ours.
struct MtAABB4 {
    MtVector3x4 min;
    MtVector3x4 max;

    // The box around all four.
    void get(MtAABB* out) const {
        out->min.x = minOf(min.x);
        out->min.y = minOf(min.y);
        out->min.z = minOf(min.z);
        out->max.x = maxOf(max.x);
        out->max.y = maxOf(max.y);
        out->max.z = maxOf(max.z);
    }

  private:
    // The least and the greatest of a register's four values.
    static f32 minOf(const MtLane4& lanes) {
        const f32* v = &lanes.x;
        f32 a = MtMin(v[0], v[1]);
        f32 b = MtMin(v[2], v[3]);
        return MtMin(a, b);
    }
    static f32 maxOf(const MtLane4& lanes) {
        const f32* v = &lanes.x;
        f32 a = MtMax(v[0], v[1]);
        f32 b = MtMax(v[2], v[3]);
        return MtMax(a, b);
    }
};

class MtGeomAABB4 : public MtGeometry {
    MT_CLASS(MtGeomAABB4)

    MtGeomAABB4() {
        mType = 0x12;
    }
    virtual ~MtGeomAABB4();
    virtual void vf10(MtPropertyList* list);
    virtual void vf20(MtAABB* out) const;
    virtual void vf24(MtSphere* out) const;
    virtual void vf30(const MtGeometry& other);

    MtAABB4 mAABB4;
};

#endif
