#include "engine/sResource.h"

#include "engine/MtPropertyList.h"
#include "engine/rArchive.h"
#include "sdk/svc.h"
#include <stdio.h>
#include <string.h>

MT_NEW_INSTANCE(sResource::RemoteInfo)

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

// The game has this as an inline member of the class. It is here because what would emit it is the table of virtual
// functions, which needs vf10.
sResource::RemoteInfo::~RemoteInfo() {
}

#ifdef NON_MATCHING
// Short of the game's: the game calls the function that adds a property, as it does in a file with more callers of
// it. The other classes of the file are not declared yet.
void sResource::RemoteInfo::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mEnable", &mEnable, MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "mPCName", MtProperty::TYPE_CSTRING, &sResource::RemoteInfo::getPCName,
                                  &sResource::RemoteInfo::setPCName));
    list->FUN_002234b8(MtProperty(this, "mFolderName", MtProperty::TYPE_CSTRING, &sResource::RemoteInfo::getFolderName,
                                  &sResource::RemoteInfo::setFolderName));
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

// 006a4a18. Not matched: it reads the thread handle from the file's constant table, which also holds the pointers
// that the vf10 functions of this file use, and those are not written.
#ifdef NON_MATCHING
// The name is ours.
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
#endif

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
    unkC058 = value < 2 ? 1 : value;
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
