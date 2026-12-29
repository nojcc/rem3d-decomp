#ifndef ENGINE_R_NAVIGATION_MESH_H
#define ENGINE_R_NAVIGATION_MESH_H

#include "engine/MtVector.h"
#include "engine/rAIPathBase.h"

// The names of the members that no property gives are ours.
class rNavigationMesh : public rAIPathBase {
    MT_CLASS(rNavigationMesh)

    class nodeData : public MtObject {
        MT_CLASS(nodeData)

        nodeData();
        virtual ~nodeData();
        virtual void vf10(MtPropertyList* list);

        u32 FUN_00250a60(u32 index);
        void FUN_00250a6c(u32 attribute, u32 index);
        u32 FUN_00250a80();
        void FUN_00250a88(u32 num);

        s32 mIndex;
        u32* mpAttribute;
        u32 mNumberOfAttribute;
        u8 unk10;
        MtVector3 unk18;
        f32 unk28;
        void* unk2C;
        u32 unk30;
        void* unk34;
        u32 unk38;
        void* unk3C;
        u32 unk40;
        u8 unk44; // set when the arrays belong to another
    };

    class nodeInfo : public MtObject {
        MT_CLASS(nodeInfo)

        virtual ~nodeInfo();
        virtual void vf10(MtPropertyList* list);

        u32 mNodeOffset;
        MtAABB mAABB;
    };

    // The three words the properties name mCoreHeader. The type's name is ours.
    struct CoreHeader {
        u32 magic;
        u32 version;
        u32 type;
    };

    virtual void vf10(MtPropertyList* list);

    MtObject* FUN_00250838(u32 index);
    void FUN_00250848(MtObject* node, u32 index);
    u32 FUN_00250444();
    void FUN_0025044c(u32 num);
    MtObject* FUN_0024f560(u32 index);
    void FUN_0024f570(MtObject* info, u32 index);
    u32 FUN_002504f8();
    void FUN_00250500(u32 num);

    CoreHeader mCoreHeader;
    char unk78[0x18];
    nodeData* mpNode;
    u32 mNumberOfNode;
    nodeInfo* mpNodeInfo;
    u32 mNumberOfNodeInfo;
    char unkA0[0x10];
};

#endif
