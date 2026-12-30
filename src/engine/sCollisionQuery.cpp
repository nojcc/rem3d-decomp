// The tests against the sbcs that make the work of one and hand it on.
#include "engine/MtGeomCapsule.h"
#include "engine/MtGeomLineSegment.h"
#include "engine/MtGeomOBB.h"
#include "engine/MtGeomRay.h"
#include "engine/MtGeomRayY.h"
#include "engine/MtGeomSphere.h"
#include "engine/Unk0017b300.h"
#include "engine/sCollision.h"

#ifdef NON_MATCHING
// Before the work is made the original makes a call that the linker removed, probably to an empty function; it has
// no address to name. The same is true of the five below.
bool sCollision::FUN_0014ca7c(MtVector3& pos, const MtVector3& prev, const MtSphere& sphere, TriangleInfo* hit,
                              const Unk0017b300& param) {
    Unk0014c964 work;
    FUN_0016e194(work, param, false);
    return FUN_0015082c(pos, prev, sphere, hit, param, work);
}

bool sCollision::FUN_0014cb1c(MtVector3& pos, const MtVector3& prev, const MtCapsule& capsule, TriangleInfo* hit,
                              const Unk0017b300& param) {
    Unk0014c964 work;
    FUN_0016fafc(work, param, false);
    return FUN_00150954(pos, prev, capsule, hit, param, work);
}

bool sCollision::FUN_0014fa30(MtVector3& pos, const MtVector3& prev, const MtSphere& sphere, TriangleInfo* hit,
                              const Unk0017b300& param) {
    Unk0014c964 work;
    FUN_0016e194(work, param, true);
    return FUN_0015082c(pos, prev, sphere, hit, param, work);
}

bool sCollision::FUN_0014fad0(MtVector3& pos, const MtVector3& prev, const MtSphere& sphere, const Unk0017b300& param) {
    Unk0014c964 work;
    FUN_0016e194(work, param, true);
    return FUN_0015082c(pos, prev, sphere, 0, param, work);
}

bool sCollision::FUN_0014fb70(MtVector3& pos, const MtVector3& prev, const MtCapsule& capsule, TriangleInfo* hit,
                              const Unk0017b300& param) {
    Unk0014c964 work;
    FUN_0016fafc(work, param, true);
    return FUN_00150954(pos, prev, capsule, hit, param, work);
}

bool sCollision::FUN_00154d94(MtVector3& pos, const MtVector3& prev, const MtCapsule& capsule, Unk00152a88* filter,
                              TriangleInfo* hit, const Unk0017b300& param) {
    Unk0014c964 work;
    FUN_0016fafc(work, param, false);
    work.unk104 = filter;
    return FUN_0015f248(pos, prev, capsule, hit, param, work);
}
#endif

bool sCollision::FUN_001599d4(const MtAABB& box, Unk0014c964& work) {
    MtGeomAABB shape;
    shape.mAABB = box;
    return FUN_00169e98(&shape, work);
}

#ifdef NON_MATCHING
template <class T> bool sCollision::testPart(T* shape, Sbc* sbc, u32 index, Unk0014c964& work, u32 thread) {
    rCollision* mesh = sbc->unk54;
    const Unk0017b300* param = work.unkD8;
    const Sbc* except = param->unk34 == 1 ? param->unk38 : 0;
    if (!sbc->getParts(index)->mFlgActive || sbc == except) {
        return false;
    }
    u32 sbcIndex = sbc->mSbcArrayIndex;
    SbcInfo info;
    work.unkE8 = &info;
    work.unkE0 = sbc;
    work.unkD0 = shape;
    work.unk128 = thread;
    info.FUN_0017b664(sbcIndex, index, unk54[thread + 1], unk54[thread]);
    MtGeomAABB box;
    MtGeomLineSegment line;
    MtGeometry* local;
    if (!work.unkF4) {
        if (static_cast<u8>(shape->mType) == 2) {
            local = &line;
        } else {
            local = &box;
        }
        if (work.unk00 && work.unk04[work.unk98].unk10) {
            (work.unk00->*work.unk04[work.unk98].unk10)(local, info, work.unkD4);
        }
    } else {
        if (work.unk00 && work.unk04[work.unk98].unk10) {
            (work.unk00->*work.unk04[work.unk98].unk10)(0, info, work.unkD4);
        }
        local = work.unk100;
    }
    return mesh->FUN_00140400(index, local, this, &sCollision::FUN_00163c04, work, thread);
}

// The original has the seven copies in place, two of the cases at the ends of the tests of the type; where the
// compiler puts them has not been worked on.
bool sCollision::FUN_001747e0(MtGeometry* shape, Sbc* sbc, u32 index, Unk0014c964& work, u32 thread) {
    switch (static_cast<u8>(shape->mType)) {
        case 2:
            return testPart(static_cast<MtGeomLineSegment*>(shape), sbc, index, work, thread);
        case 3:
            return testPart(static_cast<MtGeomRay*>(shape), sbc, index, work, thread);
        case 5:
            return testPart(static_cast<MtGeomSphere*>(shape), sbc, index, work, thread);
        case 6:
            return testPart(static_cast<MtGeomCapsule*>(shape), sbc, index, work, thread);
        case 7:
            return testPart(static_cast<MtGeomAABB*>(shape), sbc, index, work, thread);
        case 8:
            return testPart(static_cast<MtGeomOBB*>(shape), sbc, index, work, thread);
        case 21:
            return testPart(static_cast<MtGeomRayY*>(shape), sbc, index, work, thread);
        default:
            return false;
    }
}
#endif
