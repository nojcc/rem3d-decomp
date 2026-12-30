#include "engine/MtGeometry.h"
#include "engine/MtPropertyList.h"

MtObject* MtGeomConvex::MyDTI::newInstance() const {
    return 0;
}

// MtGeometry's is here too: MtGeomConvex's has it in place and reads the same constant table.
void MtGeometry::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mType", &mType, MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_2000));
}

void MtGeomConvex::vf10(MtPropertyList* list) {
    MtGeometry::vf10(list);
    list->FUN_002234b8(MtProperty(this, "mMargin", &mMargin, MtProperty::ATTR_2000));
}

void MtGeomConvex::vf18(Unk002223f4& source) {
}

void MtGeomConvex::vf30(const MtGeometry& other) {
}

MtVector4 MtGeomConvex::vfC8(const MtVector3& dir) const {
    MtVector4 point;
    point.x = DAT_008edab0.x;
    point.y = DAT_008edab0.y;
    point.z = DAT_008edab0.z;
    point.w = 0.0f;
    return point;
}
