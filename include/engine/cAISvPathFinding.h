#ifndef ENGINE_C_AI_SV_PATH_FINDING_H
#define ENGINE_C_AI_SV_PATH_FINDING_H

#include "engine/MtMatrix.h"
#include "engine/cAIGraph.h"
#include "engine/cAIService.h"

// A service that finds paths.
class cAISvPathFinding : public cAIService {
    MT_CLASS(cAISvPathFinding)

    // A node of its search.
    class Node : public MtObject {
        MT_CLASS(Node)
        MT_ARRAY_NEW
        MT_ARRAY_DELETE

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
        // The class that frees is given: the node's own function for both names the node's, the others the service's.
        void freeFirst(const MtDTI& dti) {
            if (unk08) {
                dti.FUN_008048e0()->memFree(unk08);
                unk08 = 0;
            }
        }
        void freeLinks(const MtDTI& dti) {
            if (unk0C) {
                for (u32 i = 0; i < unk05; i++) {
                    if (unk0C[i].unk0C) {
                        dti.FUN_008048e0()->memFree(unk0C[i].unk0C);
                        unk0C[i].unk0C = 0;
                    }
                }
                dti.FUN_008048e0()->memFree(unk0C);
                unk0C = 0;
            }
        }
        void reshapeFirst(const Node* other) {
            if (other->unk04 != unk04) {
                freeFirst(cAISvPathFinding::DTI);
                unk04 = other->unk04;
                if (unk04) {
                    unk08 = static_cast<u32*>(cAISvPathFinding::DTI.FUN_008048e0()->memAlloc(unk04 * sizeof(u32), 16));
                }
            }
        }
        void reshapeLinks(const Node* other) {
            if (other->unk05 != unk05) {
                freeLinks(cAISvPathFinding::DTI);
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
        MtObject* unk20; // its own, deleted with it
        u8 unk24;
        f32 unk28;
        MtVector3 unk30;
        u32 unk40;
        u32 unk44;
    };

    cAISvPathFinding();
    virtual ~cAISvPathFinding();
    virtual void vf10(MtPropertyList* list);
    virtual void vf18();
    // Gives the link of the node with the number and goes on to the next one, while there is one.
    virtual bool vf28(const Node* node, u32& no, u32* unk00, f32* unk04);
    virtual void vf2C(); // arguments not known
    virtual bool vf30();
    // The original has zero in the slots of these five; nothing is known of them.
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();

    void FUN_002582b4(u32 num);    // makes that many nodes anew
    void FUN_00258368(u32 no);     // takes out the matrix with that number
    MtMatrix FUN_00258888(u32 no); // the matrix with that number, or the unit matrix
    MtMatrix FUN_00258928();       // the first matrix, or the unit matrix

    Node* unk20;
    u32* unk24; // what these three hold is not known
    u32* unk28;
    u32* unk2C;
    cAIGraph* mpGraph; // the graph searched, deleted with the service
    MtObject* unk34;   // its own, deleted with it
    u32* unk38;        // not known either
    u8 unk3C;
    u16 unk3E;
    u16 unk40; // how many in unk44
    u16 unk42;
    MtMatrix* unk44;
    u32 unk48;
    u32 unk4C;
    char unk50[8];
};

#endif
