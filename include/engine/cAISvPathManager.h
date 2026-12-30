#ifndef ENGINE_C_AI_SV_PATH_MANAGER_H
#define ENGINE_C_AI_SV_PATH_MANAGER_H

#include "engine/MtArray.h"
#include "engine/MtVector.h"
#include "engine/cAIService.h"

// The service that keeps the meshes paths are searched over. Only what the walk to several goals reads is declared, and
// the names of the parts and members are ours.
class cAISvPathManager : public cAIService {
    MT_CLASS(cAISvPathManager)

    // Probably the record of one node in a part of a mesh.
    struct Entry {
        u32 unk00;
        u32* unk04; // as many as the node made from it has of its first kind
        u32 unk08;
        u16* unk0C;
        char unk10[8];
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
        char unk14[0xc];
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
