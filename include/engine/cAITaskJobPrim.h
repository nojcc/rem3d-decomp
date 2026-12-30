#ifndef ENGINE_C_AI_TASK_JOB_PRIM_H
#define ENGINE_C_AI_TASK_JOB_PRIM_H

#include "engine/cAIObject.h"

// A job: a function of an object, to be run from a list. The names of the members are ours.
class cAITaskJobPrim : public cAIObject {
    MT_CLASS(cAITaskJobPrim)

    virtual ~cAITaskJobPrim();

    explicit cAITaskJobPrim(MtObject* owner = 0, void (MtObject::*function)() = 0, u32 number = 0) {
        unk04 = 0;
        unk08 = number;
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
