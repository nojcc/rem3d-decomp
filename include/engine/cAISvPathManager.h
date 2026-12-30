#ifndef ENGINE_C_AI_SV_PATH_MANAGER_H
#define ENGINE_C_AI_SV_PATH_MANAGER_H

#include "engine/MtArray.h"
#include "engine/MtVector.h"
#include "engine/cAIGraph.h"
#include "engine/cAIService.h"

// The service that keeps the meshes paths are searched over. Only what the walk to several goals reads is declared, and
// the names of the parts and members are ours.
class cAISvPathManager : public cAIService {
    MT_CLASS(cAISvPathManager)

    // What a node's record holds for each of its links.
    struct EntryLink {
        u16 unk00;
        u16 unk02; // how many in unk04
        u32* unk04;
    };

    // Probably the record of one node in a part of a mesh.
    struct Entry {
        u8 unk00;
        u8 unk01; // how many in unk0C
        u16 unk02;
        u32* unk04; // as many as the node made from it has in its first list
        u32 unk08;
        EntryLink* unk0C;            // as many as that node has links
        cAIGraph::Node::Link* unk10; // probably links that join the node to nodes of other parts
        cAIGraph::Node::Link* unk14;
    };

    // One part of the mesh. The members that are declared as properties have the engine's names.
    class PartsInfo : public MtObject {
        MT_CLASS(PartsInfo)

        bool mKill;
        bool mMovement;
        bool mMove;
        u8 mServiceID;
        u16 mNumberOfNode; // the length of unk10
        u16 mNumberOfConnect;
        u32 mMatrixID;
        Entry* unk10;
        u32* unk14;      // probably the numbers of the nodes that are joined, as many as mNumberOfConnect
        cAIGraph* unk18; // the part's own, deleted with it
        char unk1C[4];
        MtAABB mAABB;
        char unk40[0x38];

        const Entry* getEntry(u32 no) const {
            return no < mNumberOfNode ? &unk10[no] : 0;
        }
    };

    const PartsInfo* getPart(u32 no) const {
        return no < unk2C.mLength ? static_cast<const PartsInfo*>(unk2C.mpArray[no]) : 0;
    }

    u32 unk20;
    char unk24[8];
    MtArray unk2C; // the parts
    char unk40[0x98];
};

#endif
