#ifndef ENGINE_C_AI_WAY_GRAPH_TRACE_H
#define ENGINE_C_AI_WAY_GRAPH_TRACE_H

#include "engine/cAIPathTrace.h"

// A walk along a path over a way graph.
class cAIWayGraphTrace : public cAIPathTrace {
    MT_CLASS(cAIWayGraphTrace)

    virtual ~cAIWayGraphTrace();
    virtual void vf18(cAITaskJobPrimList* list);

    // The jobs of the search.
    void FUN_0025c2cc();
    void FUN_0025cb78();
    void FUN_0025c574();
    void FUN_0025c900();
    void FUN_0025b9e4();

    char unk1D8[0x48];
};

#endif
