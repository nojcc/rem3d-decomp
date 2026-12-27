#include "engine/rCnsMatrix.h"
#include "engine/MtPropertyList.h"
#include "engine/Unk001e6d3c.h"

rCnsMatrix::MyDTI rCnsMatrix::DTI("rCnsMatrix", dtiOf<rConstraint>(), sizeof(rCnsMatrix), 0, 0);

MtObject* rCnsMatrix::MyDTI::newInstance() const {
    return new rCnsMatrix;
}

void rCnsMatrix::vf10(MtPropertyList* list) {
    rConstraint::vf10(list);
    list->FUN_002234b8(MtProperty(this, "mJoint", &mJoint));
    list->FUN_002234b8(MtProperty(this, "mMat", &mMat));
}

bool rCnsMatrix::vf2C(MtStream& stream) {
    Unk001e6d3c reader;
    if (!reader.FUN_001e6d3c(stream, 0, this, 0)) {
        return false;
    }
    return true;
}
