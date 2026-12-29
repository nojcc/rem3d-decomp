#ifndef ENGINE_N_AI_TASK_PERFORMANCE_INFO_H
#define ENGINE_N_AI_TASK_PERFORMANCE_INFO_H

#include "engine/MtObject.h"

#include <float.h>

namespace nAI {

// How much time the tasks of one class may take, and what they do when it is not enough. Members that are
// properties have the property names, mpLODList with mp in front of its label; the other names are ours.
class TaskPerformanceInfo : public MtObject {
    MT_CLASS(TaskPerformanceInfo)

    // The values for one level of detail.
    class LOD : public MtObject {
        MT_CLASS(LOD)

        explicit LOD(bool enable = true, f32 indicator = 1.0f, u32 type = 0)
            : mEnablePerformanceManage(enable), mPerformanceIndicator(indicator), mOverloadManageType(type) {
        }
        virtual ~LOD();
        virtual void vf10(MtPropertyList* list);

        MT_ARRAY_DELETE

        bool mEnablePerformanceManage;
        f32 mPerformanceIndicator;
        u32 mOverloadManageType;
    };

    TaskPerformanceInfo()
        : mpDTI(0), mOverloadManageType(1), mPerformanceIndicator(1.0f), mAllowTime(FLT_MAX), mLODNum(0), mpLODList(0) {
    }
    virtual ~TaskPerformanceInfo();
    virtual void vf10(MtPropertyList* list);

    static void operator delete[](void* p);
    static void* operator new[](size_t size, u32 align) throw();

    // The class's name, which is the property mName. It cannot be set.
    const char* getName();
    void setName(const char* name);
    // The accessors of the array LODList.
    LOD* FUN_004667ec(u32 index);
    void FUN_00466808(LOD* lod, u32 index);
    u32 FUN_0046681c();
    void FUN_00466824(u32 num);

    const MtDTI* mpDTI; // the class of the tasks
    u32 mOverloadManageType;
    f32 mPerformanceIndicator;
    f32 mAllowTime;
    u32 mLODNum;
    LOD* mpLODList;
};

} // namespace nAI

#endif
