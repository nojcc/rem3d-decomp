#ifndef ENGINE_C_AI_NAV_MULTI_PATH_TRACE_H
#define ENGINE_C_AI_NAV_MULTI_PATH_TRACE_H

#include "engine/cAINavPathTrace.h"

// A walk over a navigation mesh with more than one goal.
class cAINavMultiPathTrace : public cAINavPathTrace {
    MT_CLASS(cAINavMultiPathTrace)

    virtual ~cAINavMultiPathTrace();
    virtual void vf18(cAITaskJobPrimList* list);

    // The jobs of the search.
    void FUN_002fe41c();
    void FUN_002fe238();

    char unk200[0x90];
};

#endif
