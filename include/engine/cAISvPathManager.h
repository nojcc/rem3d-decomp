#ifndef ENGINE_C_AI_SV_PATH_MANAGER_H
#define ENGINE_C_AI_SV_PATH_MANAGER_H

#include "engine/MtArray.h"
#include "engine/MtVector.h"
#include "engine/cAIGraph.h"
#include "engine/cAIService.h"

class uCoord;

// The service that keeps the meshes paths are searched over. Only what the walk to several goals reads is declared, and
// the names of the parts and members are ours.
class cAISvPathManager : public cAIService {
    MT_CLASS(cAISvPathManager)

    // One record of what the walk below goes over; only what it reads is declared.
    struct Record {
        u32 unk00;
        f32 unk04;
        char unk08[0x14];
    };
    struct Records {
        char unk00[5];
        u8 unk05; // how many in unk0C
        char unk06[6];
        const Record* unk0C;
    };

    // Probably what the manager holds for one of its services.
    class ServiceInfo : public MtObject {
        MT_CLASS(ServiceInfo)

        virtual ~ServiceInfo();
        virtual void vf10(MtPropertyList* list);
        // Gives the record with the number and goes on to the next one, while there is one.
        virtual bool vf18(const Records* records, u32& no, u32* unk00, f32* unk04, u32* unk);

        MtObject* mpPath; // its own, deleted with it
    };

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

        PartsInfo();
        virtual ~PartsInfo();
        virtual void vf10(MtPropertyList* list);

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
        uCoord* unk40; // probably what the part moves with
        char unk44[4];
        MtVector3 unk48; // probably where that was
        MtVector3 unk58; // probably how it was turned
        char unk68[8];
        bool unk70;
        char unk71[7];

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
