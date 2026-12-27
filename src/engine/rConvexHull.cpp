#include "engine/cGeomConvexHull.h"
#include "engine/rConvexHull.h"
#include "engine/MtPropertyList.h"
#include "engine/Unk001de250.h"

#include <math.h>

cGeomConvexHull::MyDTI cGeomConvexHull::DTI("cGeomConvexHull", dtiOf<MtGeomConvex>(), sizeof(cGeomConvexHull));
rConvexHull::MyDTI rConvexHull::DTI("rConvexHull", dtiOf<cResource>(), sizeof(rConvexHull));

MT_NEW_INSTANCE(rConvexHull)

rConvexHull::~rConvexHull() {
    vf3C();
}

void rConvexHull::vf10(MtPropertyList* list) {
    cResource::vf10(list);
}

bool rConvexHull::vf2C(MtStream& stream) {
    Unk001de250 reader(&stream, 0x1000);
    mMagic = reader.vf0C();
    u8 version = reader.vf0C();
    mVersion = version;
    if (mMagic != 0x4c5548 || version != 2) {
        return false;
    }
    unk68 = reader.vf0C();
    if (unk6C) {
        DTI.getAllocator()->memFree(unk6C);
        unk6C = 0;
    }
    unk6C = static_cast<MtVector3*>(DTI.getAllocator()->memAlloc(unk68 * sizeof(MtVector3), 16));
    for (u32 i = 0; i < unk68; i++) {
        unk6C[i].x = reader.FUN_001ddff0();
        unk6C[i].y = reader.FUN_001ddff0();
        unk6C[i].z = reader.FUN_001ddff0();
    }
    if (unk70) {
        DTI.getAllocator()->memFree(unk70);
        unk70 = 0;
    }
    unk70 = static_cast<u32*>(DTI.getAllocator()->memAlloc(unk68 * sizeof(u32), 16));
    for (u32 i = 0; i < unk68; i++) {
        unk70[i] = reader.vf0C();
    }
    unk74 = reader.vf0C();
    if (unk78) {
        DTI.getAllocator()->memFree(unk78);
        unk78 = 0;
    }
    unk78 = static_cast<u32*>(DTI.getAllocator()->memAlloc(sizeof(u32) * unk74 * unk68, 16));
    for (u32 i = 0; i < unk68; i++) {
        for (u32 j = 0; j < unk70[i]; j++) {
            unk78[i * unk74 + j] = reader.vf0C();
        }
    }
    mBox.max.x = reader.FUN_001ddff0();
    mBox.max.y = reader.FUN_001ddff0();
    mBox.max.z = reader.FUN_001ddff0();
    mBox.min.x = reader.FUN_001ddff0();
    mBox.min.y = reader.FUN_001ddff0();
    mBox.min.z = reader.FUN_001ddff0();
    mSphere.pos.x = reader.FUN_001ddff0();
    mSphere.pos.y = reader.FUN_001ddff0();
    mSphere.pos.z = reader.FUN_001ddff0();
    mSphere.r = reader.FUN_001ddff0();
    return true;
}

void rConvexHull::vf3C() {
    if (unk78) {
        DTI.getAllocator()->memFree(unk78);
        unk78 = 0;
    }
    if (unk70) {
        DTI.getAllocator()->memFree(unk70);
        unk70 = 0;
    }
    if (unk6C) {
        DTI.getAllocator()->memFree(unk6C);
        unk6C = 0;
    }
    unk68 = 0;
    unk74 = 0;
    mBox.max = DAT_008edab0;
    mBox.min = DAT_008edab0;
    mSphere.pos.x = DAT_008edab0.x;
    mSphere.pos.y = DAT_008edab0.y;
    mSphere.pos.z = DAT_008edab0.z;
    mSphere.r = 0.0f;
}

// The name is ours.
static inline void set(MtFloat3& out, const MtVector3& v) {
    out.x = v.x;
    out.y = v.y;
    out.z = v.z;
}

cResource* cGeomConvexHull::getResource() {
    return mpResource;
}

void cGeomConvexHull::setResource(cResource* res) {
    if (mpResource) {
        mpResource->FUN_00697960();
        mpResource = 0;
    }
    mpResource = static_cast<rConvexHull*>(res);
    if (mpResource) {
        mpResource->FUN_00697924();
    }
}

MtMatrix cGeomConvexHull::getTransform() {
    return mTransform;
}

void cGeomConvexHull::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "Resource", "resource",
                                  reinterpret_cast<MtProperty::GetResource>(&cGeomConvexHull::getResource),
                                  static_cast<MtProperty::SetResource>(&cGeomConvexHull::setResource), 0x10));
    list->FUN_002234b8(MtProperty(this, "Transform", MtProperty::TYPE_MATRIX, &cGeomConvexHull::getTransform,
                                  &cGeomConvexHull::FUN_0024d830));
}

void cGeomConvexHull::vf30(const MtGeometry& other) {
    const cGeomConvexHull& hull = static_cast<const cGeomConvexHull&>(other);
    mTransform = hull.mTransform;
    unk60 = hull.unk60;
}

// Differs from the original in how the product is scheduled: there all sixteen sums are built in registers first.
#ifdef NON_MATCHING
// A row of a matrix taken through another one. The name is ours.
static inline MtVector4 rowTimes(const MtVector4& a, const MtMatrix& b) {
    return MtVector4(a.x * b.v[0].x + a.y * b.v[1].x + a.z * b.v[2].x + a.w * b.v[3].x,
                     a.x * b.v[0].y + a.y * b.v[1].y + a.z * b.v[2].y + a.w * b.v[3].y,
                     a.x * b.v[0].z + a.y * b.v[1].z + a.z * b.v[2].z + a.w * b.v[3].z,
                     a.x * b.v[0].w + a.y * b.v[1].w + a.z * b.v[2].w + a.w * b.v[3].w);
}

void cGeomConvexHull::vf2C(const MtGeometry& other, const MtMatrix& matrix) {
    const MtMatrix& a = static_cast<const cGeomConvexHull&>(other).mTransform;
    MtMatrix placed;
    for (u32 i = 0; i < 4; i++) {
        placed.v[i] = rowTimes(a.v[i], matrix);
    }
    FUN_0024d830(placed);
}
#endif

cGeomConvexHull::cGeomConvexHull() : MtGeomConvex(0) {
    mType = 10;
    unk10 = DAT_008edab0;
    mpResource = 0;
    mTransform = MtMatrix::identity();
    unk60 = MtMatrix::identity();
}

cGeomConvexHull::~cGeomConvexHull() {
    if (mpResource) {
        mpResource->FUN_00697960();
        mpResource = 0;
    }
}

// The resource's sphere, moved and transformed. Differs from the original in the registers: there every element of the
// matrix is loaded once, ours loads some again.
#ifdef NON_MATCHING
void cGeomConvexHull::vf24(MtSphere* sphere) const {
    *sphere = mpResource->mSphere;
    sphere->pos.x += unk10.x;
    sphere->pos.y += unk10.y;
    sphere->pos.z += unk10.z;
    const MtMatrix& m = mTransform;
    f32 a = lengthSq(m.v[0]), b = lengthSq(m.v[1]), c = lengthSq(m.v[2]);
    f32 scale = sqrtf(a > b ? maxOf(a, c) : maxOf(b, c));
    MtSphere moved;
    set(moved.pos, transform(m, MtVector3(sphere->pos.x, sphere->pos.y, sphere->pos.z)));
    moved.r = sphere->r * scale;
    *sphere = moved;
}
#endif

MT_NEW_INSTANCE(cGeomConvexHull)
