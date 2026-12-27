#include <string.h>

#include "engine/MtObject.h"

u32 DAT_008b6554;
bool DAT_008b6550;

// The hash table of registrations, by the low byte of their ids.
extern MtDTI* DAT_008e527c[256];
extern MtDTI DAT_008e5258;          // the parent of registrations that name none
extern const u32 DAT_0081829c[256]; // CRC-32

u32 FUN_00478bfc(const char* str, u32 crc) {
    for (u32 i = 0; str[i] != '\0'; i++) {
        crc = DAT_0081829c[(crc & 0xff) ^ (u8)str[i]] ^ (crc >> 8);
    }
    return crc;
}

MtDTI* FUN_00478c4c(u32 id) {
    for (MtDTI* dti = DAT_008e527c[id & 0xff]; dti != 0; dti = dti->mpLink) {
        if ((dti->unk20 == 0 || dti->unk20 == DAT_008b6554) && dti->mID == id) {
            return dti;
        }
    }
    return 0;
}

void MtDTI::FUN_00478ca4() {
    if (DAT_008b6550) {
        return;
    }
    DAT_008b6550 = true;
    DAT_008e5258.FUN_00478d7c();
}

#ifdef NON_MATCHING
void MtDTI::FUN_00478d7c() {
    MtDTI* tail = 0;
    MtDTI* head = 0;
    while (mpChild != 0) {
        MtDTI* prev = 0;
        MtDTI* first = mpChild;
        MtDTI* last = 0;
        for (MtDTI* dti = mpChild; dti != 0; dti = dti->mpNext) {
            if (strcmp(first->getName(), dti->getName()) > 0) {
                prev = last;
                first = dti;
            }
            last = dti;
        }
        if (prev != 0) {
            prev->mpNext = first->mpNext;
        } else {
            mpChild = first->mpNext;
        }
        first->mpNext = 0;
        if (tail != 0) {
            tail->mpNext = first;
        }
        if (tail == 0) {
            head = first;
        }
        tail = first;
    }
    mpChild = head;
    for (MtDTI* dti = head; dti != 0; dti = dti->mpNext) {
        dti->FUN_00478d7c();
    }
}
#endif

MtDTI::MtDTI(const MtDTI& other)
    : mName(other.mName), mpNext(other.mpNext), mpChild(other.mpChild), mpParent(other.mpParent), mpLink(other.mpLink),
      mSize(other.mSize), mAllocator(other.mAllocator), mAttr(other.mAttr), mID(other.mID), unk20(other.unk20) {
}
