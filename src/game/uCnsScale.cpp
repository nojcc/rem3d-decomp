#include "game/uCnsScale.h"
#include "engine/MtPropertyList.h"

namespace mercs {

uCnsScale::MyDTI uCnsScale::DTI("uCnsScale", dtiOf<uConstraint>(), sizeof(uCnsScale), 0, 0, 0, 1);

MT_NEW_INSTANCE(uCnsScale)

void uCnsScale::vf10(MtPropertyList* list) {
    uConstraint::vf10(list);
    list->FUN_002234b8(MtProperty(this, "mJointNo", &mJointNo));
    list->FUN_002234b8(MtProperty(this, "mScale", &mScale));
}

void uCnsScale::vf3C() {
    uConstraint::vf3C();
}

void uCnsScale::vf20() {
    uConstraint::vf20();
}

void uCnsScale::vf18() {
    uConstraint::vf18();
    vf58();
}

// The name is ours.
inline f32 lerp(const f32& a, const f32& b, const f32& t) {
    return a + (b - a) * t;
}

void uCnsScale::vf54(uModel::Joint* joint, uModel* model) {
    if (!mEnable || mBlendWeight <= 0.0f) {
        return;
    }
    f32 scale = lerp(1.0f, mScale, mBlendWeight);
    joint->unk08.v[0] *= scale;
    joint->unk08.v[1] *= scale;
    joint->unk08.v[2] *= scale;
}

void uCnsScale::vf5C() {
    FUN_001d4bb4();
}

void uCnsScale::vf58() {
    FUN_001d442c(vf68(), mJointNo);
}

} // namespace mercs
