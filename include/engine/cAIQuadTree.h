#ifndef ENGINE_C_AI_QUAD_TREE_H
#define ENGINE_C_AI_QUAD_TREE_H

#include "engine/cAITask.h"

class cAITreeBase : public cAITask {
    MT_CLASS(cAITreeBase)

    class Node : public MtObject {
        MT_CLASS(Node)

        static void operator delete[](void* p) {
            DTI.getAllocator()->free(p);
        }
        virtual ~Node();

        char unk04[8];
    };

    virtual ~cAITreeBase() {
        if (mpNodes) {
            delete[] mpNodes;
        }
    }

    u32 unk50;
    Node* mpNodes;
    char unk58[8];
};

class cAIQuadTree : public cAITreeBase {
    MT_CLASS(cAIQuadTree)

    virtual ~cAIQuadTree();

    char unk60[0x20];
    void* unk80;
    u32 unk84;
};

#endif
