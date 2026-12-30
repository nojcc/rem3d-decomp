#include "engine/sResource.h"

#include "engine/MtPropertyList.h"
#include "engine/rArchive.h"
#include "engine/rVramLoadList.h"
#include "sdk/svc.h"
#include <stdio.h>
#include <string.h>

MT_NEW_INSTANCE(sResource::RemoteInfo)
MT_NEW_INSTANCE(sResource::TypeInfo)
MT_NEW_INSTANCE_ARGS(sResource, (0x100000, 0x28000))

sResource::RemoteInfo::MyDTI sResource::RemoteInfo::DTI("sResource::RemoteInfo", dtiOf<MtObject>(),
                                                        sizeof(sResource::RemoteInfo));
sResource::TypeInfo::MyDTI sResource::TypeInfo::DTI("sResource::TypeInfo", dtiOf<MtObject>(),
                                                    sizeof(sResource::TypeInfo));
sResource::MyDTI sResource::DTI("sResource", dtiOf<cSystem>(), sizeof(sResource));

void sResource::RemoteInfo::setFolderName(const char* name) {
    snprintf(mFolderName, sizeof(mFolderName), "%s", name);
    mFolderName[sizeof(mFolderName) - 1] = '\0';
    unk8C = strlen(mFolderName);
}

void sResource::RemoteInfo::setPCName(const char* name) {
    snprintf(mPCName, sizeof(mPCName), "%s", name);
    mPCName[sizeof(mPCName) - 1] = '\0';
    unk88 = strlen(mPCName);
}

const char* sResource::RemoteInfo::getFolderName() {
    return mFolderName;
}

const char* sResource::RemoteInfo::getPCName() {
    return mPCName;
}

void sResource::RemoteInfo::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mEnable", &mEnable, MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "mPCName", MtProperty::TYPE_CSTRING, &sResource::RemoteInfo::getPCName,
                                  &sResource::RemoteInfo::setPCName));
    list->FUN_002234b8(MtProperty(this, "mFolderName", MtProperty::TYPE_CSTRING, &sResource::RemoteInfo::getFolderName,
                                  &sResource::RemoteInfo::setFolderName));
}

// 006a3634. Not matched: the original keeps the count in r3 and the address of the entry in r2 in the search, here the
// two are exchanged, and it puts the path in place before the mode for the call.
#ifdef NON_MATCHING
cResource* FUN_006a3634(sResource* resources, cResource* resource, u32 mode) {
    if (resource && (resource->mAttr & 8)) {
        const MtDTI* dti = resource->getDTI()->mpParent;
        for (;;) {
            if (!dti) {
                return 0;
            }
            if (!(dti->mAttr & 1)) {
                break;
            }
            dti = dti->mpParent;
        }
        sResource::TypeInfo* info = resources->findTypeInfo(dti);
        if (info && (info->mAttr & 0x10)) {
            if (cResource* other = resources->vf30(*dti, resource->mPath, mode)) {
                return other;
            }
        }
    }
    return 0;
}
#endif

MtAllocator* sResource::FUN_006a36f4() {
    return DTI.FUN_008048e0();
}

void sResource::FUN_006a39d0(cResource* resource, u32 probe) {
    if (resource->mAttr & 0x8000) {
        return;
    }
    cResource** slot = mpResources[static_cast<u32>(resource->mID >> probe) & 0x7ff];
    for (u32 i = 0; i < 4; ++i) {
        if (slot[i] == resource) {
            slot[i] = 0;
            return;
        }
    }
    if (probe < 16) {
        FUN_006a39d0(resource, probe + 1);
    }
}

// 006a478c. Not matched: the original branches around the part that links the node to the one that was first; here
// those instructions are conditional.
#ifdef NON_MATCHING
void sResource::FUN_006a478c(rVramLoadList* list) {
    if (!list) {
        return;
    }
    FUN_0064eee4();
    VramLoadNode* node = mppVramLoadFree[mVramLoadNum];
    node->mpList = list;
    ++mVramLoadNum;
    node->mpPrev = 0;
    if (!mpVramLoadTop) {
        node->mpNext = 0;
    } else {
        node->mpNext = mpVramLoadTop;
        mpVramLoadTop->mpPrev = node;
    }
    mpVramLoadTop = node;
    FUN_0064ef7c();
}
#endif

// The name is ours. The local is needed for the order in which the two are compared.
static inline bool isCurrentThread(u32 id) {
    u32 current = getCurrentThreadId();
    return id == current;
}

void sResource::FUN_006a4a18() {
    if (isCurrentThread(unkC040) && unkC05C) {
        unkC05C = false;
        unkC05D = true;
        do {
            sleepFor(milliSeconds(1));
        } while (unkC05D);
    }
}

void sResource::FUN_006a4aa0(rVramLoadList* list) {
    if (!list) {
        return;
    }
    FUN_0064eee4();
    for (VramLoadNode* node = mpVramLoadTop; node; node = node->mpNext) {
        if (node->mpList == list) {
            --mVramLoadNum;
            if (node->mpPrev) {
                node->mpPrev->mpNext = node->mpNext;
            } else {
                mpVramLoadTop = node->mpNext;
            }
            if (node->mpNext) {
                node->mpNext->mpPrev = node->mpPrev;
            }
            mppVramLoadFree[mVramLoadNum] = node;
            break;
        }
    }
    FUN_0064ef7c();
}

void sResource::FUN_006a4b30() {
    unkC05C = false;
    unkC05D = false;
}

void sResource::FUN_006a4b44(u32 value) {
    mLoaderActiveTime = value < 2 ? 1 : value;
}

void sResource::FUN_006a4b58() {
    unkC05C = true;
    while (!unkC05D && isLoading()) {
        sleepFor(milliSeconds(1));
    }
    rArchive::FUN_0067fea8();
}

void sResource::vf1C() {
}

void sResource::vf18() {
    for (u32 i = 0; i < 64; ++i) {
        vf28();
    }
}

void sResource::vf28() {
}

void sResource::FUN_006a4cac(cResource* resource) {
    FUN_0064eee4();
    ++resource->mRefCount;
    FUN_0064ef7c();
}

bool sResource::FUN_006a4bdc(u64 id) {
    bool found = false;
    FUN_0064eee4();
    for (VramLoadNode* node = mpVramLoadTop; node; node = node->mpNext) {
        for (u32 i = 0; i < node->mpList->getNum(); ++i) {
            if (node->mpList->FUN_0020a398(id)) {
                found = true;
            }
        }
    }
    FUN_0064ef7c();
    return found;
}

cResource* sResource::FUN_006a5a00(u64 id, u32 probe) {
    cResource** slot = mpResources[static_cast<u32>(id >> probe) & 0x7ff];
    for (int i = 0; i < 4; ++i) {
        cResource* resource = slot[i];
        if (resource && resource->mID == id) {
            return resource;
        }
    }
    if (probe < 16) {
        return FUN_006a5a00(id, probe + 1);
    }
    return 0;
}

void sResource::TypeInfo::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mAttr", &mAttr, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mExt", &mExt, MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "mName", MtProperty::TYPE_CSTRING, &sResource::TypeInfo::getName,
                                  &sResource::TypeInfo::setName, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mSuper", MtProperty::TYPE_CSTRING, &sResource::TypeInfo::getSuper,
                                  &sResource::TypeInfo::setSuper, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mSize", MtProperty::TYPE_U32, &sResource::TypeInfo::getSize,
                                  &sResource::TypeInfo::setSize, MtProperty::ATTR_READ_ONLY));
}

void sResource::vf10(MtPropertyList* list) {
    cSystem::vf10(list);
    list->FUN_002234b8(MtProperty(this, "Load", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mAutoUpdate", &mAutoUpdate, MtProperty::ATTR_100));
    list->FUN_002234b8(MtProperty(this, "mOptimizeEnable", &mOptimizeEnable, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "mLoaderWaitTime", &mLoaderWaitTime, MtProperty::ATTR_100));
    list->FUN_002234b8(MtProperty(this, "mLoaderActiveTime", &mLoaderActiveTime, MtProperty::ATTR_100));
    list->FUN_002234b8(MtProperty(this, "BuildResource", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "Build Archive", static_cast<MtProperty::Func>(&sResource::FUN_006a33e4),
                                  MtProperty::ATTR_BUTTON | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "mBuildComplete", &mBuildComplete, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "Path", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(
        MtProperty(this, "mRootDirectory", &mRootDirectory, MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(
        MtProperty(this, "mResourceFolder", &mResourceFolder, MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(
        MtProperty(this, "mNativeFolder", &mNativeFolder, MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(
        MtProperty(this, "mResourcePath", &mResourcePath, MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(
        MtProperty(this, "mNativePath", &mNativePath, MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "RemoteResourceConvert", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "TypeInfo", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mTypeInfo", mTypeInfo[0],
                                  MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP | MtProperty::ATTR_ARRAY,
                                  mTypeNum));
}

void sResource::TypeInfo::setName(const char*) {
}

void sResource::TypeInfo::setSuper(const char*) {
}

void sResource::TypeInfo::setSize(u32) {
}

const char* sResource::TypeInfo::getName() const {
    return mpDTI->mName;
}

const char* sResource::TypeInfo::getSuper() const {
    return mpDTI->mpParent->mName;
}

u32 sResource::TypeInfo::getSize() const {
    return mpDTI->mSize;
}
