#include "engine/uCnsMatrix.h"
#include "engine/MtPropertyList.h"

uCnsMatrix::MyDTI uCnsMatrix::DTI("uCnsMatrix", dtiOf<uConstraint>(), sizeof(uCnsMatrix));

MtObject* uCnsMatrix::MyDTI::newInstance() const {
    return new uCnsMatrix;
}

uCnsMatrix::uCnsMatrix() {
    mpCnsMatrixRes = 0;
    mMat = DAT_008edb80;
    mJointNo = 0;
    unk67 = true;
    unk66 = true;
}

cResource* uCnsMatrix::vf64() {
    return mpCnsMatrixRes;
}

void uCnsMatrix::vf60(cResource* res) {
    bool ok = true;
    if (res) {
        ok = res->getDTI()->isKindOf(rCnsMatrix::DTI);
    }
    if (ok) {
        if (mpCnsMatrixRes != res) {
            if (mpCnsMatrixRes) {
                mpCnsMatrixRes->FUN_00697960();
                mpCnsMatrixRes = 0;
            }
            if (res) {
                res->FUN_00697924();
                mpCnsMatrixRes = static_cast<rCnsMatrix*>(res);
                uConstraint::vf60(res);
                mMat = mpCnsMatrixRes->mMat;
                mJointNo = mpCnsMatrixRes->mJoint;
                if (vf68()) {
                    FUN_001d442c(vf68(), mJointNo);
                }
            }
        }
    }
}

void uCnsMatrix::vf10(MtPropertyList* list) {
    uConstraint::vf10(list);
    list->FUN_002234b8(MtProperty(this, "mpCnsMatrixRes", "resource",
                                  reinterpret_cast<MtProperty::GetResource>(&uCnsMatrix::vf64),
                                  static_cast<MtProperty::SetResource>(&uCnsMatrix::vf60)));
    list->FUN_002234b8(
        MtProperty(this, "Joint", MtProperty::TYPE_S32, &uCnsMatrix::FUN_001869f4, &uCnsMatrix::FUN_001869fc));
    list->FUN_002234b8(MtProperty(this, "mMat", &mMat));
}

void uCnsMatrix::vf2C(cDraw* context) {
}

u32 uCnsMatrix::FUN_001869f4() {
    return mJointNo;
}

bool uCnsMatrix::FUN_001869fc(u32 no) {
    mJointNo = no;
    if (vf68()) {
        FUN_001d442c(vf68(), mJointNo);
    }
    return false;
}

void uCnsMatrix::vf5C() {
    FUN_001d4bb4();
}

void uCnsMatrix::vf58() {
    FUN_001d442c(vf68(), mJointNo);
}
