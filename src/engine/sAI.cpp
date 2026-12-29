#include "engine/MtPropertyList.h"
#include "engine/sAI.h"
#include "engine/sMain.h"

#include <string.h>

MT_NEW_INSTANCE(sAI)

MT_ALIGNED_NEW(sAI)

// 00468434. Not matched: a register, and the addresses of the strings after the file's constant table, which is one
// word short here.
#ifdef NON_MATCHING
sAI::sAI() {
    unk20 = 0;
    mpFirstService = 0;
    mpLastService = 0;
    mpFirstTask = 0;
    mpLastTask = 0;
    mPerformanceIndicator = 1.0f;
    mTaskPerformanceInfoNum = 0;
    mpTaskPerformanceInfoList = 0;
    mpInstance = this;
    unk40 = "newfile";
    FUN_00468184();
    unk18 = 0;
    FUN_004677b0("cAISvDynamicEnum", "DynamicEnum");
    FUN_004677b0("cAISvUserProcess", "UserProcess");
}
#endif

sAI::~sAI() {
    for (cAIService* service = mpFirstService; service;) {
        cAIService* current = service;
        service = service->mpNext;
        delete current;
    }
    mpFirstService = 0;
    mpLastService = 0;
    clearTaskPerformanceInfoList();
    mpInstance = 0;
}

// 004677b0. Not matched: the registers of isKindOf are others.
#ifdef NON_MATCHING
void sAI::FUN_004677b0(const char* className, const char* name) {
    MtDTI* dti = FUN_008092d8(className, &DAT_008e5258);
    if (!dti) {
        return;
    }
    MtObject* object = dti->newInstance();
    if (!object) {
        return;
    }
    bool kind = object->getDTI()->isKindOf(cAIService::DTI);
    cAIService* service = kind ? static_cast<cAIService*>(object) : 0;
    if (service) {
        FUN_00467524(service, name);
    } else {
        delete object;
    }
}
#endif

// 00467524. Not matched: the original has the body of FUN_00467908 in it, and here it is a call.
#ifdef NON_MATCHING
void sAI::FUN_00467524(cAIService* service, const char* name) {
    if (!service) {
        return;
    }
    if (FUN_00467908(service->getDTI(), name)) {
        return;
    }
    if (name) {
        service->mName = name;
    } else {
        service->mName.set(service->getDTI()->getName());
    }
    if (!mpFirstService) {
        mpFirstService = service;
        service->mpPrev = 0;
    } else {
        mpLastService->mpNext = service;
        service->mpPrev = mpLastService;
    }
    service->mpNext = 0;
    mpLastService = service;
}
#endif

// 004678ac. Not matched: the result of the comparison is in another register.
#ifdef NON_MATCHING
cAIService* sAI::FUN_004678ac(const char* name) {
    for (cAIService* service = mpFirstService; service; service = service->mpNext) {
        if (service->mName.equals(name)) {
            return service;
        }
    }
    return 0;
}
#endif

cAIService* sAI::FUN_00467908(const MtDTI* dti, const char* name) {
    for (cAIService* service = mpFirstService; service; service = service->mpNext) {
        bool kind = service->getDTI()->isKindOf(*dti);
        if (kind && (!name || service->mName.equals(name))) {
            return service;
        }
    }
    return 0;
}

u32 sAI::FUN_00467a14() {
    cAIService* service = mpFirstService;
    u32 num = 0;
    for (; service; service = service->mpNext) {
        num++;
    }
    return num;
}

void sAI::FUN_00467a38(u32) {
}

// 004682c8. Not matched: the address of sMain::mpInstance is loaded after the first test and not before it.
#ifdef NON_MATCHING
void sAI::vf1C() {
    for (cAIService* service = mpFirstService; service; service = service->mpNext) {
        if (!(service->unk08 & 1) && !(sMain::getInstance()->isPaused() && (service->unk08 & 2))) {
            service->vf1C();
        }
    }
    for (cAITask* task = mpFirstTask; task;) {
        cAITask* current = task;
        task = task->mpNext;
        current->call(&cAITask::FUN_0064e7d4);
    }
}
#endif

// 00467a3c. Matches only in a file where sAI::vf1C is built: the constant of its member function comes first in the
// file's table.
#ifdef NON_MATCHING
void sAI::vf10(MtPropertyList* list) {
    cSystem::vf10(list);
    list->FUN_002234b8(MtProperty(this, "Service", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "ServiceList", MtProperty::TYPE_CLASS_REF, &sAI::FUN_00467db4,
                                  &sAI::FUN_00467de4, MtProperty::ATTR_GROUP, &sAI::FUN_00467a14, &sAI::FUN_00467a38));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "System Performance", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "PerformanceIndicator", &mPerformanceIndicator));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "Task Performance Setting", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "TaskPerformanceInfoList", MtProperty::TYPE_CLASS_REF, &sAI::FUN_0046809c,
                                  &sAI::FUN_004680c4, MtProperty::ATTR_GROUP, &sAI::FUN_004680c8, &sAI::FUN_00468118));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
}
#endif

cAIService* sAI::FUN_00467db4(u32 index) {
    u32 i = 0;
    for (cAIService* service = mpFirstService; service; service = service->mpNext, i++) {
        if (index == i) {
            return service;
        }
    }
    return 0;
}

void sAI::FUN_00467de4(cAIService*, u32) {
}

void sAI::FUN_00467de8(u32* num, const MtDTI* dti) {
    for (const MtDTI* child = dti->mpChild; child; child = child->mpNext) {
        bool skip = child->mAttr & 1;
        if (!skip) {
            (*num)++;
        }
        FUN_00467de8(num, child);
    }
}

nAI::TaskPerformanceInfo* sAI::FUN_0046809c(u32 index) {
    if (!mpTaskPerformanceInfoList || index >= mTaskPerformanceInfoNum) {
        return 0;
    }
    return &mpTaskPerformanceInfoList[index];
}

void sAI::FUN_004680c4(nAI::TaskPerformanceInfo*, u32) {
}

u32 sAI::FUN_004680c8() {
    return mTaskPerformanceInfoNum;
}

// 004680d0. Not matched: one register more than the original.
#ifdef NON_MATCHING
nAI::TaskPerformanceInfo* sAI::FUN_004680d0(const MtDTI* dti) {
    if (mpTaskPerformanceInfoList) {
        for (u32 i = 0; i < mTaskPerformanceInfoNum; i++) {
            nAI::TaskPerformanceInfo* info = &mpTaskPerformanceInfoList[i];
            if (info->mpDTI == dti) {
                return info;
            }
        }
    }
    return 0;
}
#endif

void sAI::FUN_00468118(u32) {
}

void sAI::FUN_0046811c(u32* index, const MtDTI* dti) {
    for (const MtDTI* child = dti->mpChild; child; child = child->mpNext) {
        bool skip = child->mAttr & 1;
        if (!skip) {
            nAI::TaskPerformanceInfo* info = &mpTaskPerformanceInfoList[*index];
            info->mpDTI = child;
            (*index)++;
        }
        FUN_0046811c(index, child);
    }
}

bool sAI::FUN_00468184() {
    u32 num = 0;
    FUN_00467de8(&num, &cAITask::DTI);
    if (!createTaskPerformanceInfoList(num)) {
        return false;
    }
    u32 index = 0;
    FUN_0046811c(&index, &cAITask::DTI);
    return true;
}

void sAI::vf18() {
    for (cAIService* service = mpFirstService; service; service = service->mpNext) {
        service->vf18();
    }
    unk20 = 0;
}

// 004683c0. Not matched: two registers are exchanged.
#ifdef NON_MATCHING
void sAI::FUN_004683c0() {
    for (cAIService* service = mpFirstService; service; service = service->mpNext) {
        if ((service->unk08 & 1) && !(sMain::getInstance()->isPaused() && (service->unk08 & 2))) {
            service->vf1C();
        }
    }
}
#endif
