#include "engine/MtMatrix.h"

void MtMatrix::FUN_0066c6f8(const MtVector3& eye, const MtVector3& target, const MtVector3& up) {
    MtVector3 front = target - eye;
    front = MtNormalize(front);
    MtVector3 side = MtCross(up, front);
    side = MtNormalize(side);
    MtVector3 top = MtCross(front, side);
    MtVector3 pos(eye);

    v[0].x = -side.x;
    v[1].x = -side.y;
    v[2].x = -side.z;
    v[3].x = MtDot(side, pos);
    v[0].y = top.x;
    v[1].y = top.y;
    v[2].y = top.z;
    v[3].y = -MtDot(top, pos);
    v[0].z = -front.x;
    v[1].z = -front.y;
    v[2].z = -front.z;
    v[3].z = MtDot(front, pos);
    v[0].w = 0.0f;
    v[1].w = 0.0f;
    v[2].w = 0.0f;
    v[3].w = 1.0f;
}
