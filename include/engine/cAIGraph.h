#ifndef ENGINE_C_AI_GRAPH_H
#define ENGINE_C_AI_GRAPH_H

#include "engine/MtPropertyList.h"
#include "engine/cAITask.h"

// A task that works on a graph of nodes.
class cAIGraph : public cAITask {
    MT_CLASS(cAIGraph)

    // Frees memory with the graph's allocator. The name is ours.
    static void freeMemory(void* p) {
        if (p) {
            DTI.getAllocator()->free(p);
        }
    }

    class Node : public MtObject {
        MT_CLASS(Node)

        // A link to another node. The name is ours.
        struct Link {
            u32 unk00;
            u32 unk04;
            Link* unk08; // the next link

            // Takes the link out of its chain. The name is ours.
            void unlink() {
                unk08 = 0;
                unk00 = 0;
            }
        };

        virtual ~Node();
        virtual void vf10(MtPropertyList* list);

        Node() {
            unk04 = 0;
            unk08 = 0;
            mNumberOfLink = 0;
            unk0C = 0;
            mID = 0;
            unk13 = 0;
        }

        u32 unk04;
        u32 unk08;
        Link* unk0C; // the first link
        u16 mID;
        u8 mNumberOfLink;
        u8 unk13; // 1 if the node frees its links
    };

    class Area : public Node {
        MT_CLASS(Area)

        virtual ~Area();

        Area() {
            unk14 = 0;
            unk18 = 0;
            unk19 = 0;
        }

        void* unk14;
        u8 unk18;
        u8 unk19; // 1 if the area frees unk14
    };

    virtual ~cAIGraph();
    virtual void vf10(MtPropertyList* list);

    u8 unk50;
    u8 unk51;
    u32 unk54;
    u32 unk58;
    u32 unk5C;
    u16 unk60;
    u16 unk62;
    u16 unk64;
    u16 unk66;
    char unk68[4];
    u32 unk6C;
    u32 unk70;
    u32 unk74;
    u32 unk78;
};

#endif
