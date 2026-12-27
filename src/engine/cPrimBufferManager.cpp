#include "engine/cPrimBufferManager.h"

cPrimBufferManager::MyDTI cPrimBufferManager::DTI("cPrimBufferManager", dtiOf<cPrimObj>(), sizeof(cPrimBufferManager));

MT_NEW_INSTANCE(cPrimBufferManager)
MT_ALIGNED_NEW(cPrimBufferManager)

cPrimBufferManager::cPrimBufferManager(u32 size0, u32 size1)
    : unk04(0), unk08(0), unk0C(size0), unk10(size1), unk14(0), unk18(0), unk1C(0), unk20(0), unk24(0), unk28(0),
      unk2C(0), unk30(0) {
}

void cPrimBufferManager::vf10(MtPropertyList* list) {
}
