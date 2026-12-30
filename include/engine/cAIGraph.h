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
            DTI.FUN_008048e0()->memFree(p);
        }
    }

    class Node : public MtObject {
        MT_CLASS(Node)

        // A link to another node. The name is ours.
        struct Link {
            Node* unk00; // the node it leads to
            f32 unk04;
            Link* unk08; // the next link
            u32 unk0C;
            u8 unk10;

            // Takes the link out of its chain. The name is ours.
            void unlink() {
                unk08 = 0;
                unk00 = 0;
            }
        };

        MT_ARRAY_DELETE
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

        cAIGraph* unk04; // probably the graph it belongs to
        MtObject* unk08; // the node's data, which the graph may own
        Link* unk0C;     // the first link
        u16 mID;
        u8 mNumberOfLink;
        u8 unk13; // 1 if the node frees its links
    };

    class Area : public Node {
        MT_CLASS(Area)

        MT_ARRAY_DELETE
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

    // The area at a place, or 0 past the last. The name is ours.
    Area* getArea(u32 no) const {
        return no < unk60 ? &unk70[no] : 0;
    }

    cAIGraph() {
        unk54 = 0;
        unk58 = 0;
        unk60 = 0;
        unk70 = 0;
        unk5C = 0;
        unk6C = 0;
        unk74 = 0;
        unk62 = 0;
        unk78 = 0;
        unk64 = 0;
        unk66 = 0;
        unk50 = 0;
        unk51 = 0;
    }

    u8 unk50;    // 1 if the graph deletes its nodes' data
    u8 unk51;    // the same for its areas
    Node* unk54; // the nodes
    u32 unk58;   // how many
    u32 unk5C;
    u16 unk60; // how many areas
    u16 unk62; // 0 if there is no unk74
    u16 unk64; // 0 if there is no unk78
    u16 unk66;
    char unk68[4];
    Node::Link* unk6C; // unk5C links
    Area* unk70;       // the areas
    Node::Link* unk74; // unk62 links
    Node::Link* unk78; // unk64 links
};

#endif
