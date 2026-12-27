#include "engine/cAIUserProcessContainer.h"

cAIUserProcessContainer::cAIUserProcessContainer(const char* name)
    : mName(name), mpList(0), unk0C(0), unk10(0), unk14(0) {
}

MtObject* cAIUserProcessContainer::FUN_0031a160(u32 index) {
    Unk0031a160* entry = mpList;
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
    Unk0031a160* entry = mpList;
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

// 0031a210, vf10, is not written: this file's table of constants holds a null member pointer of another class of the
// file, cAIUserProcessCallback, whose factory does not match.

void cAIUserProcessContainer::FUN_0031a370() {
    Unk0031a160* entry = mpList;
    while (entry) {
        Unk0031a160* current = entry;
        entry = entry->mpNext;
        delete current;
    }
}

// 0031a3a4, which sets the name, is not written: it also takes a null pointer, which MtString's assignment does not.

MT_NEW_INSTANCE(cAIUserProcessContainer)
