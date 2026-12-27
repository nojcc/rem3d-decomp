#include "game/cArrangeListParam.h"
#include "engine/MtPropertyList.h"

namespace mercs {

#ifdef NON_MATCHING
// The constructor's two string assignments are inlined, where the original calls the assignment out of line: this
// file has too few uses of it until its other functions are written.
MT_NEW_INSTANCE(cArrangeListParam::cArrangeList)
#endif

#ifdef NON_MATCHING
// Matches but for 8 words: the offsets into the file's constant table, whose entries for the functions before this
// one are still unwritten.
void cArrangeListParam::cArrangeList::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mCharaName", &mCharaName, 1));
    list->FUN_002234b8(MtProperty(this, "mCharaID", &mCharaID, 1));
    list->FUN_002234b8(MtProperty(this, "mListNo", &mListNo, 1));
    list->FUN_002234b8(MtProperty(this, "mDataNo", &mDataNo, 1));
}
#endif

cArrangeListParam::cArrangeList::~cArrangeList() {
}

} // namespace mercs
