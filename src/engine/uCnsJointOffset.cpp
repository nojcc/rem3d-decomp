#include "engine/uCnsJointOffset.h"
#include "engine/MtPropertyList.h"

uCnsJointOffset::MyDTI uCnsJointOffset::DTI("uCnsJointOffset", dtiOf<uConstraint>(), sizeof(uCnsJointOffset));

MtObject* uCnsJointOffset::MyDTI::newInstance() const {
    return new uCnsJointOffset;
}

uCnsJointOffset::uCnsJointOffset() {
    mJointNo = 0;
    unk98 = 0;
    mScl = MtVector3(1.0f, 1.0f, 1.0f);
    mRot = DAT_008edab0;
    mTrans = DAT_008edab0;
    mpCnsJointOffsetRes = 0;
}

cResource* uCnsJointOffset::vf64() {
    return mpCnsJointOffsetRes;
}

// Two registers of the type check are exchanged.
#ifdef NON_MATCHING
void uCnsJointOffset::vf60(cResource* res) {
    bool ok = true;
    if (res) {
        ok = res->getDTI()->isKindOf(rCnsJointOffset::DTI);
    }
    if (ok) {
        if (mpCnsJointOffsetRes != res) {
            if (mpCnsJointOffsetRes) {
                mpCnsJointOffsetRes->FUN_00697960();
                mpCnsJointOffsetRes = 0;
            }
            if (res) {
                res->FUN_00697924();
                mpCnsJointOffsetRes = static_cast<rCnsJointOffset*>(res);
                uConstraint::vf60(res);
                mOrder = mpCnsJointOffsetRes->unk68;
                mScl = mpCnsJointOffsetRes->unk80;
                mRot = mpCnsJointOffsetRes->unk70;
                mTrans = mpCnsJointOffsetRes->unk90;
                mJointNo = mpCnsJointOffsetRes->unkA0;
                if (vf68()) {
                    FUN_001d442c(vf68(), mJointNo);
                }
            }
        }
    }
}
#endif

void uCnsJointOffset::vf10(MtPropertyList* list) {
    uConstraint::vf10(list);
    list->FUN_002234b8(MtProperty(this, "mpCnsJointOffsetRes", "resource",
                                  reinterpret_cast<MtProperty::GetResource>(&uCnsJointOffset::vf64),
                                  static_cast<MtProperty::SetResource>(&uCnsJointOffset::vf60)));
    list->FUN_002234b8(MtProperty(this, "Joint", MtProperty::TYPE_S32, &uCnsJointOffset::FUN_00254010,
                                  &uCnsJointOffset::FUN_00254018));
    list->FUN_002234b8(MtProperty(this, "mScl", &mScl));
    list->FUN_002234b8(MtProperty(this, "mOrder", &mOrder));
    list->FUN_002234b8(MtProperty(this, "mRot", &mRot));
    list->FUN_002234b8(MtProperty(this, "mTrans", &mTrans));
}

void uCnsJointOffset::vf2C(cDraw* context) {
}

u32 uCnsJointOffset::FUN_00254010() {
    return mJointNo;
}

bool uCnsJointOffset::FUN_00254018(u32 no) {
    mJointNo = no;
    if (vf68()) {
        FUN_001d442c(vf68(), mJointNo);
    }
    return false;
}

void uCnsJointOffset::vf5C() {
    FUN_001d4bb4();
}

void uCnsJointOffset::vf58() {
    FUN_001d442c(vf68(), mJointNo);
}
