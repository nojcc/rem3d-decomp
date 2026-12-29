#include "engine/MtNew.h"
#include "engine/MtPropertyList.h"
#include "engine/Unk001e6d3c.h"
#include "engine/rAI.h"

#include <string.h>

MT_NEW_INSTANCE(rAI::TaskPerformanceInfo::LOD)
MT_NEW_INSTANCE(rAI::TaskPerformanceInfo)
MT_NEW_INSTANCE(rAI)

void rAI::vf10(MtPropertyList* list) {
    cResource::vf10(list);
    list->FUN_002234b8(MtProperty(this, "mTaskPerformanceIndicator", &mTaskPerformanceIndicator));
    list->FUN_002234b8(MtProperty(this, "mpTaskPerformanceInfoList", MtProperty::TYPE_CLASS_REF, &rAI::FUN_00467348,
                                  &rAI::FUN_00467364, MtProperty::ATTR_400, &rAI::FUN_0046737c, &rAI::FUN_00467384));
}

void rAI::TaskPerformanceInfo::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mDTIName", &mDTIName));
    list->FUN_002234b8(MtProperty(this, "mPerformanceIndicator", &mPerformanceIndicator));
    list->FUN_002234b8(MtProperty(this, "mAllowTime", &mAllowTime));
    list->FUN_002234b8(MtProperty(this, "mOverloadManageType", &mOverloadManageType));
    list->FUN_002234b8(MtProperty(this, "mpLODList", MtProperty::TYPE_CLASS_REF, &TaskPerformanceInfo::FUN_0046719c,
                                  &TaskPerformanceInfo::FUN_004671b8, 0, &TaskPerformanceInfo::FUN_004671d0,
                                  &TaskPerformanceInfo::FUN_004671d8));
}

void rAI::TaskPerformanceInfo::LOD::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mEnablePerformanceManage", &mEnablePerformanceManage));
    list->FUN_002234b8(MtProperty(this, "mPerformanceIndicator", &mPerformanceIndicator));
    list->FUN_002234b8(MtProperty(this, "mOverloadManageType", &mOverloadManageType));
}

rAI::TaskPerformanceInfo::LOD::~LOD() {
}

rAI::TaskPerformanceInfo::LOD* rAI::TaskPerformanceInfo::FUN_0046719c(u32 index) {
    if (mpLODList && index < mLODNum) {
        return mpLODList[index];
    }
    return 0;
}

void rAI::TaskPerformanceInfo::FUN_004671b8(LOD* lod, u32 index) {
    if (mpLODList && index < mLODNum) {
        mpLODList[index] = lod;
    }
}

u32 rAI::TaskPerformanceInfo::FUN_004671d0() {
    return mLODNum;
}

void rAI::TaskPerformanceInfo::FUN_004671d8(u32 num) {
    Unk00722300 tag;
    clearLODList();
    if (num) {
        mpLODList = new (tag) LOD*[num];
        if (mpLODList) {
            mLODNum = num;
            memset(mpLODList, 0, num * sizeof(LOD*));
        }
    }
}

rAI::TaskPerformanceInfo::~TaskPerformanceInfo() {
    clearLODList();
}

rAI::TaskPerformanceInfo* rAI::FUN_00467348(u32 index) {
    if (mpTaskPerformanceInfoList && index < mTaskPerformanceInfoNum) {
        return mpTaskPerformanceInfoList[index];
    }
    return 0;
}

void rAI::FUN_00467364(TaskPerformanceInfo* info, u32 index) {
    if (mpTaskPerformanceInfoList && index < mTaskPerformanceInfoNum) {
        mpTaskPerformanceInfoList[index] = info;
    }
}

u32 rAI::FUN_0046737c() {
    return mTaskPerformanceInfoNum;
}

void rAI::FUN_00467384(u32 num) {
    Unk00722300 tag;
    clearTaskPerformanceInfoList();
    if (num) {
        mpTaskPerformanceInfoList = new (tag) TaskPerformanceInfo*[num];
        if (mpTaskPerformanceInfoList) {
            mTaskPerformanceInfoNum = num;
            memset(mpTaskPerformanceInfoList, 0, num * sizeof(TaskPerformanceInfo*));
        }
    }
}

bool rAI::vf2C(MtStream& stream) {
    Unk001e6d3c reader;
    if (!reader.FUN_001e6d3c(stream, 1, this, 0)) {
        return false;
    }
    return true;
}

rAI::~rAI() {
    clearTaskPerformanceInfoList();
}
