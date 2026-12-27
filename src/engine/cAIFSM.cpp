#include "engine/cAIFSM.h"
#include "engine/cAIFSMData.h"
#include "engine/MtNew.h"
#include "engine/MtPropertyList.h"

#include <string.h>

// 00612454. One instruction short: the original loads 32, mIFree's attribute, before the add of mCoreList.
#ifdef NON_MATCHING
void cAIFSM::vf10(MtPropertyList* list) {
    cAIObject::vf10(list);
    list->FUN_002234b8(MtProperty(this, "mStatus", &mStatus));
    list->FUN_002234b8(MtProperty(this, "mCoreList", MtProperty::TYPE_CLASS_REF, &cAIFSM::FUN_0061361c,
                                  &cAIFSM::FUN_00613648, 0, &cAIFSM::FUN_00612414, &cAIFSM::FUN_0061241c));
    list->FUN_002234b8(MtProperty(this, "Free Work", MtProperty::TYPE_GROUP, 4));
    list->FUN_002234b8(MtProperty(this, "mIFree", mIFree, MtProperty::ATTR_ARRAY, 8));
    list->FUN_002234b8(MtProperty(this, "mFFree", mFFree, MtProperty::ATTR_ARRAY, 8));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
}
#endif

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

// 006132c4 and 0061335c, the destructors of Core, are not written: they match, but the destructor they pass for the
// array of ClusterInfo is at cAIObject's D1, 006965a8, and no name of ClusterInfo's can lie there.

void cAIFSM::Core::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mpResource", "resource", &mpResource, 0, 0));
    list->FUN_002234b8(
        MtProperty(this, "mStatus", MtProperty::TYPE_U32, &cAIFSM::Core::FUN_00613220, &cAIFSM::Core::FUN_00613228));
    list->FUN_002234b8(MtProperty(this, "Free Work", MtProperty::TYPE_GROUP, 4));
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
