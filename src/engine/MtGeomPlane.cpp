#include "engine/MtGeomPlane.h"
#include "engine/MtGeomPlaneXZ.h"
#include "engine/MtPropertyList.h"

MtGeomPlane::MyDTI MtGeomPlane::DTI("MtGeomPlane", dtiOf<MtGeometry>(), sizeof(MtGeomPlane));
MtGeomPlaneXZ::MyDTI MtGeomPlaneXZ::DTI("MtGeomPlaneXZ", dtiOf<MtGeometry>(), sizeof(MtGeomPlaneXZ));

// MtGeomPlaneXZ is here too: its property list reads the same constant table as MtGeomPlane's.

MT_NEW_INSTANCE(MtGeomPlane)

MtGeomPlane::~MtGeomPlane() {
}

void MtGeomPlane::vf10(MtPropertyList* list) {
    MtGeometry::vf10(list);
    list->FUN_002234b8(MtProperty(this, "mPlane", &mPlane));
}

void MtGeomPlane::vf30(const MtGeometry& other) {
    mPlane = static_cast<const MtGeomPlane&>(other).mPlane;
}

MT_NEW_INSTANCE(MtGeomPlaneXZ)

MtGeomPlaneXZ::~MtGeomPlaneXZ() {
}

void MtGeomPlaneXZ::vf10(MtPropertyList* list) {
    MtGeometry::vf10(list);
    list->FUN_002234b8(MtProperty(this, "mPlaneXZ", &mPlaneXZ));
}

void MtGeomPlaneXZ::vf30(const MtGeometry& other) {
    mPlaneXZ = static_cast<const MtGeomPlaneXZ&>(other).mPlaneXZ;
}
