#include "engine/MtPropertyList.h"
#include "engine/cAISvPathManager.h"

cAISvPathManager::ServiceInfo::~ServiceInfo() {
    delete mpPath;
}

bool cAISvPathManager::ServiceInfo::vf18(const Records* records, u32& no, u32* unk00, f32* unk04, u32* unk) {
    if (records->unk05 > no) {
        *unk04 = records->unk0C[no].unk04;
        *unk = 0;
        *unk00 = records->unk0C[no].unk00;
        no++;
        return true;
    }
    return false;
}

#ifdef NON_MATCHING
// The constants it copies lie 16 bytes further on in the original, after some that the manager's functions use.
void cAISvPathManager::ServiceInfo::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mpPath", &mpPath));
}
#endif

#ifdef NON_MATCHING
// The same: its constants follow those of ServiceInfo::vf10.
void cAISvPathManager::PartsInfo::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "Parameter", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mKill", &mKill, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mMovement", &mMovement, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mMove", &mMove, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mServiceID", &mServiceID, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mMatrixID", &mMatrixID, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mNumberOfNode", &mNumberOfNode, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mNumberOfConnect", &mNumberOfConnect, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mAABB", &mAABB, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
}
#endif

cAISvPathManager::PartsInfo::PartsInfo() {
    unk70 = false;
    mMovement = false;
    mMove = true;
    mKill = false;
    mNumberOfNode = 0;
    unk10 = 0;
    unk40 = 0;
    unk18 = 0;
    mAABB = DAT_00916628;
    mNumberOfConnect = 0;
    unk14 = 0;
}

cAISvPathManager::PartsInfo::~PartsInfo() {
    for (u32 i = 0; i < mNumberOfNode; i++) {
        Entry& entry = unk10[i];
        if (entry.unk04) {
            cAISvPathManager::DTI.FUN_008048e0()->memFree(entry.unk04);
        }
        cAIGraph::freeMemory(entry.unk10);
        cAIGraph::freeMemory(entry.unk14);
        if (entry.unk0C) {
            for (u32 j = 0; j < entry.unk01; j++) {
                EntryLink& link = entry.unk0C[j];
                if (link.unk04) {
                    cAISvPathManager::DTI.FUN_008048e0()->memFree(link.unk04);
                }
            }
            cAISvPathManager::DTI.FUN_008048e0()->memFree(entry.unk0C);
        }
    }
    if (unk10) {
        cAISvPathManager::DTI.FUN_008048e0()->memFree(unk10);
    }
    if (unk14) {
        cAISvPathManager::DTI.FUN_008048e0()->memFree(unk14);
    }
    delete unk18;
}
