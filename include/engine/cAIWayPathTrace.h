#ifndef ENGINE_C_AI_WAY_PATH_TRACE_H
#define ENGINE_C_AI_WAY_PATH_TRACE_H

#include "engine/cAIPathTrace.h"

// A walk along a path over way points.
class cAIWayPathTrace : public cAIPathTrace {
    MT_CLASS(cAIWayPathTrace)

    virtual ~cAIWayPathTrace();
    virtual void vf18(cAITaskJobPrimList* list);

    // The jobs of the search.
    void FUN_0024a78c();
    void FUN_0024a1f8();

    char unk1D8[0x8];
};

#endif
