#include "engine/cScrCommonFilter.h"

#include "engine/MtPropertyList.h"

namespace nCollision {

MT_NEW_INSTANCE(cScrCommonFilter)

cScrCommonFilter::cScrCommonFilter() : mScrType(-1) {
    FUN_00138324(0);
}

cScrCommonFilter::~cScrCommonFilter() {
}

u32 cScrCommonFilter::getScrGroup() const {
    return unk08;
}

u8 cScrCommonFilter::FUN_006b698c() const {
    return unk0C;
}

void cScrCommonFilter::FUN_00138324(u32 index) {
    unk08 = index <= 32 ? 1 << index : 1;
    unk0C = index;
}

void cScrCommonFilter::FUN_00138498(u32 group) {
    u8 no;
    for (no = 0; no < 32; no++) {
        if (group & (1 << no)) {
            break;
        }
    }
    unk08 = 1 << no;
    unk0C = no == 32 ? 0 : no;
}

// The two property functions are right but for the offsets into the file's constant table: the file also declares the
// properties of the classes that follow this one, which fill the table first.
#ifdef NON_MATCHING
void cScrCommonFilter::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mScrType", &mScrType));
    list->FUN_002234b8(MtProperty(this, "ScrGroup", MtProperty::TYPE_U32, &cScrCommonFilter::getScrGroup,
                                  &cScrCommonFilter::FUN_00138498));
    list->FUN_002234b8(MtProperty(this, "ScrGroup(Index)", MtProperty::TYPE_U32, &cScrCommonFilter::FUN_006b698c,
                                  &cScrCommonFilter::FUN_00138324));
}

void cScrCommonFilter::FUN_001384d0(MtPropertyList* list, MtObject* owner, const char* typeName, const char* groupName,
                                    const char* indexName) {
    list->FUN_002234b8(MtProperty(this, typeName, &mScrType));
    list->FUN_002234b8(MtProperty(this, groupName, MtProperty::TYPE_U32, &cScrCommonFilter::getScrGroup,
                                  &cScrCommonFilter::FUN_00138498, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, indexName, MtProperty::TYPE_U8, &cScrCommonFilter::FUN_006b698c,
                                  &cScrCommonFilter::FUN_00138324, MtProperty::ATTR_READ_ONLY));
}
#endif

} // namespace nCollision
