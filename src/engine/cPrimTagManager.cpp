#include "engine/cPrimTagManager.h"

#include "engine/cPrim.h"

cPrimTagManager::MyDTI cPrimTagManager::DTI("cPrimTagManager", dtiOf<cPrimObj>(), sizeof(cPrimTagManager));

MT_NEW_INSTANCE(cPrimTagManager)
MT_ALIGNED_NEW(cPrimTagManager)

cPrimTagManager::cPrimTagManager(u32 size)
    : mpTags(0), mpSortEntries(0), mSize(size),
      mTagNum(size / (sizeof(cPrimTagList::Tag) + sizeof(cPrimTagList::SortEntry))) {
    mpTags = static_cast<cPrimTagList::Tag*>(DTI.getAllocator()->memAlloc(mTagNum * sizeof(cPrimTagList::Tag), 16));
    mpSortEntries = static_cast<cPrimTagList::SortEntry*>(
        DTI.getAllocator()->memAlloc(mTagNum * sizeof(cPrimTagList::SortEntry), 16));
}

cPrimTagManager::~cPrimTagManager() {
    if (mpTags) {
        DTI.getAllocator()->memFree(mpTags);
        mpTags = 0;
    }
    if (mpSortEntries) {
        DTI.getAllocator()->memFree(mpSortEntries);
        mpSortEntries = 0;
    }
}

void cPrimTagManager::FUN_0024e34c(cPrim** prims, u32 num) {
    u32 share = mTagNum / num;
    u32 offset = 0;
    for (u32 i = 0; i < num; i++) {
        cPrimTagList::Tag* tags = mpTags + offset;
        cPrimTagList::SortEntry* entries = mpSortEntries + offset;
        prims[i]->mpTagList->setMemory(tags, entries, share);
        offset += share;
    }
}
