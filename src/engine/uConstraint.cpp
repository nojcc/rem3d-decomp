#include "engine/uConstraint.h"
#include "engine/MtPropertyList.h"
#include "engine/rConstraint.h"

uConstraint::cConstraint::MyDTI uConstraint::cConstraint::DTI("uConstraint::cConstraint", dtiOf<uModel::Constraint>(),
                                                              sizeof(cConstraint), 0, 0);
uConstraint::MyDTI uConstraint::DTI("uConstraint", dtiOf<cUnit>(), sizeof(uConstraint), 0, 1);

MtObject* uConstraint::cConstraint::MyDTI::newInstance() const {
    return new uConstraint::cConstraint;
}

MtObject* uConstraint::MyDTI::newInstance() const {
    return 0;
}

// The compiler loads the two floats and 1000 in another order and register.
#ifdef NON_MATCHING
void uConstraint::FUN_001d419c() {
    mpPrevCns = 0;
    mpNextCns = 0;
    mpParentJnt = 0;
    mEnable = true;
    mBlendWeight = 1.0f;
    mBlendSpeed = 0.02f;
    mBlend = 1.0f;
    mID = 0;
    unk60 = 1.0f;
    unk64 = false;
    mpModel = 0;
    mPri = 1000;
    mConstraint.mpParent = this;
    unk4C = -1;
}
#endif

void uConstraint::cConstraint::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mpParent", reinterpret_cast<MtObject**>(&mpParent), MtProperty::ATTR_GROUP));
}

uModel::Joint* uConstraint::cConstraint::vf20(u32 no) {
    uModel::Joint* joint = 0;
    if (mpParent) {
        joint = mpParent->vf4C(no);
    }
    return joint;
}

u32 uConstraint::cConstraint::vf1C() {
    u32 num = 0;
    if (mpParent) {
        num = mpParent->vf48();
    }
    return num;
}

void uConstraint::cConstraint::vf18(uModel::Joint* joint, uModel* model) {
    for (uConstraint* cns = mpParent; cns; cns = cns->mpNextCns) {
        cns->vf54(joint, model);
    }
}

// r2 and r3 are swapped in the inline type test.
#ifdef NON_MATCHING
void uConstraint::vf60(cResource* res) {
    if (res) {
        bool isCns = res->getDTI()->isKindOf(rConstraint::DTI);
        rConstraint* cnsRes = static_cast<rConstraint*>(res);
        if (isCns && cnsRes) {
            mPri = cnsRes->mPri;
            mID = cnsRes->mID;
        }
    }
}
#endif

bool uConstraint::FUN_001d442c(uModel* model, u32 no) {
    FUN_001d4bb4();
    if (model && no < 256) {
        uModel::Joint* joint = 0;
        if (model->unk258 > model->unk260[static_cast<u8>(no)]) {
            u32 index = model->unk260[static_cast<u8>(no)];
            if (index < model->unk258) {
                joint = &model->unk25C[index];
            }
        }
        if (joint) {
            FUN_001d4498(joint);
            return true;
        }
    }
    return false;
}

bool uConstraint::FUN_001d4498(uModel::Joint* joint) {
    FUN_001d4bb4();
    if (joint) {
        uModel::Constraint* constraint = joint->mpConstraint;
        bool isList = false;
        if (constraint) {
            isList = constraint->getDTI()->isKindOf(cConstraint::DTI);
        }
        if (isList) {
            uConstraint* cns = static_cast<cConstraint*>(constraint)->mpParent;
            s32 i = 0;
            cns->unk4C = i++;
            while (cns->mpNextCns) {
                cns = cns->mpNextCns;
                cns->unk4C = i++;
                if (cns == this) {
                    return false;
                }
            }
            cns->mpNextCns = this;
            mpPrevCns = cns;
            unk4C = i;
            mpParentJnt = joint;
            vf50(mPri);
        } else {
            joint->FUN_006432f4(&mConstraint);
            mpParentJnt = joint;
            unk4C = 0;
        }
        return true;
    }
    return false;
}

void uConstraint::vf10(MtPropertyList* list) {
    cUnit::vf10(list);
    u16 pointerAttr = MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP | 0x10; // 0x10 is not understood
    list->FUN_002234b8(MtProperty(this, "Constraint Info", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "Pri", MtProperty::TYPE_U32, &uConstraint::FUN_006bebac, &uConstraint::vf50));
    list->FUN_002234b8(MtProperty(this, "mID", &mID));
    list->FUN_002234b8(MtProperty(this, "mpPrevCns", reinterpret_cast<MtObject**>(&mpPrevCns), pointerAttr));
    list->FUN_002234b8(MtProperty(this, "mpNextCns", reinterpret_cast<MtObject**>(&mpNextCns), pointerAttr));
    list->FUN_002234b8(MtProperty(this, "mpParentJnt", reinterpret_cast<MtObject**>(&mpParentJnt), pointerAttr));
    list->FUN_002234b8(MtProperty(this, "update", static_cast<MtProperty::Func>(&uConstraint::vf58),
                                  MtProperty::ATTR_GROUP | MtProperty::ATTR_BUTTON));
    list->FUN_002234b8(MtProperty(this, "remove", static_cast<MtProperty::Func>(&uConstraint::vf5C),
                                  MtProperty::ATTR_GROUP | MtProperty::ATTR_BUTTON));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "mEnable", &mEnable));
    list->FUN_002234b8(MtProperty(this, "Blend", MtProperty::TYPE_GROUP));
    list->FUN_002234b8(MtProperty(this, "mBlend", &mBlend));
    list->FUN_002234b8(MtProperty(this, "mBlendSpeed", &mBlendSpeed));
    list->FUN_002234b8(MtProperty(this, "mBlendWeight", &mBlendWeight, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "mpModel", MtProperty::TYPE_CLASS_REF, &uConstraint::vf68, &uConstraint::vf70,
                                  MtProperty::ATTR_10));
}

void uConstraint::vf70(uModel* model) {
    vf6C(model);
    vf58();
}

bool uConstraint::FUN_001d4bb4() {
    if (!mpParentJnt) {
        return false;
    }
    if (!mpPrevCns) {
        if (mpNextCns) {
            mpNextCns->mpPrevCns = 0;
            mpParentJnt->FUN_006432f4(&mpNextCns->mConstraint);
        } else {
            mpParentJnt->FUN_006432f4(0);
        }
        mpParentJnt = 0;
        mpPrevCns = 0;
        mpNextCns = 0;
        unk4C = -1;
    } else {
        mpPrevCns->mpNextCns = 0;
        if (mpNextCns) {
            mpPrevCns->mpNextCns = mpNextCns;
            mpNextCns->mpPrevCns = mpPrevCns;
        }
        mpPrevCns = 0;
        mpNextCns = 0;
        mpParentJnt = 0;
        unk4C = -1;
    }
    return true;
}

uModel::Joint* uConstraint::vf4C(u32 no) {
    return 0;
}

u32 uConstraint::vf48() {
    return 0;
}

void uConstraint::vf3C() {
    if (!isFix() && (mBeFlag == 2 || mBeFlag == 1)) {
        mBeFlag = 3;
    }
    vf5C();
}

void uConstraint::vf20() {
    if (mpModel && !(mpModel->mBeFlag == 2 || mpModel->mBeFlag == 1)) {
        vf5C();
        mpModel = 0;
    }
    f32 step = unk60;
    if (unk64) {
        step = 1.0f;
    }
    if (mBlend > mBlendWeight) {
        mBlendWeight += mBlendSpeed * step;
        mBlendWeight = mBlendWeight > mBlend ? mBlend : mBlendWeight;
    } else if (mBlend < mBlendWeight) {
        mBlendWeight -= mBlendSpeed * step;
        mBlendWeight = mBlendWeight > mBlend ? mBlendWeight : mBlend;
    }
}

void uConstraint::vf18() {
    mDrawMode = 1;
}

void uConstraint::vf5C() {
}

void uConstraint::vf58() {
}

uModel* uConstraint::vf68() {
    return mpModel;
}

void uConstraint::FUN_001d5c9c(f32 blend, f32 speed) {
    mBlend = blend;
    mBlendSpeed = speed;
}

void uConstraint::vf6C(uModel* model) {
    if (mpModel) {
        vf5C();
    }
    mpModel = model;
}

void uConstraint::vf50(u32 value) {
    mPri = value;
    FUN_001d5ce0();
}

void uConstraint::FUN_001d5ce0() {
    uModel::Joint* joint = mpParentJnt;
    if (!joint) {
        return;
    }
    uConstraint* head = this;
    while (head->mpPrevCns) {
        head = head->mpPrevCns;
    }
    uConstraint* list[32];
    s32 num = 0;
    list[num++] = head;
    while (head->mpNextCns) {
        head = head->mpNextCns;
        list[num++] = head;
        if (num >= 32) {
            break;
        }
    }
    if (num < 2) {
        return;
    }
    for (s32 i = 0; i < num; i++) {
        uConstraint* cns = list[i];
        cns->mpPrevCns = 0;
        cns->mpNextCns = 0;
        cns->unk4C = -1;
    }
    for (s32 i = 0; i < num - 1; i++) {
        for (s32 j = i + 1; j < num; j++) {
            if (list[i]->mPri > list[j]->mPri) {
                uConstraint* temp = list[i];
                list[i] = list[j];
                list[j] = temp;
            }
        }
    }
    list[0]->mpNextCns = list[1];
    for (s32 i = 0; i < num; i++) {
        if (i >= 1) {
            list[i]->mpPrevCns = list[i - 1];
        }
        if (i <= num - 2) {
            list[i]->mpNextCns = list[i + 1];
        }
        list[i]->unk4C = i;
    }
    joint->FUN_006432f4(&list[0]->mConstraint);
}
