#include "engine/MtPropertyList.h"
#include "engine/cAISvDynamicPathFinding.h"
#include "engine/cAISvPathFinding.h"
#include "engine/sAI.h"

MtObject* cAISvPathFinding::MyDTI::newInstance() const {
    return 0;
}

bool cAISvPathFinding::vf30() {
    return false;
}

void cAISvPathFinding::FUN_002582b4(u32 num) {
    if (unk20) {
        delete[] unk20;
        unk20 = 0;
    }
    if (num) {
        unk20 = new Node[num];
    }
}

#ifdef NON_MATCHING
// The original holds the count of the matrices kept and the index of the loop over the old ones in each other's
// registers.
void cAISvPathFinding::FUN_00258368(u32 no) {
    if (unk40) {
        u32 num = unk40 - 1;
        MtMatrix* matrices = static_cast<MtMatrix*>(DTI.FUN_008048e0()->memAlloc(num * sizeof(MtMatrix), 16));
        for (u32 i = 0; i < num; i++) {
            matrices[i] = DAT_008edb80;
        }
        u32 count = 0;
        for (u32 j = 0; j < unk40; j++) {
            if (j != no) {
                matrices[count] = unk44[j];
                ++count;
            }
        }
        if (unk44) {
            DTI.FUN_008048e0()->memFree(unk44);
        }
        unk44 = matrices;
        unk40 = count;
    }
}
#endif

#ifdef NON_MATCHING
// The instructions are the original's, but its empty getter and setter constants lie 24 bytes further on, after
// constants that are not of the functions here.
void cAISvPathFinding::vf10(MtPropertyList* list) {
    cAIService::vf10(list);
    list->FUN_002234b8(MtProperty(this, "mpGraph", reinterpret_cast<MtObject**>(&mpGraph), MtProperty::ATTR_GROUP));
}
#endif

void cAISvPathFinding::Node::FUN_00258634() {
    freeFirst(DTI);
    freeLinks(DTI);
    if (unk20) {
        delete unk20;
        unk20 = 0;
    }
}

cAISvPathFinding::Node::Node() {
    unk06 = 0;
    unk08 = 0;
    unk0C = 0;
    unk04 = 0;
    unk05 = 0;
    unk10 = DAT_008edab0;
    unk20 = 0;
    unk24 = 0;
    unk30 = DAT_008edab0;
    unk28 = 0.0f;
    unk40 = 0;
    unk44 = 0;
}

cAISvPathFinding::Node::~Node() {
    if (unk20) {
        delete unk20;
    }
}

void cAISvPathFinding::vf18() {
}

bool cAISvPathFinding::vf28(const Node* node, u32& no, u32* unk00, f32* unk04) {
    if (node->unk05 > no) {
        *unk04 = node->unk0C[no].unk04;
        *unk00 = node->unk0C[no].unk00;
        no++;
        return true;
    }
    return false;
}

MtMatrix cAISvPathFinding::FUN_00258888(u32 no) {
    return unk40 > no ? unk44[no] : DAT_008edb80;
}

MtMatrix cAISvPathFinding::FUN_00258928() {
    return unk40 ? unk44[0] : DAT_008edb80;
}

cAISvPathFinding::cAISvPathFinding() {
    mpGraph = 0;
    unk20 = 0;
    unk24 = 0;
    unk28 = 0;
    unk2C = 0;
    unk3C = 0;
    unk40 = 0;
    unk44 = 0;
    unk3E = 0;
    if (!sAI::getInstance()->FUN_00467908(&cAISvDynamicPathFinding::DTI, 0)) {
        sAI::getInstance()->FUN_00467524(new (16) cAISvDynamicPathFinding, "DynamicPathFinding");
    }
    unk48 = 0;
    unk4C = 0;
    unk38 = 0;
}

cAISvPathFinding::~cAISvPathFinding() {
    if (mpGraph) {
        delete mpGraph;
        mpGraph = 0;
    }
    if (unk20) {
        delete[] unk20;
    }
    if (unk24) {
        DTI.FUN_008048e0()->memFree(unk24);
    }
    if (unk28) {
        DTI.FUN_008048e0()->memFree(unk28);
    }
    if (unk2C) {
        DTI.FUN_008048e0()->memFree(unk2C);
    }
    if (unk44) {
        DTI.FUN_008048e0()->memFree(unk44);
    }
    delete unk34;
    if (unk38) {
        DTI.FUN_008048e0()->memFree(unk38);
    }
}
