#include "engine/cAIPacket.h"
#include "engine/Unk00273e18.h"
#include "engine/cAIAStar.h"
#include "engine/cAIGraph.h"
#include "engine/cAIQuadTree.h"

// cAIGraph's own factory is left out: with this name for the factory's class it does not fit the link order.
MT_NEW_INSTANCE(cAIAStar)
MT_NEW_INSTANCE(cAIGraph::Node)
MT_NEW_INSTANCE(cAIGraph::Area)
MT_NEW_INSTANCE(cAITreeBase::Node)
MT_NEW_INSTANCE(cAIPacketList)
MT_NEW_INSTANCE(cAIPacketQueue)

cAIQuadTree::~cAIQuadTree() {
    if (unk80) {
        DTI.getAllocator()->free(unk80);
        unk80 = 0;
    }
}

cAIPacket::~cAIPacket() {
}

#ifdef NON_MATCHING
// The file's table of constants is not the original's until the other classes of its source file
// are here: cAIPacketList, cAIPacketQueue, cAIGraph, cAIAStar, cAITreeBase and cAIQuadTree. The
// original also calls FUN_002234b8, which is inlined while the file has so few calls of it.
void cAIPacket::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mName", &mName));
    list->FUN_002234b8(mParam);
    list->FUN_002234b8(MtProperty(this, "mpNextPacket", &mpNextPacket, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "mpPrevPacket", &mpPrevPacket, MtProperty::ATTR_GROUP));
}
#endif

cAIPacketList::~cAIPacketList() {
}

#ifdef NON_MATCHING
void cAIPacketList::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mNumberOfPacket", &mNumberOfPacket));
    list->FUN_002234b8(MtProperty(this, "mpList", mpList, MtProperty::ATTR_ARRAY, 32));
}
#endif

cAIPacketQueue::~cAIPacketQueue() {
    cAIPacket* next = unk4;
    while (next) {
        cAIPacket* packet = next;
        next = static_cast<cAIPacket*>(packet->mpNextPacket);
        if (unkC) {
            delete packet;
        } else {
            packet->unlink();
        }
    }
    unk4 = 0;
    unk8 = 0;
}

cAIGraph::~cAIGraph() {
    if (unk54) {
        if (unk50 == 1) {
            for (u32 i = 0; i < unk58; i++) {
                delete unk54[i].unk08;
            }
        }
        delete[] unk54;
    }
    if (unk70) {
        if (unk51 == 1) {
            for (u32 i = 0; i < unk60; i++) {
                delete unk70[i].unk08;
            }
        }
        delete[] unk70;
    }
    freeMemory(unk6C);
    if (unk62) {
        freeMemory(unk74);
    }
    if (unk64) {
        freeMemory(unk78);
    }
}

// The file's table of constants starts with what these two read, so they come before its other users.
cAIAStar::cAIAStar() {
    unk80 = 0;
    unk84 = 0;
    unk88.mpObject = 0;
    unk94.mpObject = 0;
    unkA0.mpObject = 0;
    unkC0 = 0;
    unk88.mFunction = 0;
    unk94.mFunction = 0;
    unkA0.mFunction = 0;
    unkB8 = 0;
    mSecurityCost = 200.0f;
    unkE4 = 0;
    unkE8 = 0;
    unkEC = 0;
}

void cAIAStar::vf18(Unk00273e18* list) {
    list->FUN_00273e18(new (16) cAITaskJobPrim(this, static_cast<void (MtObject::*)()>(&cAIAStar::FUN_0066fe40)));
}

cAIAStar::~cAIAStar() {
    if (unk80) {
        delete[] unk80;
    }
    if (unkE4) {
        DTI.getAllocator()->free(unkE4);
        unkE4 = 0;
    }
    if (unkE8) {
        DTI.getAllocator()->free(unkE8);
    }
}

cAIGraph::Node::~Node() {
    if (unk13 == 1) {
        while (unk0C) {
            Link* link = unk0C;
            unk0C = link->unk08;
            link->unlink();
            cAIGraph::DTI.getAllocator()->free(link);
        }
    }
}

cAIGraph::Area::~Area() {
    if (unk19 == 1) {
        freeMemory(unk14);
    }
}

#ifdef NON_MATCHING
void cAIGraph::Node::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mID", &mID, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mNumberOfLink", &mNumberOfLink, MtProperty::ATTR_READ_ONLY));
}
#endif

#ifdef NON_MATCHING
void cAIAStar::vf10(MtPropertyList* list) {
    cAITask::vf10(list);
    list->FUN_002234b8(MtProperty(this, "mSecurityCost", &mSecurityCost));
}
#endif
