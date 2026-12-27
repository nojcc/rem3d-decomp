#include "engine/cAIFSMData.h"
#include "engine/MtNew.h"
#include "engine/MtPropertyList.h"

#include <string.h>

// 0012e358 is not written: it only branches to FUN_0012e35c, which follows it, and written here it gets that
// function inlined instead.

bool cAIFSMData::FUN_0012e35c(u32 num) {
    Unk00722300 tag;
    clearCores();
    mpCore = new (tag) Core*[num];
    if (!mpCore) {
        return false;
    }
    unk44 = num;
    memset(mpCore, 0, num * sizeof(Core*));
    return true;
}

// 0012e3f0. The original's file holds more property lists: its constants lie 0x40 further into the table, and there
// the list's add is called where here it is inlined.
#ifdef NON_MATCHING
void cAIFSMData::vf10(MtPropertyList* list) {
    cAIObject::vf10(list);
    list->FUN_002234b8(MtProperty(this, "mIFree", mIFree, MtProperty::ATTR_ARRAY, 8));
    list->FUN_002234b8(MtProperty(this, "mFFree", mFFree, MtProperty::ATTR_ARRAY, 8));
    list->FUN_002234b8(MtProperty(this, "mpCore", MtProperty::TYPE_CLASS_REF, &cAIFSMData::FUN_006b5f34,
                                  &cAIFSMData::FUN_0012e9a0, 0, &cAIFSMData::FUN_006b5d8c, &cAIFSMData::FUN_0012e358));
}
#endif

cAIFSMData::~cAIFSMData() {
    clearCores();
    if (unk50) {
        DTI.getAllocator()->memFree(unk50);
    }
    unk4C = 0;
    unk50 = 0;
}

void cAIFSMData::FUN_0012e9a0(MtObject* core, u32 index) {
    if (mpCore && index < unk44) {
        mpCore[index] = static_cast<Core*>(core);
    }
}

u32 cAIFSMData::FUN_006b5d8c() const {
    return unk44;
}

MtObject* cAIFSMData::FUN_006b5f34(u32 index) const {
    return (mpCore && index < unk44) ? mpCore[index] : 0;
}

MT_NEW_INSTANCE(cAIFSMData)
