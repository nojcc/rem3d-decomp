#include "engine/cAIFSM.h"
#include "engine/cAIFSMData.h"
#include "engine/cAIUserProcess.h"
#include "engine/sMain.h"
#include "engine/MtNew.h"
#include "engine/MtPropertyList.h"

#include <string.h>

void cAIFSM::vf10(MtPropertyList* list) {
    cAIObject::vf10(list);
    list->FUN_002234b8(MtProperty(this, "mStatus", &mStatus));
    list->FUN_002234b8(MtProperty(this, "mCoreList", MtProperty::TYPE_CLASS_REF, &cAIFSM::FUN_0061361c,
                                  &cAIFSM::FUN_00613648, MtProperty::ATTR_ARRAY, &cAIFSM::FUN_00612414,
                                  &cAIFSM::FUN_0061241c));
    list->FUN_002234b8(MtProperty(this, "Free Work", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mIFree", mIFree, MtProperty::ATTR_ARRAY, 8));
    list->FUN_002234b8(MtProperty(this, "mFFree", mFFree, MtProperty::ATTR_ARRAY, 8));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
}

// Defined here and not in the class: its null member pointer then lies where the original's does in this file's table
// of constants.
inline cAIFSM::Core::Core(cAIFSM* owner) {
    unk04 = 0;
    mpResource = 0;
    unk20 = owner;
    unk0C = true;
    unk0D = false;
    unk0E = false;
    unk10 = 0;
    mpClusterInfo = 0;
    unk18 = 0;
    unk1C = 0;
    unk58 = 0;
    mStatus = 0;
    memset(mIFree, 0, sizeof(mIFree));
    memset(mFFree, 0, sizeof(mFFree));
}

MT_NEW_INSTANCE(cAIFSM::Core)

// 006132c4 and 0061335c, the destructors of Core, are not written: they match, but the destructor the original passes
// for the array of ClusterInfo is cAIObject's D1, 006965a8, where the compiler here passes one of ClusterInfo's own.

// 00612778. Five words off: the original loads the array into r3 and the offset of the entry into r2, here the other
// way round.
#ifdef NON_MATCHING
bool cAIFSM::Core::FUN_00612778(cAIFSMCluster* cluster) {
    if (!mpClusterInfo || unk18 >= unk10 || !cluster) {
        return false;
    }
    ClusterInfo* info = &mpClusterInfo[unk18];
    info->unk08 = 0;
    info->unk0C = 0;
    info->unk14 = 0;
    info->unk18 = -1.0f;
    info->unk04 = cluster;
    info->unk1C = 0;
    info->unk10 = true;
    info->unk11 = true;
    cAIFSMNode* node = cluster->FUN_00201b74(cluster->mInitialStateId);
    u32 level = unk18;
    if (mpClusterInfo[level].unk08 == node) {
        unk18 = level + 1;
    } else {
        mpClusterInfo[level].unk08 = node;
        mpClusterInfo[level].unk0C = 0;
        unk18 = level + 1;
        if (node->mpSubCluster) {
            FUN_00612778(node->mpSubCluster);
        }
    }
    return true;
}
#endif

// 00612b98. Not matched: the original calls the three indexed getters that are defined in their classes, and ours
// inlines them.
#ifdef NON_MATCHING
inline void cAIFSM::Core::run(ClusterInfo* info, cAIUserProcess* cAIFSMNodeProcess::* entry) {
    unk1C = info;
    cAIFSMNode* node = info->unk08;
    for (u32 i = 0; i < node->mProcessNum; i++) {
        info->unk1C = i;
        cAIFSMNodeProcess* process = node->FUN_0012ec5c(i);
        cAIUserProcess* function = process->*entry;
        if (function) {
            function->FUN_00225f40(unk20->unk04, process->mpParameter, this);
        }
    }
}

inline cAIFSMNode* cAIFSM::Core::follow(cAIFSMCluster* cluster, cAIFSMNode* node) {
    if (cluster && node) {
        for (u32 i = 0; i < node->mLinkNum; i++) {
            cAIFSMLink* link = node->FUN_0012f39c(i);
            if (link && link->mExistCondition && unk24.FUN_00257d70(link->mConditionId) && unk24.FUN_00255f74()) {
                return cluster->FUN_00201b74(link->mDestinationNodeId);
            }
        }
    }
    return 0;
}

inline void cAIFSM::Core::findNext(ClusterInfo* info) {
    cAIFSMNode* next = 0;
    for (u32 i = 0; i < info->unk04->mNodeNum; i++) {
        cAIFSMNode* node = info->unk04->FUN_00201dc4(i);
        if (node && info->unk08 != node && node->unk34 && unk24.FUN_00257d70(node->mConditionTrainsitionFromAllId) &&
            unk24.FUN_00255f74()) {
            next = node;
            break;
        }
    }
    if (!next) {
        next = follow(info->unk04, info->unk08);
    }
    if (!info->unk11) {
        if (next) {
            info->unk10 = true;
            info->unk0C = next;
        } else {
            info->unk10 = false;
        }
    }
    info->unk11 = false;
}

void cAIFSM::Core::FUN_00612b98() {
    unk0D = false;
    if (mStatus == 1) {
        return;
    }
    if (unk0E == true) {
        for (u32 i = 0; i < unk18; i++) {
            run(&mpClusterInfo[i], &cAIFSMNodeProcess::unk24);
        }
        unk0E = false;
    }
    for (u32 i = 0; i < unk18; i++) {
        bool again;
        do {
            ClusterInfo* info = &mpClusterInfo[i];
            cAIFSMNode* node = info->unk08;
            if (!node) {
                break;
            }
            if (!(node->mSetting & 1) && !info->unk14) {
                findNext(info);
            }
            s8 changed = info->unk10;
            if (changed == 1 || unk0C == true) {
                if (info->unk0C) {
                    for (u32 j = i; j < unk18; j++) {
                        run(&mpClusterInfo[j], &cAIFSMNodeProcess::unk18);
                    }
                    if (mpClusterInfo[i].unk08 != info->unk0C) {
                        mpClusterInfo[i].unk08 = info->unk0C;
                        mpClusterInfo[i].unk0C = 0;
                        unk18 = i + 1;
                        if (info->unk0C->mpSubCluster) {
                            FUN_00612778(info->unk0C->mpSubCluster);
                        }
                    }
                    info->unk0C = 0;
                }
                unk1C = info;
                if (unk58) {
                    (unk20->unk04->*unk58)();
                }
                run(info, &cAIFSMNodeProcess::unk10);
                unk0D = true;
                node = info->unk08;
            }
            info->unk10 = false;
            run(info, &cAIFSMNodeProcess::unk14);
            if ((node->mSetting & 1) && !info->unk14) {
                findNext(info);
            }
            if (info->unk10 == true) {
                changed = 1;
            }
            again = (node->mSetting & 2) != 0;
            if ((node->mSetting & 4) && changed) {
                again = true;
            }
        } while (again);
        ClusterInfo* info = &mpClusterInfo[i];
        if (info->unk14 && info->unk18 >= 0.0f) {
            info->unk18 -= sMain::mpInstance->mDeltaTime;
            if (info->unk18 <= 0.0f) {
                unk20->mStatus &= ~1;
                unk20->mStatus |= 2;
                info->unk14 = 0;
            }
        }
    }
    unk0C = false;
}
#endif

cAIFSM::Core::~Core() {
    if (mpClusterInfo) {
        delete[] mpClusterInfo;
    }
    unk10 = 0;
    mpClusterInfo = 0;
    if (mpResource) {
        mpResource->FUN_00697960();
        mpResource = 0;
    }
}

void cAIFSM::Core::FUN_00612840(rAIFSM* resource) {
    if (mpResource) {
        mpResource->FUN_00697960();
        mpResource = 0;
    }
    if (resource) {
        resource->FUN_00697924();
    }
    mpResource = resource;
    if (mpResource) {
        u32 num = mpResource->FUN_00614100();
        if (unk10 != num) {
            if (mpClusterInfo) {
                delete[] mpClusterInfo;
            }
            unk10 = 0;
            mpClusterInfo = 0;
            mpClusterInfo = new ClusterInfo[num];
            if (mpClusterInfo) {
                unk10 = num;
                unk18 = 0;
            }
        }
        unk18 = 0;
        unk24.FUN_00255b50(mpResource->mpConditionTree);
    }
    if (unk20) {
        unk24.FUN_00257d34(unk20->unk04);
    }
}

// 00613228. The original calls the node's getter of a process, FUN_0012ec5c; here it is inlined.
#ifdef NON_MATCHING
void cAIFSM::Core::FUN_00613228(u32 status) {
    u32 old = mStatus;
    mStatus = status;
    if (status == old) {
        return;
    }
    for (u32 i = 0; i < unk18; i++) {
        ClusterInfo* info = &mpClusterInfo[i];
        unk1C = info;
        cAIFSMNode* node = info->unk08;
        for (u32 j = 0; j < node->mProcessNum; j++) {
            info->unk1C = j;
            cAIFSMNodeProcess* process = node->FUN_0012ec5c(j);
            if (process->unk1C) {
                process->unk1C->FUN_00225f40(unk20->unk04, process->mpParameter, this);
            }
        }
    }
}
#endif

void cAIFSM::FUN_00613450(u32 index) {
    mStatus = 0;
    Core* core = &mCoreList[index];
    core->unk18 = 0;
    if (core->mpResource) {
        core->FUN_00612778(core->mpResource->mpRootCluster);
    }
    core->unk0C = true;
    core->unk0E = false;
}

void cAIFSM::FUN_006134ac() {
    mStatus = 0;
    for (u32 i = 0; i < unk08; i++) {
        Core* core = &mCoreList[i];
        core->unk18 = 0;
        if (core->mpResource) {
            core->FUN_00612778(core->mpResource->mpRootCluster);
        }
        core->unk0C = true;
        core->unk0E = false;
    }
}

// 00613514. It holds FUN_00613228 inline, with the same difference.
#ifdef NON_MATCHING
bool cAIFSM::FUN_00613514(MtObject* object, rAIFSM* resource, u32 index, u32 status) {
    unk04 = object;
    if (mCoreList && index < unk08) {
        mCoreList[index].FUN_00612840(resource);
    }
    vf1C(index);
    if (mCoreList && index < unk08) {
        mCoreList[index].FUN_00613228(status);
    }
    return true;
}
#endif

void cAIFSM::Core::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mpResource", "resource", &mpResource, 0, 0));
    list->FUN_002234b8(
        MtProperty(this, "mStatus", MtProperty::TYPE_U32, &cAIFSM::Core::FUN_00613220, &cAIFSM::Core::FUN_00613228));
    list->FUN_002234b8(MtProperty(this, "Free Work", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mIFree", mIFree, MtProperty::ATTR_ARRAY, 8));
    list->FUN_002234b8(MtProperty(this, "mFFree", mFFree, MtProperty::ATTR_ARRAY, 8));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
}

// 00613650, the constructor, is not written: it passes the helper the compiler makes for an array of cores, 00123e70,
// which the function table cannot name.

cAIFSM::~cAIFSM() {
    clearCores();
}

void cAIFSM::vf20() {
    for (u32 i = 0; i < unk08; i++) {
        unk10 = &mCoreList[i];
        vf24(unk10);
        unk10->FUN_00612b98();
        vf28(unk10);
    }
}

void cAIFSM::vf24(Core* core) {
}

void cAIFSM::vf28(Core* core) {
}

cResource* cAIFSM::FUN_00612420(u32 index) {
    if (!mCoreList || index >= unk08) {
        return 0;
    }
    return mCoreList[index].mpResource;
}

u32 cAIFSM::FUN_00612414() {
    return unk08;
}

void cAIFSM::FUN_0061241c(u32 num) {
}

MtObject* cAIFSM::FUN_0061361c(u32 index) {
    if (!mCoreList || index >= unk08) {
        return 0;
    }
    return &mCoreList[index];
}

void cAIFSM::FUN_00613648(MtObject* core, u32 index) {
}

u32 cAIFSM::Core::FUN_00613220() {
    return mStatus;
}

// 0012e358 is not written: it only branches to FUN_0012e35c, which follows it, and written here it gets that
// function inlined instead.

bool cAIFSMData::FUN_0012e35c(u32 num) {
    Unk00722300 tag;
    clearCores();
    mpCore = new (tag) Core*[num];
    if (!mpCore) {
        return false;
    }
    unk44 = num;
    memset(mpCore, 0, num * sizeof(Core*));
    return true;
}

void cAIFSMData::vf10(MtPropertyList* list) {
    cAIObject::vf10(list);
    list->FUN_002234b8(MtProperty(this, "mIFree", mIFree, MtProperty::ATTR_ARRAY, 8));
    list->FUN_002234b8(MtProperty(this, "mFFree", mFFree, MtProperty::ATTR_ARRAY, 8));
    list->FUN_002234b8(MtProperty(this, "mpCore", MtProperty::TYPE_CLASS_REF, &cAIFSMData::FUN_006b5f34,
                                  &cAIFSMData::FUN_0012e9a0, 0, &cAIFSMData::FUN_006b5d8c, &cAIFSMData::FUN_0012e358));
}

cAIFSMData::~cAIFSMData() {
    clearCores();
    if (unk50) {
        DTI.getAllocator()->memFree(unk50);
    }
    unk4C = 0;
    unk50 = 0;
}

void cAIFSMData::FUN_0012e9a0(MtObject* core, u32 index) {
    if (mpCore && index < unk44) {
        mpCore[index] = static_cast<Core*>(core);
    }
}

u32 cAIFSMData::FUN_006b5d8c() const {
    return unk44;
}

MtObject* cAIFSMData::FUN_006b5f34(u32 index) const {
    return (mpCore && index < unk44) ? mpCore[index] : 0;
}

MT_NEW_INSTANCE(cAIFSM)
MT_NEW_INSTANCE(cAIFSM::Core::ClusterInfo)
MT_NEW_INSTANCE(cAIFSMProcessContainer)

MT_NEW_INSTANCE(cAIFSMData)

void cAIFSMData::Core::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mResourceId", &mResourceId));
    list->FUN_002234b8(MtProperty(this, "mIFree", mIFree, MtProperty::ATTR_ARRAY, 8));
    list->FUN_002234b8(MtProperty(this, "mFFree", mFFree, MtProperty::ATTR_ARRAY, 8));
    list->FUN_002234b8(MtProperty(this, "mpCluster", MtProperty::TYPE_CLASS_REF, &cAIFSMData::Core::FUN_006b5d94,
                                  &cAIFSMData::Core::FUN_0012e550, 0, &cAIFSMData::Core::FUN_006b5db0,
                                  &cAIFSMData::Core::FUN_0012e724));
}

void cAIFSMData::Core::FUN_0012e550(MtObject* cluster, u32 index) {
    if (mpCluster && index < unk50) {
        mpCluster[index] = static_cast<Cluster*>(cluster);
    }
}

// 0012e724 is not written: like 0012e358, it only branches to the function that follows it.

bool cAIFSMData::Core::FUN_0012e728(u32 num) {
    Unk00722300 tag;
    clearClusters();
    mpCluster = new (tag) Cluster*[num];
    if (!mpCluster) {
        return false;
    }
    unk50 = num;
    memset(mpCluster, 0, num * sizeof(Cluster*));
    return true;
}

cAIFSMData::Core::~Core() {
    clearClusters();
}

u32 cAIFSMData::Core::FUN_006b5db0() const {
    return unk50;
}

MtObject* cAIFSMData::Core::FUN_006b5d94(u32 index) const {
    return (mpCluster && index < unk50) ? mpCluster[index] : 0;
}

MT_NEW_INSTANCE(cAIFSMData::Core)

void cAIFSMData::Cluster::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mId", &mId));
    list->FUN_002234b8(MtProperty(this, "mNextId", &mNextId));
    list->FUN_002234b8(MtProperty(this, "mStatus", &mStatus));
}

cAIFSMData::Cluster::~Cluster() {
}

MT_NEW_INSTANCE(cAIFSMData::Cluster)
