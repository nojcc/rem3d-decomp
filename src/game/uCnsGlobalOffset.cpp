#include "game/uCnsGlobalOffset.h"
#include "engine/MtPropertyList.h"

namespace mercs {

uCnsGlobalOffset::MyDTI uCnsGlobalOffset::DTI("uCnsGlobalOffset", dtiOf<uConstraint>(), sizeof(uCnsGlobalOffset), 0, 0,
                                              0, 1);

MT_NEW_INSTANCE(uCnsGlobalOffset)

void uCnsGlobalOffset::vf10(MtPropertyList* list) {
    uConstraint::vf10(list);
    list->FUN_002234b8(MtProperty(this, "mJointNo", &mJointNo));
    list->FUN_002234b8(MtProperty(this, "mOffset", &mOffset));
}

void uCnsGlobalOffset::vf3C() {
    uConstraint::vf3C();
}

void uCnsGlobalOffset::vf20() {
    uConstraint::vf20();
}

void uCnsGlobalOffset::vf18() {
    uConstraint::vf18();
    vf58();
}

// The order in which the four products are loaded and added differs.
#ifdef NON_MATCHING
void uCnsGlobalOffset::vf54(uModel::Joint* joint, uModel* model) {
    if (!mEnable || mBlendWeight <= 0.0f) {
        return;
    }
    const MtMatrix& m = model->unkB0;
    MtVector4 offset;
    offset.x = m.v[0].x * mOffset.x + m.v[1].x * mOffset.y + m.v[2].x * mOffset.z;
    offset.y = m.v[0].y * mOffset.x + m.v[1].y * mOffset.y + m.v[2].y * mOffset.z;
    offset.z = m.v[0].z * mOffset.x + m.v[1].z * mOffset.y + m.v[2].z * mOffset.z;
    offset.w = m.v[0].w * mOffset.x + m.v[1].w * mOffset.y + m.v[2].w * mOffset.z;
    if (mBlendWeight < 1.0f) {
        offset.x *= mBlendWeight;
        offset.y *= mBlendWeight;
        offset.z *= mBlendWeight;
        offset.w *= mBlendWeight;
    }
    joint->unk08.v[3].x += offset.x;
    joint->unk08.v[3].y += offset.y;
    joint->unk08.v[3].z += offset.z;
    joint->unk08.v[3].w += offset.w;
}
#endif

void uCnsGlobalOffset::vf5C() {
    FUN_001d4bb4();
}

void uCnsGlobalOffset::vf58() {
    FUN_001d442c(vf68(), mJointNo);
}

} // namespace mercs
