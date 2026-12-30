#include "engine/MtGeomAABB4.h"
#include "engine/MtPropertyList.h"

#include <math.h>

MtGeomAABB4::MyDTI MtGeomAABB4::DTI("MtGeomAABB4", dtiOf<MtGeometry>(), sizeof(MtGeomAABB4));

MT_NEW_INSTANCE(MtGeomAABB4)

MtGeomAABB4::~MtGeomAABB4() {
}

void MtGeomAABB4::vf10(MtPropertyList* list) {
    MtGeometry::vf10(list);
    list->FUN_002234b8(MtProperty(this, "mAABB4", &mAABB4));
}

void MtGeomAABB4::vf30(const MtGeometry& other) {
    mAABB4 = static_cast<const MtGeomAABB4&>(other).mAABB4;
}

void MtGeomAABB4::vf20(MtAABB* out) const {
    mAABB4.get(out);
}

#ifdef NON_MATCHING
void MtGeomAABB4::vf24(MtSphere* out) const {
    MtAABB box;
    vf20(&box);
    out->pos.x = (box.min.x + box.max.x) * 0.5f;
    out->pos.y = (box.min.y + box.max.y) * 0.5f;
    out->pos.z = (box.min.z + box.max.z) * 0.5f;
    out->r = MtLength(box.max.x - out->pos.x, box.max.y - out->pos.y, box.max.z - out->pos.z);
}
#endif
