#include "engine/cPrimTexHandleManager.h"

#include "engine/MtPropertyList.h"

cPrimTexHandleManager::MyDTI cPrimTexHandleManager::DTI("cPrimTexHandleManager", dtiOf<cPrimObj>(),
                                                        sizeof(cPrimTexHandleManager));

MT_NEW_INSTANCE(cPrimTexHandleManager)
MT_ALIGNED_NEW(cPrimTexHandleManager)

cPrimTexHandleManager::cPrimTexHandleManager(u32 textureMax) : unk04(0), mTextureMax(textureMax), unk0C(0) {
    unk04 = static_cast<Entry*>(DTI.FUN_008048e0()->memAlloc(mTextureMax * sizeof(Entry), 16));
    if (unk04 == 0) {
        mTextureMax = 0;
        return;
    }
    Entry& first = unk04[0];
    first.unk0 = 0;
    first.unk4 = 0;
    unk0C = 1;
}

cPrimTexHandleManager::~cPrimTexHandleManager() {
    if (unk04) {
        DTI.FUN_008048e0()->memFree(unk04);
        unk04 = 0;
    }
}

void cPrimTexHandleManager::vf10(MtPropertyList* list) {
    list->FUN_002234b8(
        MtProperty(this, "mTextureMax", &mTextureMax, MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
}
