#ifndef ENGINE_C_AI_SV_PATH_FINDING_H
#define ENGINE_C_AI_SV_PATH_FINDING_H

#include "engine/cAIService.h"

// A service that finds paths.
class cAISvPathFinding : public cAIService {
    MT_CLASS(cAISvPathFinding)

    // A node of its search.
    class Node : public MtObject {
        MT_CLASS(Node)

        Node();
        virtual ~Node();
        void FUN_00258634(); // frees what the node holds

        u8 unk04;
        u8 unk05;
        u16 unk06; // probably the node's number
        char unk08[0x40];
    };

    char unk20[0x38];
};

#endif
