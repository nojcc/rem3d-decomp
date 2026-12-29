#ifndef ENGINE_MT_MATRIX_H
#define ENGINE_MT_MATRIX_H

#include "engine/MtVector.h"

// A 4x4 matrix, one row after another; the last row is probably the translation.
struct __attribute__((aligned(8))) MtMatrix {
    MtVector4 v[4];

    MtMatrix() {
    }
    MtMatrix(const MtMatrix& m) {
        *this = m;
    }
    MtMatrix& operator=(const MtMatrix& m) {
        v[0] = m.v[0];
        v[1] = m.v[1];
        v[2] = m.v[2];
        v[3] = m.v[3];
        return *this;
    }

    bool operator!=(const MtMatrix& m) const {
        return v[0] != m.v[0] || v[1] != m.v[1] || v[2] != m.v[2] || v[3] != m.v[3];
    }

    // The identity, through a reference; the name is ours.
    static const MtMatrix& identity();

    // Makes this the view matrix of a camera at eye looking at target.
    void FUN_0066c6f8(const MtVector3& eye, const MtVector3& target, const MtVector3& up);
    // Makes this a perspective projection; fovy is in radians.
    void FUN_0066d114(f32 near, f32 far, f32 fovy, f32 aspect);
    // The angles of its rotation; uCoord::getAngle picks one by its order, 0 to 5 in the order declared here.
    MtVector3 FUN_0071b420() const;
    MtVector3 FUN_0071b4fc() const;
    MtVector3 FUN_0071b5dc() const;
    MtVector3 FUN_0071b6bc() const;
    MtVector3 FUN_0071b798() const;
    MtVector3 FUN_0071b874() const;
};

extern const MtMatrix DAT_008edb80; // identity

inline const MtMatrix& MtMatrix::identity() {
    return DAT_008edb80;
}

// A row of a matrix taken through another one. The name is ours.
inline MtVector4 rowTimes(const MtVector4& a, const MtMatrix& b) {
    return MtVector4(a.x * b.v[0].x + a.y * b.v[1].x + a.z * b.v[2].x + a.w * b.v[3].x,
                     a.x * b.v[0].y + a.y * b.v[1].y + a.z * b.v[2].y + a.w * b.v[3].y,
                     a.x * b.v[0].z + a.y * b.v[1].z + a.z * b.v[2].z + a.w * b.v[3].z,
                     a.x * b.v[0].w + a.y * b.v[1].w + a.z * b.v[2].w + a.w * b.v[3].w);
}

// The point moved by the matrix. The name is ours.
inline MtVector3 transform(const MtMatrix& m, const MtVector3& p) {
    f32 x = p.x, y = p.y, z = p.z;
    return MtVector3(m.v[0].x * x + m.v[1].x * y + m.v[2].x * z + m.v[3].x,
                     m.v[0].y * x + m.v[1].y * y + m.v[2].y * z + m.v[3].y,
                     m.v[0].z * x + m.v[1].z * y + m.v[2].z * z + m.v[3].z);
}

#endif
