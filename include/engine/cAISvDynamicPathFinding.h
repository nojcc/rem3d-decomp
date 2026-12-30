#ifndef ENGINE_C_AI_SV_DYNAMIC_PATH_FINDING_H
#define ENGINE_C_AI_SV_DYNAMIC_PATH_FINDING_H

#include "engine/cAIService.h"

class cAIPathTrace;

// A service that finds paths again as the way changes.
class cAISvDynamicPathFinding : public cAIService {
    MT_CLASS(cAISvDynamicPathFinding)

    cAISvDynamicPathFinding();

    void FUN_00319ee8(cAIPathTrace* trace); // takes on a path to keep up to date

    char unk20[0x110];
};

#endif
