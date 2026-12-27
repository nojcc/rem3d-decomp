#ifndef ENGINE_C_AI_A_STAR_H
#define ENGINE_C_AI_A_STAR_H

#include "engine/cAIGraph.h"

// A path search over a graph.
class cAIAStar : public cAIGraph {
    MT_CLASS(cAIAStar)

    virtual ~cAIAStar();
    virtual void vf10(MtPropertyList* list);
    virtual void vf18();

    cAIAStar();

    f32 mSecurityCost;
    char unk80[0x84];
};

#endif
