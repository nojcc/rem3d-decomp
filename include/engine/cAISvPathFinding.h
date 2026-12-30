#ifndef ENGINE_C_AI_SV_PATH_FINDING_H
#define ENGINE_C_AI_SV_PATH_FINDING_H

#include "engine/cAIGraph.h"
#include "engine/cAIService.h"

// A service that finds paths.
class cAISvPathFinding : public cAIService {
    MT_CLASS(cAISvPathFinding)

    // A node of its search.
    class Node : public MtObject {
        MT_CLASS(Node)

        // One of the node's second list. The names are ours.
        struct Link {
            u32 unk00;
            f32 unk04;
            u32 unk08;
            u32* unk0C; // as many as unk10
            u32 unk10;
            f32 unk14; // probably the widest that may take the link
            f32 unk18; // probably the tallest
        };

        Node();
        virtual ~Node();
        void FUN_00258634(); // frees what the node holds

        u32 getLinkSize(u32 i) const { // how many in the list of one link; the name is ours
            return unk0C[i].unk10;
        }

        // The names of these four are ours. The first two each free one of the lists. The other two give a list the
        // size of the same list of another node, and keep it where it has that size already.
        void freeFirst() {
            if (unk08) {
                cAISvPathFinding::DTI.FUN_008048e0()->memFree(unk08);
                unk08 = 0;
            }
        }
        void freeLinks() {
            if (unk0C) {
                for (u32 i = 0; i < unk05; i++) {
                    if (unk0C[i].unk0C) {
                        cAISvPathFinding::DTI.FUN_008048e0()->memFree(unk0C[i].unk0C);
                        unk0C[i].unk0C = 0;
                    }
                }
                cAISvPathFinding::DTI.FUN_008048e0()->memFree(unk0C);
                unk0C = 0;
            }
        }
        void reshapeFirst(const Node* other) {
            if (other->unk04 != unk04) {
                freeFirst();
                unk04 = other->unk04;
                if (unk04) {
                    unk08 = static_cast<u32*>(cAISvPathFinding::DTI.FUN_008048e0()->memAlloc(unk04 * sizeof(u32), 16));
                }
            }
        }
        void reshapeLinks(const Node* other) {
            if (other->unk05 != unk05) {
                freeLinks();
                unk05 = other->unk05;
                if (unk05) {
                    unk0C =
                        static_cast<Link*>(cAISvPathFinding::DTI.FUN_008048e0()->memAlloc(unk05 * sizeof(Link), 16));
                    for (u32 i = 0; i < unk05; i++) {
                        unk0C[i].unk10 = other->getLinkSize(i);
                        if (unk0C[i].unk10) {
                            unk0C[i].unk0C = static_cast<u32*>(
                                cAISvPathFinding::DTI.FUN_008048e0()->memAlloc(unk0C[i].unk10 * sizeof(u32), 16));
                        }
                    }
                }
            } else {
                for (u32 i = 0; i < other->unk05; i++) {
                    if (other->getLinkSize(i) != getLinkSize(i)) {
                        if (unk0C[i].unk0C) {
                            cAISvPathFinding::DTI.FUN_008048e0()->memFree(unk0C[i].unk0C);
                            unk0C[i].unk0C = 0;
                        }
                        unk0C[i].unk10 = other->getLinkSize(i);
                        if (unk0C[i].unk10) {
                            unk0C[i].unk0C = static_cast<u32*>(
                                cAISvPathFinding::DTI.FUN_008048e0()->memAlloc(unk0C[i].unk10 * sizeof(u32), 16));
                        }
                    }
                }
            }
        }

        u8 unk04;  // how many in unk08
        u8 unk05;  // how many links
        u16 unk06; // probably the node's number
        u32* unk08;
        Link* unk0C;
        MtVector3 unk10; // probably the position
        char unk20[0x28];
    };

    char unk20[0x10];
    cAIGraph* unk30; // the graph searched
    char unk34[0x24];
};

#endif
