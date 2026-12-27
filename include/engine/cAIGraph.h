#ifndef ENGINE_C_AI_GRAPH_H
#define ENGINE_C_AI_GRAPH_H

#include "engine/MtPropertyList.h"
#include "engine/cAITask.h"

// A task that works on a graph of nodes.
class cAIGraph : public cAITask {
    MT_CLASS(cAIGraph)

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

    virtual ~cAIGraph();
    virtual void vf10(MtPropertyList* list);

    char unk50[0x2c];
};

#endif
