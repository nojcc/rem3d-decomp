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
};

extern const MtMatrix DAT_008edb80; // identity

inline const MtMatrix& MtMatrix::identity() {
    return DAT_008edb80;
}

#endif
