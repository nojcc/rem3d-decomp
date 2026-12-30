#include "engine/cScrCommonFilter.h"

#include "engine/MtPropertyList.h"
#include "engine/cScrCollisionMoveMatrix.h"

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

void cScrCollisionMoveMatrix::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mFlgMoveEnable", &mFlgMoveEnable, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mFlgMatResetSet", &mFlgMatResetSet, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "Matrix Page", MtProperty::TYPE_PAGE_BEGIN));
    list->FUN_002234b8(MtProperty(this, "Matrix Now", MtProperty::TYPE_MATRIX, &cScrCollisionMoveMatrix::FUN_0013c2f0,
                                  &cScrCollisionMoveMatrix::FUN_0013cba0));
    list->FUN_002234b8(MtProperty(this, "Matrix Old", MtProperty::TYPE_MATRIX, &cScrCollisionMoveMatrix::FUN_0013ca84,
                                  &cScrCollisionMoveMatrix::FUN_0013b57c, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "Matrix Half", MtProperty::TYPE_MATRIX, &cScrCollisionMoveMatrix::FUN_0013cb10,
                                  &cScrCollisionMoveMatrix::FUN_0013b574, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "Matrix Move", MtProperty::TYPE_MATRIX, &cScrCollisionMoveMatrix::FUN_006b6eb4,
                                  &cScrCollisionMoveMatrix::FUN_0013c158,
                                  MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_PAGE_END));
}

MtMatrix cScrCollisionMoveMatrix::FUN_0013c2f0() {
    return *unk0C[0];
}

MtMatrix cScrCollisionMoveMatrix::FUN_0013ca84() {
    return *unk0C[2];
}

MtMatrix cScrCollisionMoveMatrix::FUN_0013cb10() {
    return *unk0C[1];
}

#ifdef NON_MATCHING
// 006b6eb4. The original has the sixteen sums in place; here rowTimes is not inlined.
MtMatrix cScrCollisionMoveMatrix::FUN_006b6eb4() const {
    return product(*unk18[2], *unk0C[0]);
}
#endif

void cScrCollisionMoveMatrix::FUN_0013cba0(const MtMatrix& matrix) {
    FUN_0013b584(matrix, 0);
}

void cScrCollisionMoveMatrix::FUN_0013b574(const MtMatrix& matrix) {
    FUN_0013b584(matrix, 1);
}

#ifdef NON_MATCHING
// 0013b57c. The original runs on into FUN_0013b584, which follows it; here the last instruction is a branch.
void cScrCollisionMoveMatrix::FUN_0013b57c(const MtMatrix& matrix) {
    FUN_0013b584(matrix, 2);
}
#endif

void cScrCollisionMoveMatrix::FUN_0013c158(const MtMatrix&) {
}

} // namespace nCollision
