#ifndef ENGINE_S_COLLISION_H
#define ENGINE_S_COLLISION_H

#include "engine/MtMatrix.h"
#include "engine/MtVector.h"
#include "engine/cSystem.h"

// Collision between the objects of the game. Only the classes that others keep are declared.
class sCollision : public cSystem {
    MT_CLASS(sCollision)

    class SbcInfoBase : public MtObject {
        MT_CLASS(SbcInfoBase)

        u32 unk04;
        char unk08[0x10];
        u32 unk18;
        u32 unk1C;
        char unk20[0x12];
        bool unk32;
    };

    class SbcInfo : public SbcInfoBase {
        MT_CLASS(SbcInfo)

        u32 unk34;
        char unk38[0x8];
        u32 unk40;
        char unk44[0x4];
        bool unk48;
        bool unk49;
        const MtMatrix* unk4C[4];
    };

    // What a test against a triangle mesh found.
    class TriangleInfo : public SbcInfo {
        MT_CLASS(TriangleInfo)

        TriangleInfo();
        virtual ~TriangleInfo();

        char unk5C[0x14];
        MtVector3 unk70;
        MtVector3 unk80;
        char unk90[0x8];
    };

    char unk14[0x502c]; // members not known yet
};

#endif
