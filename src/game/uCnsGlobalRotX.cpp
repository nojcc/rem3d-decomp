#include "game/uCnsGlobalRotX.h"
#include "engine/MtPropertyList.h"

namespace mercs {

uCnsGlobalRotX::MyDTI uCnsGlobalRotX::DTI("uCnsGlobalRotX", dtiOf<uConstraint>(), sizeof(uCnsGlobalRotX), 0, 0, 0, 1);

MT_NEW_INSTANCE(uCnsGlobalRotX)

void uCnsGlobalRotX::vf10(MtPropertyList* list) {
    uConstraint::vf10(list);
    list->FUN_002234b8(MtProperty(this, "mJointNo", &mJointNo));
    list->FUN_002234b8(MtProperty(this, "mRotateX", &mRotateX));
}

void uCnsGlobalRotX::vf3C() {
    uConstraint::vf3C();
}

void uCnsGlobalRotX::vf20() {
    uConstraint::vf20();
}

void uCnsGlobalRotX::vf18() {
    uConstraint::vf18();
    vf58();
}

void uCnsGlobalRotX::vf5C() {
    FUN_001d4bb4();
}

void uCnsGlobalRotX::vf58() {
    FUN_001d442c(vf68(), mJointNo);
}

} // namespace mercs
