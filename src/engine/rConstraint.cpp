#include "engine/rConstraint.h"
#include "engine/MtPropertyList.h"

rConstraint::MyDTI rConstraint::DTI("rConstraint", dtiOf<cResource>(), sizeof(rConstraint), 0, 1);

MtObject* rConstraint::MyDTI::newInstance() const {
    return 0;
}

void rConstraint::vf10(MtPropertyList* list) {
    cResource::vf10(list);
    list->FUN_002234b8(MtProperty(this, "mPri", &mPri));
    list->FUN_002234b8(MtProperty(this, "mID", &mID));
}

rConstraint::rConstraint() : mID(0), mPri(1000) {
}

rConstraint::~rConstraint() {
}
