#include "engine/Unk001e6d3c.h"
#include "engine/rAIFSM.h"
#include "engine/MtNew.h"
#include "engine/MtPropertyList.h"
#include "engine/cAIUserProcessContainer.h"
#include "engine/nAIEnumProp.h"
#include "engine/rAIFSMList.h"

// One table of constants holds the pointers of all these classes, so they are one file.

void cAIFSMLink::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mName", &mName));
    list->FUN_002234b8(MtProperty(this, "mDestinationNodeId", &mDestinationNodeId));
    list->FUN_002234b8(MtProperty(this, "mExistCondition", &mExistCondition));
    list->FUN_002234b8(MtProperty(this, "mConditionId", &mConditionId));
}

// 0031a58c, cAIUserProcessReference::vf10, is not written: it adds the two names as properties, but in a function that
// is not declared inline their strings come out after the file's table of constants, where other data lies.

// 00267e64, the constructor, is not written: it assigns the two names, but their literals come out after the file's
// table of constants, where the original has them in the function's own pool.

cAIFSMNodeProcess::~cAIFSMNodeProcess() {
    delete mpParameter;
    mpParameter = 0;
}

// 00267d20. Not matched: the original has the reference's two properties here as well, which takes the body of
// cAIUserProcessReference::vf10 where this file's compile can see it.
#ifdef NON_MATCHING
void cAIFSMNodeProcess::vf10(MtPropertyList* list) {
    cAIUserProcessReference::vf10(list);
    list->FUN_002234b8(MtProperty(this, "mpParameter", &mpParameter));
}
#endif

cAIFSMNode::~cAIFSMNode() {
    FUN_0012f0e0();
    delete mpSubCluster;
    mpSubCluster = 0;
    FUN_0012f164();
}

void cAIFSMNode::FUN_0012f3b8(cAIFSMLink* link, u32 index) {
    if (mpLinkList && index < mLinkNum) {
        mpLinkList[index] = link;
    }
}

u32 cAIFSMNode::FUN_0012ec54() {
    return mLinkNum;
}

void cAIFSMNode::FUN_0012ec78(u32 num) {
    FUN_0012f0e0();
    Unk00722300 tag;
    mpLinkList = new (tag) cAIFSMLink*[num];
    if (mpLinkList) {
        mLinkNum = num;
        memset(mpLinkList, 0, num * sizeof(cAIFSMLink*));
    }
}

void cAIFSMNode::FUN_0012ecb8(cAIFSMNodeProcess* process, u32 index) {
    if (mpProcessList && index < mProcessNum) {
        mpProcessList[index] = process;
    }
}

u32 cAIFSMNode::FUN_0012ecd0() {
    return mProcessNum;
}

void cAIFSMNode::FUN_0012ecd8(u32 num) {
    FUN_0012f164();
    Unk00722300 tag;
    mpProcessList = new (tag) cAIFSMNodeProcess*[num];
    if (mpProcessList) {
        mProcessNum = num;
        memset(mpProcessList, 0, num * sizeof(cAIFSMNodeProcess*));
    }
}

// 0012ed18. The property of the member at 0x34 is not written yet.
#ifdef NON_MATCHING
void cAIFSMNode::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mName", &mName));
    list->FUN_002234b8(MtProperty(this, "mId", &mId));
    list->FUN_002234b8(MtProperty(this, "mUniqueId", &mUniqueId));
    list->FUN_002234b8(MtProperty(this, "mOwnerId", &mOwnerId));
    list->FUN_002234b8(MtProperty(this, "mpSubCluster", reinterpret_cast<MtObject**>(&mpSubCluster)));
    list->FUN_002234b8(MtProperty(this, "mpLinkList", MtProperty::TYPE_CLASS_REF, &cAIFSMNode::FUN_0012f39c,
                                  &cAIFSMNode::FUN_0012f3b8, 0, &cAIFSMNode::FUN_0012ec54, &cAIFSMNode::FUN_0012ec78));
    list->FUN_002234b8(MtProperty(this, "mpProcessList", MtProperty::TYPE_CLASS_REF, &cAIFSMNode::FUN_0012ec5c,
                                  &cAIFSMNode::FUN_0012ecb8, 0, &cAIFSMNode::FUN_0012ecd0, &cAIFSMNode::FUN_0012ecd8));
    list->FUN_002234b8(MtProperty(this, "mUIPos", &mUIPos));
    list->FUN_002234b8(MtProperty(this, "mSetting", &mSetting));
    list->FUN_002234b8(MtProperty(this, "mUserAttribute", &mUserAttribute));
    list->FUN_002234b8(MtProperty(this, "mConditionTrainsitionFromAllId", &mConditionTrainsitionFromAllId));
}
#endif

// 0012f1ec. One instruction short: the original sets up the argument for the value before it tests the property's
// type, and has a no-operation where ours moves it.
#ifdef NON_MATCHING
void cAIFSMNode::vf18() {
    for (u32 i = 0; i < mProcessNum; i++) {
        cAIFSMNodeProcess* process = mpProcessList[i];
        cAIUserProcessContainer* container = process->FUN_0031a670();
        if (container) {
            process->unk10 = container->FUN_0031a1b0("update");
            process->unk14 = container->FUN_0031a1b0("state");
            process->unk18 = container->FUN_0031a1b0("exit");
            process->unk1C = container->FUN_0031a1b0("statuschange");
            process->unk20 = container->FUN_0031a1b0("export");
            process->unk24 = container->FUN_0031a1b0("import");
        }
        if (process->mpParameter) {
            MtPropertyList list;
            process->mpParameter->vf10(&list);
            for (MtProperty* prop = list.FUN_006c353c(); prop; prop = prop->mpNext) {
                u32 type = prop->mType & 0xff;
                if (type == MtProperty::TYPE_CLASS || type == MtProperty::TYPE_CLASS_REF) {
                    MtObject* value = prop->FUN_006b3da4();
                    if (value && value->getDTI()->mID == nAI::EnumProp::DTI.mID) {
                        static_cast<nAI::EnumProp*>(value)->FUN_00466ad0();
                    }
                }
            }
        }
    }
    if (mpSubCluster) {
        mpSubCluster->vf18();
    }
}
#endif

void cAIFSMCluster::FUN_00201de0(cAIFSMNode* node, u32 index) {
    if (mpNodeList && index < mNodeNum) {
        mpNodeList[index] = node;
    }
}

u32 cAIFSMCluster::FUN_00201b6c() {
    return mNodeNum;
}

cAIFSMNode* cAIFSMCluster::FUN_00201b74(u32 id) {
    for (u32 i = 0; i < mNodeNum; i++) {
        if (mpNodeList[i]->getId() == id) {
            return mpNodeList[i];
        }
    }
    return 0;
}

void cAIFSMCluster::FUN_00201bb4(u32 num) {
    FUN_00201cfc();
    Unk00722300 tag;
    mpNodeList = new (tag) cAIFSMNode*[num];
    if (mpNodeList) {
        mNodeNum = num;
        memset(mpNodeList, 0, num * sizeof(cAIFSMNode*));
    }
}

cAIFSMCluster::~cAIFSMCluster() {
    FUN_00201cfc();
}

void cAIFSMCluster::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mId", &mId));
    list->FUN_002234b8(MtProperty(this, "mInitialStateId", &mInitialStateId));
    list->FUN_002234b8(MtProperty(this, "mpNodeList", MtProperty::TYPE_CLASS_REF, &cAIFSMCluster::FUN_00201dc4,
                                  &cAIFSMCluster::FUN_00201de0, MtProperty::ATTR_ARRAY, &cAIFSMCluster::FUN_00201b6c,
                                  &cAIFSMCluster::FUN_00201bb4));
}

void cAIFSMCluster::vf18() {
    for (u32 i = 0; i < mNodeNum; i++) {
        mpNodeList[i]->vf18();
    }
}

rAIFSM::~rAIFSM() {
    if (mpRootCluster) {
        delete mpRootCluster;
    }
    mpRootCluster = 0;
    if (mpConditionTree) {
        mpConditionTree->FUN_00697960();
        mpConditionTree = 0;
    }
}

const char* rAIFSM::getExt() const {
    return "fsm";
}

void rAIFSM::vf10(MtPropertyList* list) {
    cResource::vf10(list);
    list->FUN_002234b8(MtProperty(this, "mOwnerObjectName", &mOwnerObjectName));
    list->FUN_002234b8(MtProperty(this, "mpRootCluster", reinterpret_cast<MtObject**>(&mpRootCluster)));
    list->FUN_002234b8(MtProperty(this, "mpConditionTree", reinterpret_cast<MtObject**>(&mpConditionTree)));
    list->FUN_002234b8(MtProperty(this, "mFSMAttribute", &mFSMAttribute));
}

void rAIFSM::FUN_00614078(cAIFSMCluster* cluster, u32* depth) {
    u32 deepest = 0;
    for (u32 i = 0; i < cluster->mNodeNum; i++) {
        cAIFSMNode* node = cluster->mpNodeList && i < cluster->mNodeNum ? cluster->mpNodeList[i] : 0;
        if (node) {
            u32 below = 0;
            if (node->mpSubCluster) {
                FUN_00614078(node->mpSubCluster, &below);
                if (deepest < below) {
                    deepest = below;
                }
            }
        }
    }
    *depth = deepest + 1;
}

u32 rAIFSM::FUN_00614100() {
    u32 depth;
    FUN_00614078(mpRootCluster, &depth);
    return depth;
}

rAIFSMList::Info::~Info() {
    delete mpFSM;
    mpFSM = 0;
}

// 0013e750. Two words off: the original reloads the list into r1 and the count into r2 at the end of the loop, here
// the other way round.
#ifdef NON_MATCHING
rAIFSMList::~rAIFSMList() {
    clear();
}
#endif

const char* rAIFSMList::getExt() const {
    return "fsl";
}

u32 rAIFSMList::FUN_0013e348() {
    return mInfoNum;
}

void rAIFSMList::FUN_0013e350(u32 num) {
    clear();
    Unk00722300 tag;
    mpInfoList = new (tag) Info*[num];
    if (mpInfoList) {
        mInfoNum = num;
        memset(mpInfoList, 0, num * sizeof(Info*));
    }
}

rAIFSMList::Info* rAIFSMList::FUN_0013e71c(u32 index) {
    return mpInfoList && index < mInfoNum ? mpInfoList[index] : 0;
}

void rAIFSMList::FUN_0013e738(Info* info, u32 index) {
    if (mpInfoList && index < mInfoNum) {
        mpInfoList[index] = info;
    }
}

void rAIFSMList::vf10(MtPropertyList* list) {
    cResource::vf10(list);
    list->FUN_002234b8(MtProperty(this, "mpInfoList", MtProperty::TYPE_CLASS_REF, &rAIFSMList::FUN_0013e71c,
                                  &rAIFSMList::FUN_0013e738, MtProperty::ATTR_400, &rAIFSMList::FUN_0013e348,
                                  &rAIFSMList::FUN_0013e350));
}

void rAIFSMList::Info::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mName", &mName));
    list->FUN_002234b8(MtProperty(this, "mAttribute", &mAttribute));
    list->FUN_002234b8(MtProperty(this, "mpFSM", reinterpret_cast<MtObject**>(&mpFSM)));
}

// The functions that delete the entries come after their callers, which call them.

void cAIFSMNode::FUN_0012f0e0() {
    if (mpLinkList) {
        for (u32 i = 0; i < mLinkNum; i++) {
            if (mpLinkList && FUN_0012f39c(i)) {
                delete mpLinkList[i];
                mpLinkList[i] = 0;
            }
        }
        delete[] mpLinkList;
    }
    mLinkNum = 0;
    mpLinkList = 0;
}

void cAIFSMNode::FUN_0012f164() {
    if (mpProcessList) {
        for (u32 i = 0; i < mProcessNum; i++) {
            if (mpProcessList && FUN_0012ec5c(i)) {
                delete mpProcessList[i];
                mpProcessList[i] = 0;
            }
        }
        delete[] mpProcessList;
    }
    mProcessNum = 0;
    mpProcessList = 0;
}

void cAIFSMCluster::FUN_00201cfc() {
    if (mpNodeList) {
        for (u32 i = 0; i < mNodeNum; i++) {
            if (mpNodeList && FUN_00201dc4(i)) {
                delete mpNodeList[i];
                mpNodeList[i] = 0;
            }
        }
        delete[] mpNodeList;
    }
    mpNodeList = 0;
    mNodeNum = 0;
}

MT_NEW_INSTANCE(cAIFSMLink)
// 006cb238. The original calls the constructor and returns; here the call is a tail call.
#ifdef NON_MATCHING
MT_NEW_INSTANCE(cAIFSMNodeProcess)
#endif
MT_NEW_INSTANCE(cAIFSMNode)
MT_NEW_INSTANCE(cAIFSMCluster)
MT_NEW_INSTANCE(rAIFSM)
MT_NEW_INSTANCE(rAIFSMList)
MT_NEW_INSTANCE(rAIFSMList::Info)

bool rAIFSM::vf2C(MtStream& stream) {
    Unk001e6d3c reader;
    if (!reader.FUN_001e6d3c(stream, 2, this, 0)) {
        return false;
    }
    vf40();
    return true;
}

bool rAIFSMList::vf2C(MtStream& stream) {
    Unk001e6d3c reader;
    if (!reader.FUN_001e6d3c(stream, 1, this, 0)) {
        return false;
    }
    vf40();
    return true;
}

void rAIFSM::vf40() {
    if (mpRootCluster) {
        mpRootCluster->vf18();
    }
}

void rAIFSMList::vf40() {
    for (u32 i = 0; i < mInfoNum; i++) {
        Info* info = mpInfoList[i];
        if (info && info->mpFSM) {
            info->mpFSM->vf40();
        }
    }
}
