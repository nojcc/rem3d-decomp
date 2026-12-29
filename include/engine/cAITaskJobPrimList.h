#ifndef ENGINE_C_AI_TASK_JOB_PRIM_LIST_H
#define ENGINE_C_AI_TASK_JOB_PRIM_LIST_H

#include "engine/cAITaskJobPrim.h"

// A list of jobs, chained through the jobs. It owns them. The names of the members are ours.
class cAITaskJobPrimList : public cAIObject {
    MT_CLASS(cAITaskJobPrimList)

    virtual ~cAITaskJobPrimList() {
        clear();
    }

    cAITaskJobPrimList() : mpFirst(0), mpLast(0) {
    }

    // Deletes the jobs. The name is ours.
    void clear() {
        for (cAITaskJobPrim* job = mpFirst; job;) {
            cAITaskJobPrim* current = job;
            job = job->mpNext;
            delete current;
        }
        mpFirst = 0;
    }
    // The first job whose unk04 is value, or null. The name is ours.
    cAITaskJobPrim* find(u32 value) {
        for (cAITaskJobPrim* job = mpFirst; job; job = job->mpNext) {
            if (job->unk04 == value) {
                return job;
            }
        }
        return 0;
    }
    // Adds a job at the end, unless the job has a next job.
    void FUN_00273e18(cAITaskJobPrim* job);

    cAITaskJobPrim* mpFirst;
    cAITaskJobPrim* mpLast;
};

#endif
