#include "game/cArrangeListParam.h"
#include "engine/MtPropertyList.h"
#include "engine/sResource.h"

namespace mercs {

MT_NEW_INSTANCE(cArrangeListParam)

MT_NEW_INSTANCE(cArrangeListParam::cArrangeList)

#ifdef NON_MATCHING
// Matches, but cannot be placed: its "" is in the file's constant table, which is not complete.
cArrangeListParam::cArrangeListParam() : mArrangeList(false) {
    mpResource = 0;
    mResourcePath.FUN_0066e958("");
}
#endif

#ifdef NON_MATCHING
// Both destructors match, but cannot be placed: their "" is in the file's constant table, which is not complete.
cArrangeListParam::~cArrangeListParam() {
    releaseResource(mpResource);
    mResourcePath.FUN_0066e958("");
    mArrangeList.deleteAll();
}
#endif

void cArrangeListParam::FUN_004aaf1c(cResource* res) {
    releaseResource(mpResource);
    mResourcePath.FUN_0066e958("");
    if (res) {
        if (res->mAttr & 8) {
            mpResource = FUN_006a3634(sResource::mpInstance, res, 1);
        } else {
            mpResource = res;
            mpResource->FUN_00697924();
        }
        mResourcePath.FUN_0066e958(mpResource->mPath);
    }
    mArrangeList.deleteAll();
}

#ifdef NON_MATCHING
// The offsets into the file's constant table differ: its first 92 bytes belong to functions of another class, not
// written yet.
void cArrangeListParam::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(
        this, "ResourceData", "resource", static_cast<MtProperty::GetResource>(&cArrangeListParam::FUN_006f4ee8),
        static_cast<MtProperty::SetResource>(&cArrangeListParam::FUN_004aaf1c), MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "mResourcePath", &mResourcePath, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "ArrangeList", MtProperty::TYPE_CLASS_REF, &cArrangeListParam::FUN_006f4f88,
                                  &cArrangeListParam::FUN_004ab404, 0, &cArrangeListParam::FUN_006f4f94,
                                  &cArrangeListParam::FUN_004ab420));
    list->FUN_002234b8(
        MtProperty(this, "AddArrangeList", static_cast<MtObject&>(mArrangeList), MtProperty::ATTR_GROUP));
}
#endif

void cArrangeListParam::FUN_004ab404(cArrangeList* entry, s32 index) {
    if (index >= 0 && (s32)mArrangeList.mLength > index) {
        mArrangeList.mpArray[index] = entry;
    }
}

#ifdef NON_MATCHING
// Matches but for 6 words: the new array and its size in bytes take each other's registers.
void cArrangeListParam::FUN_004ab420(u32 num) {
    mArrangeList.resize(num);
}
#endif

cResource* cArrangeListParam::FUN_006f4ee8() const {
    return mpResource;
}

cArrangeListParam::cArrangeList* cArrangeListParam::FUN_006f4f88(s32 index) const {
    return static_cast<cArrangeList*>(mArrangeList.mpArray[index]);
}

u32 cArrangeListParam::FUN_006f4f94() const {
    return mArrangeList.mLength;
}

#ifdef NON_MATCHING
// The offsets into the file's constant table differ: its first 92 bytes belong to functions of another class, not
// written yet.
void cArrangeListParam::cArrangeList::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mCharaName", &mCharaName, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mCharaID", &mCharaID, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mListNo", &mListNo, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mDataNo", &mDataNo, MtProperty::ATTR_READ_ONLY));
}
#endif

cArrangeListParam::cArrangeList::~cArrangeList() {
}

} // namespace mercs
