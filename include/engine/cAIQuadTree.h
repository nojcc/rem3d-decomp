#ifndef ENGINE_C_AI_QUAD_TREE_H
#define ENGINE_C_AI_QUAD_TREE_H

#include "engine/cAITask.h"

class cAITreeBase : public cAITask {
    MT_CLASS(cAITreeBase)

    class Node : public MtObject {
        MT_CLASS(Node)

        static void operator delete[](void* p) {
            DTI.getAllocator()->memFree(p);
        }
        virtual ~Node();

        Node() {
            unk08 = 0;
            unk04 = 0;
        }

        u32 unk04;
        u32 unk08;
    };

    virtual ~cAITreeBase() {
        if (mpNodes) {
            delete[] mpNodes;
        }
    }

    cAITreeBase() {
        unk50 = 0;
        unk58 = 0;
        unk51 = 0;
        mpNodes = 0;
        unk5C = 1;
    }

    u8 unk50;
    u8 unk51;
    Node* mpNodes;
    u32 unk58;
    u8 unk5C;
};

class cAIQuadTree : public cAITreeBase {
    MT_CLASS(cAIQuadTree)

    virtual ~cAIQuadTree();

    char unk60[0x20];
    void* unk80;
    u32 unk84;
};

#endif
