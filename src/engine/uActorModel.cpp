#include "engine/uActorModel.h"

#include "engine/rMontage.h"

uActorModel::Constraint::MyDTI uActorModel::Constraint::DTI("uActorModel::Constraint", dtiOf<MtObject>(),
                                                            sizeof(uActorModel::Constraint));
uActorModel::MyDTI uActorModel::DTI("uActorModel", dtiOf<uModel>(), sizeof(uActorModel));

MT_NEW_INSTANCE(uActorModel::Constraint)

MT_NEW_INSTANCE(uActorModel)

void uActorModel::Constraint::FUN_001d0510(u32 no) {
    u8 index = mpModel->getJointIndex(mJntNo);
    if (index != 255) {
        mpModel->unk25C[index].FUN_006432f4(0);
    }
    mJntNo = no;
    index = mpModel->getJointIndex(mJntNo);
    if (index != 255) {
        mpModel->unk25C[index].FUN_006432f4(this);
    }
}

void uActorModel::Constraint::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mParentJntNo", &mParentJntNo));
    list->FUN_002234b8(MtProperty(this, "mJntNo", MtProperty::TYPE_U32, &Constraint::FUN_001d0508,
                                  &Constraint::FUN_001d0510, MtProperty::ATTR_ACCESSOR));
}

void uActorModel::Constraint::vf18(uModel::Joint* joint, uModel* model) {
    if (model->mpParent) {
        const MtMatrix& world = model->mpParent->vf4C(mParentJntNo);
        joint->unk08 = world;
    }
}

uActorModel::uActorModel() {
    for (u32 i = 0; i < 8; i++) {
        getMotion(i)->mAttr = 0x2090;
    }
    for (u32 i = 0; i < 64; i++) {
        mConstraint[i].mpModel = this;
    }
    mpMontage = 0;
    mMontageNo = 0;
    mOffsetPos = DAT_008edab0;
    mOffsetAngle = DAT_008edab0;
}

uActorModel::~uActorModel() {
    if (mpMontage) {
        mpMontage->FUN_00697960();
        mpMontage = 0;
    }
}

void uActorModel::vf10(MtPropertyList* list) {
    uModel::vf10(list);
    list->FUN_002234b8(MtProperty(this, "Offset", MtProperty::TYPE_GROUP, MtProperty::ATTR_GROUP | MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mOffsetPos", &mOffsetPos));
    list->FUN_002234b8(MtProperty(this, "mOffsetAngle", &mOffsetAngle));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(
        MtProperty(this, "Montage", MtProperty::TYPE_GROUP, MtProperty::ATTR_GROUP | MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mpMontage", "resource", &mpMontage, 0, 0));
    list->FUN_002234b8(MtProperty(this, "mMontageNo", &mMontageNo));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(
        MtProperty(this, "Constraint", MtProperty::TYPE_GROUP, MtProperty::ATTR_GROUP | MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mConstraint", mConstraint[0], MtProperty::ATTR_ARRAY, 64));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END, MtProperty::ATTR_GROUP));
}

void uActorModel::vf3C() {
    if (!isFix() && cUnit::vf0C()) {
        mBeFlag = 3;
    }
}

void uActorModel::vf20() {
    FUN_0063b004();
    mPos += mOffsetPos;
    MtVector3 angles = getAngle();
    FUN_00639878(angles + mOffsetAngle);
    vf44();
    vf48();
    mPos -= mOffsetPos;
    FUN_00639878(angles);
    if (mpMontage) {
        mpMontage->vf40(this, mMontageNo);
    }
}
