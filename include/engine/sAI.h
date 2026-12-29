#ifndef ENGINE_S_AI_H
#define ENGINE_S_AI_H

#include "engine/MtString.h"
#include "engine/cAIService.h"
#include "engine/cAITask.h"
#include "engine/cSystem.h"
#include "engine/nAITaskPerformanceInfo.h"

// The system that keeps the services and shares the time among the tasks. Where a property's label lacks the m, the
// member's name adds it; the names that no property gives are ours.
class sAI : public cSystem {
    MT_CLASS(sAI)

    static sAI* mpInstance;
    static sAI* getInstance() {
        return mpInstance;
    }

    sAI();
    virtual ~sAI();
    virtual void vf10(MtPropertyList* list);
    virtual void vf18();
    virtual void vf1C(); // updates services and the tasks that run over frames

    // Makes a service of the class of that name and adds it.
    void FUN_004677b0(const char* className, const char* name);
    void FUN_00467524(cAIService* service, const char* name); // adds a service, if it has none like it
    cAIService* FUN_004678ac(const char* name);               // the service of that name
    cAIService* FUN_00467908(const MtDTI* dti, const char* name);
    // The accessors of the array ServiceList.
    u32 FUN_00467a14();
    void FUN_00467a38(u32 num);
    cAIService* FUN_00467db4(u32 index);
    void FUN_00467de4(cAIService* service, u32 index);
    // The accessors of the array TaskPerformanceInfoList.
    nAI::TaskPerformanceInfo* FUN_0046809c(u32 index);
    void FUN_004680c4(nAI::TaskPerformanceInfo* info, u32 index);
    u32 FUN_004680c8();
    void FUN_00468118(u32 num);

    nAI::TaskPerformanceInfo* FUN_004680d0(const MtDTI* dti); // the settings of a class of tasks
    // Makes the list of settings, one for each class of tasks that derives from cAITask.
    bool FUN_00468184();
    // Count and fill in the classes that derive from dti.
    void FUN_00467de8(u32* num, const MtDTI* dti);
    void FUN_0046811c(u32* index, const MtDTI* dti);

    // The names of these two are ours.
    void clearTaskPerformanceInfoList() {
        if (mpTaskPerformanceInfoList) {
            delete[] mpTaskPerformanceInfoList;
        }
        mTaskPerformanceInfoNum = 0;
        mpTaskPerformanceInfoList = 0;
    }
    bool createTaskPerformanceInfoList(u32 num) {
        clearTaskPerformanceInfoList();
        mpTaskPerformanceInfoList = new (16) nAI::TaskPerformanceInfo[num];
        if (!mpTaskPerformanceInfoList) {
            return false;
        }
        mTaskPerformanceInfoNum = num;
        return true;
    }

    void FUN_00467e38(cAITask* task); // not written; adds the task to those that run over frames
    void FUN_00467f70(cAITask* task); // not written; takes it out
    void FUN_004683c0();              // updates the services that vf1C leaves

    char unk14[4];
    s64 unk18;
    u32 unk20;
    cAIService* mpFirstService;
    cAIService* mpLastService;
    cAITask* mpFirstTask;
    cAITask* mpLastTask;
    f32 mPerformanceIndicator;
    u32 mTaskPerformanceInfoNum;
    nAI::TaskPerformanceInfo* mpTaskPerformanceInfoList;
    MtString unk40; // starts as "newfile"
    char unk44[4];
};

#endif
