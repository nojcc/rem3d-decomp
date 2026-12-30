#ifndef ENGINE_MT_MATRIX_H
#define ENGINE_MT_MATRIX_H

#include "engine/MtQuaternion.h"
#include "engine/MtVector.h"

#include <math.h>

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
    // Makes this the rotation by angles, turned about the axes in the order order names.
    void FUN_001248d0(const MtVector3& angles, u32 order);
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

// The rotation of q into the first three rows of m. The name is ours.
inline void quatToRows(const MtQuaternion& q, MtMatrix& m) {
    f32 x2 = q.x * 2.0f;
    f32 y2 = q.y * 2.0f;
    f32 z2 = q.z * 2.0f;
    f32 wx = q.w * x2;
    f32 wy = q.w * y2;
    f32 wz = q.w * z2;
    f32 xx = q.x * x2;
    f32 xy = q.x * y2;
    f32 xz = q.x * z2;
    f32 yy = q.y * y2;
    f32 yz = q.y * z2;
    f32 zz = q.z * z2;
    m.v[0].x = 1.0f - (yy + zz);
    m.v[0].y = xy + wz;
    m.v[0].z = xz - wy;
    m.v[0].w = 0.0f;
    m.v[1].x = xy - wz;
    m.v[1].y = 1.0f - (xx + zz);
    m.v[1].z = yz + wx;
    m.v[1].w = 0.0f;
    m.v[2].x = xz + wy;
    m.v[2].y = yz - wx;
    m.v[2].z = 1.0f - (xx + yy);
    m.v[2].w = 0.0f;
}

// The rotation of q as a matrix, put into m, which is returned. The name is ours; the original has the calculation in
// place wherever it is used. armcc does not put it in place in a file that uses it twice.
inline MtMatrix& quatToMatrix(const MtQuaternion& q, MtMatrix& m) {
    quatToRows(q, m);
    m.v[3].x = 0.0f;
    m.v[3].y = 0.0f;
    m.v[3].z = 0.0f;
    m.v[3].w = 1.0f;
    return m;
}

// The same, moved to t. The name is ours.
inline MtMatrix& quatTransToMatrix(const MtQuaternion& q, const MtVector3& t, MtMatrix& m) {
    quatToRows(q, m);
    m.v[3][0] = t[0];
    m.v[3][1] = t[1];
    m.v[3][2] = t[2];
    m.v[3][3] = 1.0f;
    return m;
}

// The rotation in the first three rows of m as q. The name is ours; like quatToMatrix it is in place wherever used.
inline void matrixToQuat(MtQuaternion& q, const MtMatrix& m) {
    const u32 next[3] = { 1, 2, 0 };
    f32 trace = m.v[0].x + m.v[1].y + m.v[2].z;
    if (trace > 0.0f) {
        f32 s = sqrtf(trace + 1.0f);
        q.w = s * 0.5f;
        s = 0.5f / s;
        q.x = (m.v[1].z - m.v[2].y) * s;
        q.y = (m.v[2].x - m.v[0].z) * s;
        q.z = (m.v[0].y - m.v[1].x) * s;
    } else {
        u32 i = 0;
        if (m.v[1].y > m.v[0].x) {
            i = 1;
        }
        f32 diag = m.v[i][i];
        if (m.v[2].z > diag) {
            i = 2;
        }
        u32 j = next[i];
        u32 k = next[j];
        f32 s = sqrtf(m.v[i][i] - m.v[j][j] - m.v[k][k] + 1.0f);
        f32* part[3] = { &q.x, &q.y, &q.z };
        *part[i] = s * 0.5f;
        s = 0.5f / s;
        q.w = (m.v[j][k] - m.v[k][j]) * s;
        *part[j] = (m.v[i][j] + m.v[j][i]) * s;
        *part[k] = (m.v[i][k] + m.v[k][i]) * s;
    }
}

// A row of a matrix taken through another one. The name is ours.
inline MtVector4 rowTimes(const MtVector4& a, const MtMatrix& b) {
    return MtVector4(a.x * b.v[0].x + a.y * b.v[1].x + a.z * b.v[2].x + a.w * b.v[3].x,
                     a.x * b.v[0].y + a.y * b.v[1].y + a.z * b.v[2].y + a.w * b.v[3].y,
                     a.x * b.v[0].z + a.y * b.v[1].z + a.z * b.v[2].z + a.w * b.v[3].z,
                     a.x * b.v[0].w + a.y * b.v[1].w + a.z * b.v[2].w + a.w * b.v[3].w);
}

// The vector turned into the matrix's axes. The name is ours.
inline MtVector3 rotate(const MtVector3& v, const MtMatrix& m) {
    return MtVector3(m.v[0].x * v.x + m.v[1].x * v.y + m.v[2].x * v.z, m.v[0].y * v.x + m.v[1].y * v.y + m.v[2].y * v.z,
                     m.v[0].z * v.x + m.v[1].z * v.y + m.v[2].z * v.z);
}

// The point moved by the matrix. The name is ours.
inline MtVector3 transform(const MtMatrix& m, const MtVector3& p) {
    f32 x = p.x, y = p.y, z = p.z;
    return MtVector3(m.v[0].x * x + m.v[1].x * y + m.v[2].x * z + m.v[3].x,
                     m.v[0].y * x + m.v[1].y * y + m.v[2].y * z + m.v[3].y,
                     m.v[0].z * x + m.v[1].z * y + m.v[2].z * z + m.v[3].z);
}

// The product of two matrices, a row at a time. The name is ours.
static inline MtMatrix product(const MtMatrix& a, const MtMatrix& b) {
    MtMatrix out;
    out.v[0] = rowTimes(a.v[0], b);
    out.v[1] = rowTimes(a.v[1], b);
    out.v[2] = rowTimes(a.v[2], b);
    out.v[3] = rowTimes(a.v[3], b);
    return out;
}

// The point through the matrix and divided by its fourth number, or 0 where that is 0. The name is ours.
static inline MtVector3 project(const MtMatrix& m, const MtVector3& p) {
    f32 w = m.v[0].w * p.x + m.v[3].w + (m.v[1].w * p.y + m.v[2].w * p.z);
    f32 inverse = w == 0.0f ? 0.0f : 1.0f / w;
    MtVector3 moved = transform(m, p);
    return MtVector3(moved.x * inverse, moved.y * inverse, moved.z * inverse);
}

// The inverse of a matrix that only turns and moves. The name is ours.
inline MtMatrix inverseRigid(const MtMatrix& m) {
    MtMatrix out;
    out.v[0].x = m.v[0].x;
    out.v[1].x = m.v[0].y;
    out.v[2].x = m.v[0].z;
    out.v[0].y = m.v[1].x;
    out.v[1].y = m.v[1].y;
    out.v[2].y = m.v[1].z;
    out.v[0].z = m.v[2].x;
    out.v[1].z = m.v[2].y;
    out.v[2].z = m.v[2].z;
    out.v[3].x = -(m.v[3].x * out.v[0].x + m.v[3].y * out.v[1].x + m.v[3].z * out.v[2].x);
    out.v[3].y = -(m.v[3].x * out.v[0].y + m.v[3].y * out.v[1].y + m.v[3].z * out.v[2].y);
    out.v[3].z = -(m.v[3].x * out.v[0].z + m.v[3].y * out.v[1].z + m.v[3].z * out.v[2].z);
    out.v[0].w = 0.0f;
    out.v[1].w = 0.0f;
    out.v[2].w = 0.0f;
    out.v[3].w = 1.0f;
    return out;
}

// The matrix that scales each axis. The name is ours.
inline MtMatrix scaling(f32 x, f32 y, f32 z) {
    MtMatrix out;
    out.v[0] = MtVector4(x, 0.0f, 0.0f, 0.0f);
    out.v[1] = MtVector4(0.0f, y, 0.0f, 0.0f);
    out.v[2] = MtVector4(0.0f, 0.0f, z, 0.0f);
    out.v[3] = MtVector4(0.0f, 0.0f, 0.0f, 1.0f);
    return out;
}

// The matrix that only moves to t. The name is ours.
inline void translation(const MtVector3& t, MtMatrix& m) {
    m.v[0].x = 1.0f;
    m.v[0].y = 0.0f;
    m.v[0].z = 0.0f;
    m.v[0].w = 0.0f;
    m.v[1].x = 0.0f;
    m.v[1].y = 1.0f;
    m.v[1].z = 0.0f;
    m.v[1].w = 0.0f;
    m.v[2].x = 0.0f;
    m.v[2].y = 0.0f;
    m.v[2].z = 1.0f;
    m.v[2].w = 0.0f;
    m.v[3].x = t.x;
    m.v[3].y = t.y;
    m.v[3].z = t.z;
    m.v[3].w = 1.0f;
}

// The rotation about x by an angle. The name is ours.
inline void rotationX(f32 angle, MtMatrix& m) {
    f32 s = sinf(angle);
    f32 c = cosf(angle);
    m.v[0] = MtVector4(1.0f, 0.0f, 0.0f, 0.0f);
    m.v[1] = MtVector4(0.0f, c, s, 0.0f);
    m.v[2] = MtVector4(0.0f, -s, c, 0.0f);
    m.v[3] = MtVector4(0.0f, 0.0f, 0.0f, 1.0f);
}

// The rotation about y by an angle. The name is ours.
inline void rotationY(f32 angle, MtMatrix& m) {
    f32 s = sinf(angle);
    f32 c = cosf(angle);
    m.v[0] = MtVector4(c, 0.0f, -s, 0.0f);
    m.v[1] = MtVector4(0.0f, 1.0f, 0.0f, 0.0f);
    m.v[2] = MtVector4(s, 0.0f, c, 0.0f);
    m.v[3] = MtVector4(0.0f, 0.0f, 0.0f, 1.0f);
}

// The rotation about x, then y, then z, by those angles. The name is ours.
inline void rotationXYZ(f32 x, f32 y, f32 z, MtMatrix& m) {
    f32 sx = sinf(x), sy = sinf(y), sz = sinf(z);
    f32 cx = cosf(x), cy = cosf(y), cz = cosf(z);
    m.v[0].x = cz * cy;
    m.v[0].y = sz * cy;
    m.v[0].z = -sy;
    m.v[0].w = 0.0f;
    m.v[1].x = cz * sy * sx - sz * cx;
    m.v[1].y = cz * cx + sz * sy * sx;
    m.v[1].z = cy * sx;
    m.v[1].w = 0.0f;
    m.v[2].x = sz * sx + cz * sy * cx;
    m.v[2].y = sz * sy * cx - cz * sx;
    m.v[2].z = cy * cx;
    m.v[2].w = 0.0f;
    m.v[3].x = 0.0f;
    m.v[3].y = 0.0f;
    m.v[3].z = 0.0f;
    m.v[3].w = 1.0f;
}

#endif
