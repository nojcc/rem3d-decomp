#include "engine/cAIUserProcessContainer.h"
#include "engine/MtPropertyList.h"
#include "engine/cAIUserProcess.h"
#include "engine/cAIUserProcessCallback.h"
#include "engine/cAIUserProcessReference.h"

cAIUserProcessContainer::cAIUserProcessContainer(const char* name)
    : mName(name), mpList(0), unk0C(0), unk10(0), unk14(0) {
}

MtObject* cAIUserProcessContainer::FUN_0031a160(u32 index) {
    cAIUserProcess* entry = mpList;
    for (u32 i = 0; i < index; i++) {
        if (!entry) {
            break;
        }
        entry = entry->mpNext;
    }
    return entry;
}

void cAIUserProcessContainer::FUN_0031a188(MtObject* entry, u32 index) {
}

u32 cAIUserProcessContainer::FUN_0031a18c() {
    cAIUserProcess* entry = mpList;
    u32 num = 0;
    for (; entry; entry = entry->mpNext) {
        num++;
    }
    return num;
}

// 0031a1b0, which probably finds the entry of a name, is not written: its comparison does not come out as the
// original's.

void cAIUserProcessContainer::FUN_0031a20c(u32 num) {
}

void cAIUserProcessContainer::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mName", &mName));
    list->FUN_002234b8(MtProperty(this, "ContainerList", MtProperty::TYPE_CLASS_REF,
                                  &cAIUserProcessContainer::FUN_0031a160, &cAIUserProcessContainer::FUN_0031a188,
                                  MtProperty::ATTR_ARRAY, &cAIUserProcessContainer::FUN_0031a18c,
                                  &cAIUserProcessContainer::FUN_0031a20c));
}

// 0031a3a4, which sets the name, is not written: it also takes a null pointer, which MtString's assignment does not.

void cAIUserProcessContainer::FUN_0031a370() {
    cAIUserProcess* entry = mpList;
    while (entry) {
        cAIUserProcess* current = entry;
        entry = entry->mpNext;
        delete current;
    }
}

// 00225e8c. The original takes the string from the constants after this file's table, not from the function's pool.
#ifdef NON_MATCHING
void cAIUserProcess::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mName", &mName));
}
#endif

bool cAIUserProcess::FUN_00225f40(MtObject* object, MtObject* parameter, cAIFSM::Core* core) {
    if (!vf1C(object, parameter, core)) {
        return false;
    }
    return vf18(object, parameter, core);
}

bool cAIUserProcess::vf1C(MtObject* object, MtObject* parameter, cAIFSM::Core* core) {
    if (!object && unk08) {
        return false;
    }
    if (!parameter ? unk0C : !unk0C) {
        return false;
    }
    return true;
}

bool cAIUserProcess::vf18(MtObject* object, MtObject* parameter, cAIFSM::Core* core) {
    return false;
}

void cAIUserProcessCallback::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mName", &mName));
}

bool cAIUserProcessCallback::vf18(MtObject* object, MtObject* parameter, cAIFSM::Core* core) {
    if (mpFunction) {
        return (object->*mpFunction)(parameter, core);
    }
    return false;
}

// 00315f18. The original also checks the name for null, which MtString's assignment does not.
#ifdef NON_MATCHING
cAIUserProcessCallback::cAIUserProcessCallback(const char* name, const MtDTI* value08, Function function, u32 value0C) {
    mpFunction = function;
    mName = name;
    unk0C = value0C;
    unk08 = value08;
}
#endif

MT_NEW_INSTANCE(cAIUserProcess)

// 006d5008. One instruction long: the original stores the function with one strd. It is also what puts this file's
// null member pointer in its table of constants.
#ifdef NON_MATCHING
MT_NEW_INSTANCE(cAIUserProcessCallback)
#endif

MT_NEW_INSTANCE(cAIUserProcessReference)
MT_NEW_INSTANCE(cAIUserProcessContainer)
