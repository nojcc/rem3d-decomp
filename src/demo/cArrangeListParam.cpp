#include "demo/cArrangeListParam.h"
#include "engine/MtPropertyList.h"
#include "engine/sResource.h"

namespace app {

#ifdef NON_MATCHING
// These three match, as does the destructor in the header, but cannot be placed: they call the string assignment out
// of line, and the copy the compiler emits of the inline one is not the original's.
MT_NEW_INSTANCE(cArrangeListParam)

MT_NEW_INSTANCE(cArrangeListParam::cArrangeList)

void cArrangeListParam::FUN_003cd3a8(cResource* res) {
    if (mpResource) {
        mpResource->FUN_00697960();
        mpResource = 0;
    }
    mResourcePath = "";
    if (res) {
        if (res->mAttr & 8) {
            mpResource = FUN_006a3634(sResource::mpInstance, res, 1);
        } else {
            mpResource = res;
            mpResource->FUN_00697924();
        }
        mResourcePath = mpResource->mPath;
    }
    mArrangeList.deleteAll();
}
#endif

#ifdef NON_MATCHING
// The offsets into the file's constant table differ: its first 92 bytes belong to functions of another class, not
// written yet.
void cArrangeListParam::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(
        this, "ResourceData", "resource", static_cast<MtProperty::GetResource>(&cArrangeListParam::FUN_006debf4),
        static_cast<MtProperty::SetResource>(&cArrangeListParam::FUN_003cd3a8), MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "mResourcePath", &mResourcePath, 1));
    list->FUN_002234b8(MtProperty(this, "ArrangeList", MtProperty::TYPE_CLASS_REF, &cArrangeListParam::FUN_006dec94,
                                  &cArrangeListParam::FUN_003cd890, 0, &cArrangeListParam::FUN_006deca0,
                                  &cArrangeListParam::FUN_003cd8ac));
    list->FUN_002234b8(
        MtProperty(this, "AddArrangeList", static_cast<MtObject&>(mArrangeList), MtProperty::ATTR_GROUP));
}
#endif

void cArrangeListParam::FUN_003cd890(cArrangeList* entry, s32 index) {
    if (index >= 0 && (s32)mArrangeList.mLength > index) {
        mArrangeList.mpArray[index] = entry;
    }
}

#ifdef NON_MATCHING
// Matches but for 6 words: the new array and its size in bytes take each other's registers.
void cArrangeListParam::FUN_003cd8ac(u32 num) {
    mArrangeList.resize(num);
}
#endif

cResource* cArrangeListParam::FUN_006debf4() const {
    return mpResource;
}

cArrangeListParam::cArrangeList* cArrangeListParam::FUN_006dec94(s32 index) const {
    return static_cast<cArrangeList*>(mArrangeList.mpArray[index]);
}

u32 cArrangeListParam::FUN_006deca0() const {
    return mArrangeList.mLength;
}

#ifdef NON_MATCHING
// The offsets into the file's constant table differ: its first 92 bytes belong to functions of another class, not
// written yet.
void cArrangeListParam::cArrangeList::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mCharaName", &mCharaName, 1));
    list->FUN_002234b8(MtProperty(this, "mCharaID", &mCharaID, 1));
    list->FUN_002234b8(MtProperty(this, "mListNo", &mListNo, 1));
    list->FUN_002234b8(MtProperty(this, "mDataNo", &mDataNo, 1));
}
#endif

cArrangeListParam::cArrangeList::~cArrangeList() {
}

} // namespace app
