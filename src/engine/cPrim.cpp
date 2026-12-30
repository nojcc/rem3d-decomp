#include "engine/cPrim.h"

cPrim::MyDTI cPrim::DTI("cPrim", dtiOf<cPrimObj>(), sizeof(cPrim));

MT_NEW_INSTANCE(cPrim)
MT_ALIGNED_NEW(cPrim)

void cPrim::vf10(MtPropertyList* list) {
    mpTagList->vf10(list);
    mpBuffer->vf10(list);
}

#ifdef NON_MATCHING
// Only the order of the six stores from 0x1e8 to 0x204 differs.
cPrim::cPrim()
    : mpTagList(0), mpBuffer(0), unk3C(0), unk50(0), unk5C(0), unk60(0), unk64(-1), unk68(0), unk6C(0), unk70(0),
      unk90(0), unk94(false), unk228(false) {
    mpBuffer = new (16) cPrimBuffer;
    mpTagList = new (16) cPrimTagList;
    FUN_0049236c();
    memset(&unk54, 0, sizeof(unk54));
}
#endif

cPrim::~cPrim() {
    if (mpBuffer) {
        delete mpBuffer;
        mpBuffer = 0;
    }
    if (mpTagList) {
        delete mpTagList;
        mpTagList = 0;
    }
}

cPrimTagList::Result cPrim::FUN_004922d4() {
    if (unk3C == 0) {
        return cPrimTagList::RESULT_EMPTY;
    }
    mpTagList->FUN_001f0438();
    unk3C--;
    return cPrimTagList::RESULT_OK;
}

cPrimTagList::Result cPrim::FUN_00492314() {
    if (unk3C < 6) {
        Saved& saved = unk0C[unk3C];
        mpTagList->FUN_001f0480();
        saved.unk0 = 0;
        saved.unk4 = 0;
        unk3C++;
        return cPrimTagList::RESULT_OK;
    }
    return cPrimTagList::RESULT_FULL;
}

void cPrim::FUN_0049236c() {
    mpBuffer->FUN_001ca380();
    memset(&unk74, 0, sizeof(unk74));
    unk94 = false;
    unk90 = 0;
    unk208.clear();
    unk68 = 0;
    memset(&unk54, 0, sizeof(unk54));
    unk3C = 0;
}

void cPrim::FUN_004923d4(cDraw* context) {
    unk0C[unk3C].unk4 = context;
    unk50 = 0;
    const MtMatrix* view = context->FUN_00489930();
    unk40 = MtVector4(-view->v[0][2], -view->v[1][2], -view->v[2][2], -view->v[3][2]);
    unk98 = *view;
}

#ifdef NON_MATCHING
// Sorts the tags added since the last saved position, the larger key first, by merging runs of doubling length
// through work. The original keeps twice the width in two words of the stack and the next run's start in a third, so
// its frame is 8 bytes larger and the registers differ through the loops: 110 instructions to its 113.
void cPrim::FUN_004925e0(cPrimTagList::SortEntry* work) {
    s32 num = mpTagList->getMarkNum();
    cPrimTagList::SortEntry* entries = mpTagList->getMarkEntry(0);
    for (s32 width = 1; width < num; width *= 2) {
        s32 step = width * 2;
        for (s32 start = 0; start < num - width; start += step) {
            bool done = false;
            s32 mid = start + width;
            s32 right = mid;
            s32 end = MtMin(start + step, num);
            s32 left = start;
            s32 out = start;
            for (s32 i = start; i < mid; i++) {
                work[i] = entries[i];
            }
            for (s32 i = mid; i < end; i++) {
                work[i] = entries[i];
            }
            while (!done) {
                if (work[right].mKey > work[left].mKey) {
                    entries[out++] = work[right++];
                    if (right == end) {
                        done = true;
                    }
                } else {
                    entries[out++] = work[left++];
                    if (left == mid) {
                        left = right;
                        done = true;
                    }
                }
            }
            while (out < end) {
                entries[out++] = work[left++];
            }
        }
    }
}
#endif
