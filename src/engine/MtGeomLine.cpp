#include "engine/MtGeometry.h"

MtGeomLine::MyDTI MtGeomLine::DTI("MtGeomLine", dtiOf<MtGeometry>(), sizeof(MtGeomLine));

void MtGeomLine::vf30(const MtGeometry& other) {
    unk08 = static_cast<const MtGeomLine&>(other).unk08;
}
