#include "engine/MtPropertyList.h"
#include "engine/nAIEnumObject.h"
#include "engine/nAIEnumProp.h"
#include "engine/nAILocalPropertyList.h"
#include "engine/nAITaskPerformanceInfo.h"

#include <string.h>

MT_NEW_INSTANCE(nAI::EnumObject)
MT_NEW_INSTANCE(nAI::LocalPropertyList)
MT_NEW_INSTANCE(nAI::TaskPerformanceInfo::LOD)
MT_NEW_INSTANCE(nAI::TaskPerformanceInfo)
MT_NEW_INSTANCE(nAI::EnumProp)

nAI::LocalPropertyList::~LocalPropertyList() {
    if (unk08) {
        delete[] unk08;
    }
    unk04 = 0;
    unk08 = 0;
}

// 004663a4. Not matched: the file's constant table lacks two constants that the original has, which moves the others.
#ifdef NON_MATCHING
void nAI::TaskPerformanceInfo::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mName", MtProperty::TYPE_STRING, &TaskPerformanceInfo::getName,
                                  &TaskPerformanceInfo::setName));
    list->FUN_002234b8(MtProperty(this, "mPerformanceIndicator", &mPerformanceIndicator));
    list->FUN_002234b8(MtProperty(this, "mAllowTime", &mAllowTime));
    list->FUN_002234b8(MtProperty(this, "mOverloadManageType", &mOverloadManageType));
    list->FUN_002234b8(MtProperty(this, "LOD", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "LODList", MtProperty::TYPE_CLASS_REF, &TaskPerformanceInfo::FUN_004667ec,
                                  &TaskPerformanceInfo::FUN_00466808, 0, &TaskPerformanceInfo::FUN_0046681c,
                                  &TaskPerformanceInfo::FUN_00466824));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
}
#endif

// 00466658. Not matched: the file's constant table lacks two constants that the original has, which moves the others.
#ifdef NON_MATCHING
void nAI::TaskPerformanceInfo::LOD::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mEnablePerformanceManage", &mEnablePerformanceManage));
    list->FUN_002234b8(MtProperty(this, "mPerformanceIndicator", &mPerformanceIndicator));
    list->FUN_002234b8(MtProperty(this, "mOverloadManageType", &mOverloadManageType));
}
#endif

nAI::TaskPerformanceInfo::LOD::~LOD() {
}

nAI::TaskPerformanceInfo::LOD* nAI::TaskPerformanceInfo::FUN_004667ec(u32 index) {
    if (mpLODList && index < mLODNum) {
        return &mpLODList[index];
    }
    return 0;
}

void nAI::TaskPerformanceInfo::FUN_00466808(LOD*, u32) {
}

const char* nAI::TaskPerformanceInfo::getName() {
    return mpDTI->getName();
}

void nAI::TaskPerformanceInfo::setName(const char*) {
}

u32 nAI::TaskPerformanceInfo::FUN_0046681c() {
    return mLODNum;
}

void nAI::TaskPerformanceInfo::FUN_00466824(u32) {
}

nAI::TaskPerformanceInfo::~TaskPerformanceInfo() {
    if (mpLODList) {
        delete[] mpLODList;
    }
    mLODNum = 0;
    mpLODList = 0;
}

MT_ARRAY_DELETE_OUT_OF_LINE(nAI::TaskPerformanceInfo)

MT_ALIGNED_ARRAY_NEW(nAI::TaskPerformanceInfo)

nAI::EnumProp::~EnumProp() {
}

// 0046699c. Not matched: the file's constant table lacks two constants that the original has, which moves the others.
#ifdef NON_MATCHING
void nAI::EnumProp::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mValue", &mValue, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "mName", &mName));
    list->FUN_002234b8(MtProperty(this, "mEnumName", &mEnumName));
}
#endif

void nAI::EnumProp::FUN_00466ad0() {
    mValue = 0;
    MtDTI* dti = FUN_008092d8(mEnumName.c_str(), &DAT_008e5258);
    if (dti) {
        EnumObject* object = static_cast<EnumObject*>(dti->newInstance());
        if (object) {
            const char* name = mName.c_str();
            mValue = object->find(name);
            delete object;
        }
    }
}
