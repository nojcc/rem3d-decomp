#ifndef ENGINE_C_AI_TASK_H
#define ENGINE_C_AI_TASK_H

#include "engine/cAITaskJobPrimList.h"

namespace nAI {
class TaskPerformanceInfo;
}

// Work done as a list of jobs, spread over frames if it takes too long. Members that are properties have the property
// names; the other names are ours, or unk.
class cAITask : public cAIObject {
    MT_CLASS(cAITask)

    cAITask();
    virtual ~cAITask();
    virtual void vf10(MtPropertyList* list);
    virtual void vf18(cAITaskJobPrimList* list); // fills the job list; adds nothing here

    // Not written yet. The task is finished when this returns true.
    bool FUN_0064e2f8();
    // Runs the current job, and calls itself again until the task is done. What its argument is for is not known.
    void FUN_0064e740(u32 unk);
    void FUN_0064e7d4(); // finishes the task once it is done, and takes it off sAI's list
    void FUN_0064e8bc(); // goes on to the next job
    void FUN_0064e938(); // sets unk1C
    bool FUN_0064e944(); // starts the task; says whether it finished at once

    // Calls through a member pointer. The original loads the pointer from its table of constants and calls through
    // it (FUN_0064e740, sAI::vf1C) where a call of the named function would be direct. The names are ours.
    void call(void (cAITask::*func)()) {
        (this->*func)();
    }
    void call(void (cAITask::*func)(u32), u32 unk) {
        (this->*func)(unk);
    }
    static void run(cAITaskJobPrim* job) {
        if (job && job->mpOwner && job->mFunction) {
            (job->mpOwner->*job->mFunction)();
        }
    }
    void runJob() {
        run(mpCurrentJob);
    }
    void finish() {
        mTaskStatus = 3;
        if (mpOwner && mFinishFunction) {
            (mpOwner->*mFinishFunction)();
        }
    }

    u32 unk04; // the state a search is left in
    cAITaskJobPrimList mJobList;
    cAITaskJobPrim* mpCurrentJob;
    u32 mTaskStatus;
    bool unk1C; // set after the last job, or by FUN_0064e938
    bool mEnablePerformanceManage;
    u32 mOverloadManageType;
    f32 mPerformanceIndicator;
    f32 mTaskAllowTime;
    cAITask* mpPrev; // in the list of the tasks that run over frames
    cAITask* mpNext;
    bool unk34; // whether it is in that list
    u32 unk38;  // FUN_0064e7d4 calls FUN_0064e2f8 if 0, and waits for unk1C if 1
    MtObject* mpOwner;
    void (MtObject::*mFinishFunction)();
    s32 mLODLevel;
    nAI::TaskPerformanceInfo* mpPerformanceInfo;
};

#endif
