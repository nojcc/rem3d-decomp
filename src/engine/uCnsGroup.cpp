#include "engine/uCnsGroup.h"
#include "engine/MtMath.h"
#include "engine/MtPropertyList.h"

uCnsGroup::cNode::MyDTI uCnsGroup::cNode::DTI("uCnsGroup::cNode", dtiOf<MtObject>(), sizeof(uCnsGroup::cNode));
uCnsGroup::cGroup::MyDTI uCnsGroup::cGroup::DTI("uCnsGroup::cGroup", dtiOf<MtObject>(), sizeof(uCnsGroup::cGroup));
uCnsGroup::cCnsChild::MyDTI uCnsGroup::cCnsChild::DTI("uCnsGroup::cCnsChild", dtiOf<uConstraint>(),
                                                      sizeof(uCnsGroup::cCnsChild), 0, 2);
uCnsGroup::MyDTI uCnsGroup::DTI("uCnsGroup", dtiOf<uConstraint>(), sizeof(uCnsGroup), 0, 1);

MT_NEW_INSTANCE(uCnsGroup)
MT_NEW_INSTANCE(uCnsGroup::cNode)
MT_NEW_INSTANCE(uCnsGroup::cGroup)
MT_NEW_INSTANCE(uCnsGroup::cCnsChild)

uCnsGroup::uCnsGroup() {
    mGroupNum = 0;
    mpGroups = 0;
}

uCnsGroup::~uCnsGroup() {
    for (u32 i = 0; i < mGroupNum; i++) {
        delete mpGroups[i];
    }
    DTI.FUN_008048e0()->memFree(mpGroups);
}

uCnsGroup::cGroup* uCnsGroup::vf80(u32 no) {
    return new cGroup(this);
}

u32 uCnsGroup::FUN_006a9e10() {
    return mGroupNum;
}

cResource* uCnsGroup::vf64() {
    return 0;
}

// The memory is not taken with allocArray, which makes this a word longer.
void uCnsGroup::FUN_006a9e20(u32 num) {
    if (mGroupNum == num) {
        return;
    }
    vf5C();
    if (num) {
        cGroup** groups = static_cast<cGroup**>(DTI.FUN_008048e0()->memAlloc(num * sizeof(cGroup*), 16));
        u32 keep = MtMin(num, mGroupNum);
        for (u32 i = 0; i < keep; i++) {
            groups[i] = mpGroups[i];
        }
        if (mGroupNum > num) {
            for (u32 i = num; i < mGroupNum; i++) {
                delete mpGroups[i];
            }
        } else {
            for (u32 i = mGroupNum; i < num; i++) {
                groups[i] = vf80(i);
            }
        }
        if (mpGroups) {
            DTI.FUN_008048e0()->memFree(mpGroups);
        }
        mpGroups = groups;
    } else {
        for (u32 i = 0; i < mGroupNum; i++) {
            delete mpGroups[i];
        }
        DTI.FUN_008048e0()->memFree(mpGroups);
        mpGroups = 0;
    }
    mGroupNum = num;
    vf84();
}

void uCnsGroup::vf60(cResource* res) {
}

void uCnsGroup::vf84() {
}

u32 uCnsGroup::vf48() {
    return 0;
}

uModel::Joint* uCnsGroup::vf4C(u32 no) {
    return 0;
}

void uCnsGroup::vf2C(cDraw* context) {
}

void uCnsGroup::vf20() {
    uConstraint::vf20();
    unk71 = 0;
}

void uCnsGroup::cNode::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mJointNo", &mJointNo));
}

uCnsGroup::cNode::cNode() {
    mJointNo = 0xff;
}

uCnsGroup::cNode::~cNode() {
}

void uCnsGroup::vf7C() {
}

void uCnsGroup::vf54(uModel::Joint* joint, uModel* model) {
}

uCnsGroup::cNode* uCnsGroup::cGroup::vf38(u32 no) {
    return new cNode;
}

u32 uCnsGroup::cGroup::FUN_006aa33c() {
    return mNodeNum;
}

// The memory is not taken with allocArray, which makes this a word longer.
void uCnsGroup::cGroup::FUN_006aa344(u32 num) {
    if (mNodeNum == num) {
        return;
    }
    vf20(false);
    if (num) {
        cNode** nodes = static_cast<cNode**>(DTI.FUN_008048e0()->memAlloc(num * sizeof(cNode*), 16));
        u32 keep = MtMin(num, mNodeNum);
        for (u32 i = 0; i < keep; i++) {
            nodes[i] = mpNodes[i];
        }
        if (mNodeNum > num) {
            for (u32 i = num; i < mNodeNum; i++) {
                delete mpNodes[i];
            }
        } else {
            for (u32 i = mNodeNum; i < num; i++) {
                nodes[i] = vf38(i);
            }
        }
        if (mpNodes) {
            DTI.FUN_008048e0()->memFree(mpNodes);
        }
        mpNodes = nodes;
    } else {
        for (u32 i = 0; i < mNodeNum; i++) {
            delete mpNodes[i];
        }
        if (mpNodes) {
            DTI.FUN_008048e0()->memFree(mpNodes);
            mpNodes = 0;
        }
    }
    mNodeNum = num;
    FUN_006aa88c();
    vf3C();
}

void uCnsGroup::cGroup::vf3C() {
}

void uCnsGroup::cGroup::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "Constraint", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "Update", reinterpret_cast<MtProperty::Event32>(&cGroup::vf1C), 0, 1));
    list->FUN_002234b8(MtProperty(this, "Remove", reinterpret_cast<MtProperty::Event32>(&cGroup::vf20), 0, 1));
    list->FUN_002234b8(MtProperty(this, "Depend Reset", static_cast<MtProperty::Func>(&cGroup::vf34),
                                  MtProperty::ATTR_BUTTON | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "Node List", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "NodeNum", &mNodeNum,
                                  MtProperty::ATTR_800 | MtProperty::ATTR_GROUP | MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "Nodes", MtProperty::TYPE_CLASS_REF, &cGroup::vf44, &cGroup::vf40, 0,
                                  &cGroup::FUN_006aa33c, &cGroup::FUN_006aa344));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
}

void uCnsGroup::vf10(MtPropertyList* list) {
    uConstraint::vf10(list);
    list->FUN_002234b8(MtProperty(this, "mpResource", "resource",
                                  reinterpret_cast<MtProperty::GetResource>(&uCnsGroup::vf64),
                                  static_cast<MtProperty::SetResource>(&uCnsGroup::vf60)));
    list->FUN_002234b8(MtProperty(this, "Group List", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "GroupNum", &mGroupNum,
                                  MtProperty::ATTR_800 | MtProperty::ATTR_GROUP | MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "Groups", MtProperty::TYPE_CLASS_REF, &uCnsGroup::FUN_006aae5c,
                                  &uCnsGroup::FUN_006aae68, 0, &uCnsGroup::FUN_006a9e10, &uCnsGroup::FUN_006a9e20));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
}

void uCnsGroup::cGroup::vf24(u32 no, uModel::Joint* joint, uModel* model) {
}

void uCnsGroup::cGroup::FUN_006aa88c() {
    if (mNodeNum) {
        if (mpChildren) {
            delete[] mpChildren;
        }
        mpChildren = new cCnsChild[mNodeNum];
        for (u32 i = 0; i < mNodeNum; i++) {
            mpChildren[i].mNodeNo = i;
            mpChildren[i].mpGroup = this;
        }
    } else {
        if (mpChildren) {
            delete[] mpChildren;
        }
        mpChildren = 0;
    }
}

u32 uCnsGroup::cGroup::vf28(u32 no) {
    return mpOwner->vf48();
}

uModel::Joint* uCnsGroup::cGroup::vf2C(u32 no, u32 target) {
    return mpOwner->vf4C(target);
}

void uCnsGroup::cGroup::vf30() {
}

void uCnsGroup::cGroup::vf34() {
}

void uCnsGroup::cGroup::vf20(bool notify) {
    for (u32 i = 0; i < mNodeNum; i++) {
        mpChildren[i].FUN_001d4bb4();
    }
    unk18 = 0;
    if (notify) {
        mpOwner->vf7C();
    }
}

void uCnsGroup::cGroup::vf18(u32 pri) {
    for (u32 i = 0; i < mNodeNum; i++) {
        mpChildren[i].vf50(pri);
    }
}

// 4 words differ: two registers are exchanged.
#ifdef NON_MATCHING
s8 uCnsGroup::cGroup::vf1C(bool notify) {
    unk18 = 0;
    uModel* model = mpOwner->vf68();
    if (model && mNodeNum) {
        for (u32 i = 0; i < mNodeNum; i++) {
            if (!mpChildren[i].FUN_001d442c(model, vf44(i)->mJointNo)) {
                vf20(false);
                return 0;
            }
        }
        unk18 = 1;
        vf30();
    }
    if (notify) {
        mpOwner->vf7C();
    }
    return unk18;
}
#endif

uCnsGroup::cNode* uCnsGroup::cGroup::vf44(u32 no) {
    return mpNodes[no];
}

void uCnsGroup::cGroup::vf40(u32 no, cNode* node) {
}

uCnsGroup::cGroup::cGroup(uCnsGroup* owner) {
    mpOwner = owner;
    mNodeNum = 0;
    mpNodes = 0;
    mpChildren = 0;
    unk18 = 0;
}

uCnsGroup::cGroup::~cGroup() {
    for (u32 i = 0; i < mNodeNum; i++) {
        delete mpNodes[i];
    }
    DTI.FUN_008048e0()->memFree(mpNodes);
    if (mpChildren) {
        delete[] mpChildren;
        mpChildren = 0;
    }
}

void uCnsGroup::vf5C() {
    for (u32 i = 0; i < mGroupNum; i++) {
        mpGroups[i]->vf20(false);
    }
    FUN_001d4bb4();
}

void uCnsGroup::vf50(u32 value) {
    uConstraint::vf50(value);
    for (u32 i = 0; i < mGroupNum; i++) {
        mpGroups[i]->vf18(value + 1);
    }
}

// 4 words differ: two registers are exchanged in the second loop.
#ifdef NON_MATCHING
void uCnsGroup::vf58() {
    vf5C();
    uModel* model = vf68();
    if (model && mGroupNum) {
        for (u32 i = 0; i < mGroupNum; i++) {
            mpGroups[i]->vf1C(false);
        }
        for (u32 i = 0; i < mGroupNum; i++) {
            if (mpGroups[i]->unk18) {
                FUN_001d442c(model, mpGroups[i]->mpNodes[0]->mJointNo);
            }
        }
        vf7C();
    }
}
#endif

uCnsGroup::cGroup* uCnsGroup::FUN_006aae5c(u32 no) {
    return mpGroups[no];
}

void uCnsGroup::FUN_006aae68(u32 no, cGroup* group) {
}

void uCnsGroup::cCnsChild::vf10(MtPropertyList* list) {
}

uModel::Joint* uCnsGroup::cCnsChild::vf4C(u32 no) {
    return mpGroup->vf2C(mNodeNo, no);
}

u32 uCnsGroup::cCnsChild::vf48() {
    return mpGroup->vf28(mNodeNo);
}

void uCnsGroup::cCnsChild::vf2C(cDraw* context) {
}

void uCnsGroup::cCnsChild::vf18() {
}

void uCnsGroup::cCnsChild::vf54(uModel::Joint* joint, uModel* model) {
    mpGroup->vf24(mNodeNo, joint, model);
}

void uCnsGroup::cCnsChild::vf24() {
}

uCnsGroup::cCnsChild::cCnsChild() {
}
