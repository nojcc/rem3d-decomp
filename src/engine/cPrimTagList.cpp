#include "engine/cPrimTagList.h"

#include "engine/MtPropertyList.h"

cPrimTagList::MyDTI cPrimTagList::DTI("cPrimTagList", dtiOf<cPrimObj>(), sizeof(cPrimTagList));

MT_NEW_INSTANCE(cPrimTagList)
MT_ALIGNED_NEW(cPrimTagList)

void cPrimTagList::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mTagSize", &mTagSize, MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
}

cPrimTagList::Result cPrimTagList::FUN_001f0438() {
    if (unk64 == 0) {
        return RESULT_EMPTY;
    }
    const Mark& mark = unk04[--unk64];
    unk74 = mark.unk0;
    unk78 = mark.unk4;
    unk80 -= mark.unk8;
    return RESULT_OK;
}

cPrimTagList::Result cPrimTagList::FUN_001f0480() {
    if (unk64 < 6) {
        Mark& mark = unk04[unk64];
        mark.unk0 = unk74;
        mark.unk4 = unk78;
        mark.unk8 = 0;
        mark.unkC = false;
        unk64++;
        return RESULT_OK;
    }
    return RESULT_FULL;
}

void cPrimTagList::FUN_001f05a0() {
    unk80 = 0;
    unk74 = unk68;
    unk78 = unk6C;
    unk64 = 0;
    FUN_001f0480();
}

cPrimTagList::cPrimTagList() : unk64(0), unk68(0), unk6C(0), unk70(0), unk74(0), unk78(0), mTagSize(0), unk80(0) {
}
