#include "engine/cAITask.h"
#include "engine/MtPropertyList.h"
#include "engine/nAITaskPerformanceInfo.h"
#include "engine/sAI.h"

#include <float.h>

MT_NEW_INSTANCE(cAITask)

cAITask::cAITask() {
    mpPrev = 0;
    mpNext = 0;
    unk34 = false;
    unk38 = 0;
    mpCurrentJob = 0;
    mTaskStatus = 0;
    unk1C = false;
    mEnablePerformanceManage = false;
    mTaskAllowTime = FLT_MAX;
    mOverloadManageType = 0;
    mPerformanceIndicator = 1.0f;
    mpOwner = 0;
    mFinishFunction = 0;
    mLODLevel = -1;
    mpPerformanceInfo = 0;
}

cAITask::~cAITask() {
    sAI::getInstance()->FUN_00467f70(this);
}

void cAITask::vf10(MtPropertyList* list) {
    cAIObject::vf10(list);
    list->FUN_002234b8(MtProperty(this, "AI Task", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mTaskStatus", &mTaskStatus, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mEnablePerformanceManage", &mEnablePerformanceManage));
    list->FUN_002234b8(MtProperty(this, "mOverloadManageType", &mOverloadManageType));
    list->FUN_002234b8(MtProperty(this, "mPerformanceIndicator", &mPerformanceIndicator));
    list->FUN_002234b8(MtProperty(this, "mLODLevel", &mLODLevel));
    list->FUN_002234b8(MtProperty(this, "mTaskAllowTime", &mTaskAllowTime, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mpPerformanceInfo", reinterpret_cast<MtObject**>(&mpPerformanceInfo),
                                  MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
}

void cAITask::vf18(cAITaskJobPrimList*) {
}

void cAITask::FUN_0064e740(u32 unk) {
    runJob();
    if (!unk1C) {
        call(&cAITask::FUN_0064e740, unk);
    }
}

void cAITask::FUN_0064e7d4() {
    switch (unk38) {
        case 0:
            if (FUN_0064e2f8()) {
                finish();
                sAI::getInstance()->FUN_00467f70(this);
            }
            break;
        case 1:
            if (unk1C == true) {
                finish();
                sAI::getInstance()->FUN_00467f70(this);
            }
            break;
    }
}

void cAITask::FUN_0064e8bc() {
    mpCurrentJob = mpCurrentJob->mpNext;
    if (!mpCurrentJob) {
        unk1C = true;
    }
}

void cAITask::FUN_0064e938() {
    unk1C = true;
}

// 0064e944. Not matched: the registers of the constants 0 and 1 and of the type are exchanged, and two
// multiplications take their operands in the other order.
#ifdef NON_MATCHING
bool cAITask::FUN_0064e944() {
    mTaskStatus = 1;
    if (!mJobList.mpFirst) {
        vf18(&mJobList);
    }
    mpCurrentJob = mJobList.mpFirst;
    unk1C = false;
    bool done = false;
    mTaskStatus = 2;
    if (mLODLevel != -1) {
        nAI::TaskPerformanceInfo::LOD* lod = mpPerformanceInfo->FUN_004667ec(mLODLevel);
        if (lod) {
            mEnablePerformanceManage = lod->mEnablePerformanceManage;
            mOverloadManageType = lod->mOverloadManageType;
            mPerformanceIndicator = lod->mPerformanceIndicator;
        }
    }
    if (!mEnablePerformanceManage) {
        while (!unk1C) {
            runJob();
        }
        finish();
        done = true;
    } else {
        if (!mpPerformanceInfo) {
            mpPerformanceInfo = sAI::getInstance()->FUN_004680d0(getDTI());
        }
        f32 indicator = sAI::getInstance()->mPerformanceIndicator;
        indicator *= mpPerformanceInfo->mPerformanceIndicator;
        indicator *= mPerformanceIndicator;
        mTaskAllowTime = mpPerformanceInfo->mAllowTime * indicator;
        u32 type = mOverloadManageType;
        if (!type) {
            type = mpPerformanceInfo->mOverloadManageType;
        }
        if (!FUN_0064e2f8()) {
            switch (type) {
                case 1:
                    unk38 = 0;
                    sAI::getInstance()->FUN_00467e38(this);
                    break;
                case 2:
                    unk38 = 1;
                    sAI::getInstance()->FUN_00467e38(this);
                    call(&cAITask::FUN_0064e740, 0);
                    break;
                case 3: {
                    run(mJobList.find(1));
                    finish();
                    break;
                }
            }
        } else {
            finish();
            done = true;
        }
    }
    return done;
}
#endif

MT_NEW_INSTANCE(cAITaskJobPrim)
MT_NEW_INSTANCE(cAITaskJobPrimList)

MT_ALIGNED_NEW(cAITaskJobPrim)

cAITaskJobPrim::~cAITaskJobPrim() {
}

void cAITaskJobPrimList::FUN_00273e18(cAITaskJobPrim* job) {
    if (job && !job->mpNext) {
        if (!mpFirst) {
            mpFirst = job;
        } else {
            mpLast->mpNext = job;
        }
        job->mpNext = 0;
        mpLast = job;
    }
}
