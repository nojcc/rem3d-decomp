#include "engine/sResource.h"

#include "engine/MtFile.h"
#include "engine/MtFileStream.h"
#include "engine/MtNullptr.h"
#include "engine/MtPropertyList.h"
#include "engine/rArchive.h"
#include "engine/rVramLoadList.h"
#include "sdk/svc.h"
#include <stdio.h>
#include <string.h>

// The lower case of each character.
extern const int DAT_008bf4bc[];
// Probably compares two strings without regard to case.
int FUN_00807d50(const char* left, const char* right);

// Writes a string in lower case. The name is ours.
static inline void toLower(char* dst, const char* src) {
    u32 len = strlen(src);
    for (u32 i = 0; src[i]; ++i) {
        dst[i] = DAT_008bf4bc[static_cast<signed char>(src[i])];
    }
    dst[len] = '\0';
}

// The ID of the resource of a class at a path: the class's ID and the CRC of the path in lower case. The name is ours.
static inline u64 makeResourceID(const MtDTI& dti, const char* path) {
    char lower[264];
    toLower(lower, path);
    u32 crc = FUN_00478bfc(lower, 0xffffffff);
    return (static_cast<u64>(dti.mID) << 32) | crc;
}

// The quality of a resource by the bits of the mode that ask for one. The name is ours.
static inline u32 qualityOfMode(u32 mode) {
    if (mode & 0x8000) {
        return 4;
    }
    if (mode & 0x4000) {
        return 3;
    }
    if (mode & 0x2000) {
        return 1;
    }
    if (mode & 0x1000) {
        return 0;
    }
    return 2;
}

// Bit 4 of the state: probably that loading failed. The name is ours.
static inline bool isFailed(const cResource* resource) {
    return resource->getState(4);
}

// A resource that the table gives up instead of handing it out again. The name is ours.
static inline bool isUnusable(const cResource* resource) {
    return isFailed(resource) || resource->getState(6);
}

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
            const char* path = resource->mPath;
            if (cResource* other = resources->vf30(*dti, path, mode)) {
                return other;
            }
        }
    }
    return 0;
}

void sResource::FUN_006a3348(cResource* resource, u32 probe) {
    if (resource->mAttr & 0x8000) {
        return;
    }
    cResource** slot = mpResources[static_cast<u32>(resource->mID >> probe) & 0x7ff];
    for (u32 i = 0; i < 4; ++i) {
        if (!slot[i]) {
            slot[i] = resource;
            return;
        }
    }
    if (probe < 16) {
        FUN_006a3348(resource, probe + 1);
    }
}

#ifdef NON_MATCHING
// Same code where FUN_006a4a18 is a call. The compiler puts that function into this one while fewer than three
// functions of this file call it in this build: the third, the loading thread FUN_006a3a70, is not matched.
cResource* sResource::FUN_006a3700(const MtDTI& dti, const char* path, u64 id, u32 mode) {
    cResource* resource = static_cast<cResource*>(dti.newInstance());
    resource->mID = id;
    u32 quality = qualityOfMode(mode);
    resource->mQuality = quality;
    strncpy(resource->mPath, path, sizeof(resource->mPath));
    {
        char name[512];
        FUN_006a3144(name, resource);
        MtFile file(name, 1);
        MtFileStream stream(&file);
        if (stream.vf18()) {
            resource->mSize = stream.vf48();
            FUN_006a4a18();
            if (resource && resource->mSize && resource->vf2C(stream) && resource->vf28()) {
                resource->mState |= 1;
                resource->mTag = FUN_00804524(&unk25110);
            } else {
                resource->mState |= 0x10;
            }
            stream.vf2C();
        } else if ((resource->mAttr & 4) && (mode & 0x40)) {
            resource->vf24();
            resource->mState |= 1;
            resource->mTag = FUN_00804524(&unk25110);
        } else {
            resource->mState |= 0x10;
        }
    }
    if (isFailed(resource)) {
        delete resource;
        return 0;
    }
    FUN_0064eee4();
    if (cResource* other = FUN_006a5a00(id, 0)) {
        if (isUnusable(other)) {
            FUN_006a39d0(other, 0);
        } else {
            ++other->mRefCount;
            FUN_0064ef7c();
            delete resource;
            return other;
        }
    }
    FUN_006a3348(resource, 0);
    FUN_0064ef7c();
    return resource;
}
#endif

MtAllocator* sResource::FUN_006a36f4() {
    return DTI.FUN_008048e0();
}

// 006a4504. Not matched: the original stores the entry's DTI through the entry's own address, and two instructions
// around that are in the other order.
#ifdef NON_MATCHING
void sResource::FUN_006a4504(const MtDTI& parent) {
    for (const MtDTI* dti = parent.mpChild; dti; dti = dti->mpNext) {
        // The bit of the attributes that probably marks a class without objects.
        bool abstract = dti->mAttr & 1;
        if (!abstract) {
            const MtDTI* base = dti;
            u32 num = mTypeNum++;
            TypeInfo& info = mTypeInfo[num];
            info.mpDTI = dti;
            cResource* resource = static_cast<cResource*>(dti->newInstance());
            // A class that makes no object is asked for one of its parent's.
            while (!resource && base) {
                base = base->mpParent;
                if (!base) {
                    break;
                }
                resource = static_cast<cResource*>(base->newInstance());
            }
            if (resource) {
                info.mExt = resource->vf1C();
                info.mAttr = resource->mAttr;
                resource->FUN_00697960();
            }
        }
        FUN_006a4504(*dti);
    }
}
#endif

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

// 006a3a70. Not matched: the entry of the lock is not the original's, as at cSystem's FUN_0064eee4; the release
// lacks a copy of the lock's address; the compiler keeps the constants 0 and 1 in other registers; and the copy of
// FUN_006a4a18 in it reads the thread's ID into another register.
#ifdef NON_MATCHING
// Loads a resource from the file of a name, on the thread that loads. The name is ours.
static inline bool loadFile(cResource* resource, const char* name) {
    bool loaded = false;
    MtFile file(name, 5);
    MtFileStream stream(&file);
    if (stream.vf18()) {
        resource->mSize = stream.vf48();
        sResource::mpInstance->FUN_006a4a18();
        if (resource && resource->mSize && resource->vf2C(stream) && resource->vf28()) {
            loaded = true;
        }
    }
    stream.vf2C();
    return loaded;
}

void sResource::FUN_006a3a70(sResource* resources) {
    while (!resources->unkC034 || resources->unkD074) {
        cResource* resource = nullptr;
        if (resources->isShared()) {
            resources->mCriticalSection.enter();
        }
        if (resources->unkD074) {
            resource = resources->mpLoadQueue[0];
            for (u32 i = 0; i < resources->unkD074 - 1; ++i) {
                resources->mpLoadQueue[i] = resources->mpLoadQueue[i + 1];
            }
            resources->mpLoadQueue[--resources->unkD074] = 0;
            resources->unkD0BC = true;
        } else {
            resources->unkD0BC = false;
        }
        if (resources->isShared()) {
            resources->mCriticalSection.leave();
        }
        if (!resource) {
            resources->unkC050.FUN_0080d4d8();
            continue;
        }
        if (!resource->getState(0)) {
            strncpy(resources->unkD078, resource->mPath, sizeof(resources->unkD078));
            resources->unkD0B8 = resource->mAttr;
            resources->FUN_006a4a18();
            char name[264];
            resources->FUN_006a3144(name, resource);
            if (resource->getState(6)) {
                resource->mState |= 0x10;
            } else {
                bool loaded = loadFile(resource, name);
                if (loaded) {
                    resource->mState |= 1;
                    resource->mTag = FUN_00804524(&resources->unk25110);
                } else {
                    resource->mState |= 0x10;
                }
            }
            resources->unkD078[0] = '\0';
        }
        if (resource) {
            resource->FUN_00697960();
        }
    }
    resources->unkD0BC = false;
}
#endif

// 006a478c. Not matched: the original reads the first node into r3 and only then makes the zero, in r2; here the
// zero is made first and the two registers are exchanged.
#ifdef NON_MATCHING
void sResource::FUN_006a478c(rVramLoadList* list) {
    if (!list) {
        return;
    }
    FUN_0064eee4();
    VramLoadNode* node = mppVramLoadFree[mVramLoadNum];
    node->mpList = list;
    ++mVramLoadNum;
    VramLoadNode* top = mpVramLoadTop;
    node->mpPrev = 0;
    if (!top) {
        node->mpNext = 0;
    } else {
        node->mpNext = mpVramLoadTop;
        mpVramLoadTop->mpPrev = node;
    }
    mpVramLoadTop = node;
    FUN_0064ef7c();
}
#endif

// 006a47fc. Not matched: the original branches after each of the two tests of hasText; here the second load and
// compare are conditional instead.
#ifdef NON_MATCHING
void sResource::FUN_006a47fc(const char* path) {
    char root[264] = { 0 };
    strncpy(root, path, 261);
    u32 length = strlen(root);
    if (length && root[length - 1] == '\\') {
        root[length - 1] = '\0';
    }
    mRootDirectory = root;
    if (mResourceFolder.hasText()) {
        mResourcePath.FUN_0066e700("%s\\%s", mRootDirectory.c_str(), mResourceFolder.c_str());
    } else {
        mResourcePath = mResourceFolder;
    }
    if (mNativeFolder.hasText()) {
        mNativePath.FUN_0066e700("%s\\%s", mRootDirectory.c_str(), mNativeFolder.c_str());
    } else {
        mNativePath = mNativeFolder;
    }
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

#ifdef NON_MATCHING
// Same code where FUN_006a5a00 is a call. The compiler puts that function into this one while too few functions
// of this file call it: the others that do are not matched.
cResource* sResource::vf30(const MtDTI& dti, const char* path, u32 mode) {
    if (!strlen(path)) {
        return 0;
    }
    u64 id = makeResourceID(dti, path);
    FUN_0064eee4();
    cResource* resource = FUN_006a5a00(id, 0);
    if (resource) {
        if (isUnusable(resource)) {
            FUN_006a39d0(resource, 0);
        } else {
            // The results are not used; probably what tested them was a message that the release build lacks.
            resource->getDTI();
            const char* name = resource->mPath;
            FUN_00807d50(name, path);
            ++resource->mRefCount;
            FUN_0064ef7c();
            return resource;
        }
    }
    FUN_0064ef7c();
    if (mode & 0x80) {
        return 0;
    }
    if (mode & 0x200) {
        return FUN_006a5c5c(dti, path, 0, 2);
    }
    if (unkC033) {
        mode |= 0x20;
    }
    if (mode & 1) {
        resource = FUN_006a3700(dti, path, id, mode);
    }
    if (mode & 2) {
        resource = FUN_006a5ad4(dti, path, id, mode);
    }
    if (!resource) {
        return 0;
    }
    if (mode & 0x100) {
        resource->mAttr |= 0x800;
    }
    return resource;
}
#endif

#ifdef NON_MATCHING
// Same code where FUN_006a4a18 is a call. The compiler puts that function into this one while fewer than three
// functions of this file call it in this build: the third, the loading thread FUN_006a3a70, is not matched.
cResource* sResource::vf34(MtStream& stream, const MtDTI& dti, const char* path, u32 quality) {
    if (!strlen(path)) {
        return 0;
    }
    u64 id = makeResourceID(dti, path);
    FUN_0064eee4();
    if (cResource* found = FUN_006a5a00(id, 0)) {
        if (isUnusable(found)) {
            FUN_006a39d0(found, 0);
        } else {
            ++found->mRefCount;
            FUN_0064ef7c();
            return found;
        }
    }
    FUN_0064ef7c();
    cResource* resource = static_cast<cResource*>(dti.newInstance());
    cResource& loaded = *resource;
    loaded.mID = id;
    loaded.mSize = stream.vf48();
    loaded.mAttr |= 0x80;
    loaded.mQuality = quality;
    strncpy(loaded.mPath, path, sizeof(loaded.mPath));
    FUN_0064eee4();
    if (cResource* other = FUN_006a5a00(id, 0)) {
        if (isUnusable(other)) {
            FUN_006a39d0(other, 0);
        } else {
            ++other->mRefCount;
            FUN_0064ef7c();
            delete resource;
            return other;
        }
    }
    FUN_006a3348(resource, 0);
    FUN_0064ef7c();
    FUN_006a4a18();
    if (resource) {
        if (resource->mSize && resource->vf2C(stream) && resource->vf28()) {
            resource->mState |= 1;
            resource->mTag = FUN_00804524(&unk25110);
            return resource;
        }
        resource->FUN_00697960();
    }
    return 0;
}
#endif

#ifdef NON_MATCHING
// Same code where FUN_006a5a00 is a call, as at vf30.
cResource* sResource::vf38(u64 id) {
    FUN_0064eee4();
    if (cResource* resource = FUN_006a5a00(id, 0)) {
        if (isUnusable(resource)) {
            FUN_006a39d0(resource, 0);
        } else {
            ++resource->mRefCount;
            FUN_0064ef7c();
            return resource;
        }
    }
    FUN_0064ef7c();
    return 0;
}
#endif

#ifdef NON_MATCHING
// Same code where FUN_006a39d0 is a call. The compiler puts that function into this one while too few functions of
// this file call it: the others that do are not matched.
void sResource::vf3C(cResource* resource) {
    bool release = false;
    FUN_0064eee4();
    if (--resource->mRefCount == 0) {
        FUN_006a39d0(resource, 0);
        release = true;
    }
    FUN_0064ef7c();
    if (release) {
        delete resource;
    }
}
#endif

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

#ifdef NON_MATCHING
// Same code where FUN_006a3348 is a call. The compiler puts that function into this one while only this and
// FUN_006a5c5c call it here.
cResource* sResource::FUN_006a5ad4(const MtDTI& dti, const char* path, u64 id, u32 mode) {
    cResource* resource = static_cast<cResource*>(dti.newInstance());
    resource->mID = id;
    u32 quality = qualityOfMode(mode);
    resource->mQuality = quality;
    resource->mAttr |= 0x200;
    strncpy(resource->mPath, path, sizeof(resource->mPath));
    FUN_0064eee4();
    if (cResource* other = FUN_006a5a00(id, 0)) {
        if (isUnusable(other)) {
            FUN_006a39d0(other, 0);
        } else {
            ++other->mRefCount;
            FUN_0064ef7c();
            delete resource;
            return other;
        }
    }
    FUN_006a3348(resource, 0);
    mpLoadQueue[unkD074++] = resource;
    ++resource->mRefCount;
    if (!unkD0BC) {
        unkC050.FUN_008083fc();
    }
    FUN_0064ef7c();
    return resource;
}
#endif

#ifdef NON_MATCHING
// Same code where FUN_006a3348 is a call, as at FUN_006a5ad4.
cResource* sResource::FUN_006a5c5c(const MtDTI& dti, const char* path, u32 size, u32 quality) {
    u64 id = makeResourceID(dti, path);
    FUN_0064eee4();
    if (cResource* found = FUN_006a5a00(id, 0)) {
        if (isUnusable(found)) {
            FUN_006a39d0(found, 0);
        } else {
            ++found->mRefCount;
            FUN_0064ef7c();
            return found;
        }
    }
    FUN_0064ef7c();
    cResource* resource = static_cast<cResource*>(dti.newInstance());
    resource->mSize = size;
    resource->mID = id;
    resource->mAttr |= 0x80;
    resource->mQuality = quality;
    strncpy(resource->mPath, path, sizeof(resource->mPath));
    FUN_0064eee4();
    if (cResource* other = FUN_006a5a00(id, 0)) {
        if (isUnusable(other)) {
            FUN_006a39d0(other, 0);
        } else {
            ++other->mRefCount;
            FUN_0064ef7c();
            delete resource;
            return other;
        }
    }
    FUN_006a3348(resource, 0);
    FUN_0064ef7c();
    return resource;
}
#endif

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
