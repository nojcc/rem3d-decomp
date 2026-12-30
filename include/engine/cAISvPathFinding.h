#ifndef ENGINE_C_AI_SV_PATH_FINDING_H
#define ENGINE_C_AI_SV_PATH_FINDING_H

#include "engine/cAIService.h"

// A service that finds paths.
class cAISvPathFinding : public cAIService {
    MT_CLASS(cAISvPathFinding)

    // A node of its search.
    class Node : public MtObject {
        MT_CLASS(Node)

        char unk04[0x44];
    };

    char unk20[0x38];
};

#endif
