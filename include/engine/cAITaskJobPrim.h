#ifndef ENGINE_C_AI_TASK_JOB_PRIM_H
#define ENGINE_C_AI_TASK_JOB_PRIM_H

#include "engine/cAIObject.h"

// A job: a function of an object, to be run from a list.
class cAITaskJobPrim : public cAIObject {
    MT_CLASS(cAITaskJobPrim)

    virtual ~cAITaskJobPrim();

    cAITaskJobPrim(MtObject* owner, void (MtObject::*function)()) {
        unk04 = 0;
        unk08 = 0;
        mpOwner = owner;
        mFunction = function;
        mpNext = 0;
    }

    u32 unk04;
    u32 unk08;
    MtObject* mpOwner;
    void (MtObject::*mFunction)();
    cAITaskJobPrim* mpNext; // in the list
};

#endif
