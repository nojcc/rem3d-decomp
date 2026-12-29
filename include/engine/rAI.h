#ifndef ENGINE_R_AI_H
#define ENGINE_R_AI_H

#include "engine/MtString.h"
#include "engine/cAIResource.h"
#include "engine/cResource.h"

#include <float.h>

// The settings of the tasks, loaded from a file. The names of the members are the property names, but
// for mTaskPerformanceInfoNum, which is ours.
class rAI : public cResource {
    MT_CLASS(rAI)

    // What nAI::TaskPerformanceInfo is made from.
    class TaskPerformanceInfo : public cAIResource {
        MT_CLASS(TaskPerformanceInfo)

        class LOD : public cAIResource {
            MT_CLASS(LOD)

            explicit LOD(bool enable = true, f32 indicator = 1.0f, u32 type = 0)
                : mEnablePerformanceManage(enable), mPerformanceIndicator(indicator), mOverloadManageType(type) {
            }
            virtual ~LOD();
            virtual void vf10(MtPropertyList* list);

            bool mEnablePerformanceManage;
            f32 mPerformanceIndicator;
            u32 mOverloadManageType;
        };

        TaskPerformanceInfo()
            : mOverloadManageType(0), mPerformanceIndicator(1.0f), mAllowTime(FLT_MAX), mLODNum(0), mpLODList(0) {
        }
        virtual ~TaskPerformanceInfo();
        virtual void vf10(MtPropertyList* list);

        // Deletes the levels and frees their list. The name is ours.
        void clearLODList() {
            if (mpLODList) {
                for (u32 i = 0; i < mLODNum; i++) {
                    delete mpLODList[i];
                }
                delete[] mpLODList;
            }
            mLODNum = 0;
            mpLODList = 0;
        }
        // The accessors of the array mpLODList.
        LOD* FUN_0046719c(u32 index);
        void FUN_004671b8(LOD* lod, u32 index);
        u32 FUN_004671d0();
        void FUN_004671d8(u32 num);

        MtString mDTIName;
        u32 mOverloadManageType;
        f32 mPerformanceIndicator;
        f32 mAllowTime;
        u32 mLODNum;
        LOD** mpLODList;
    };

    rAI() : mTaskPerformanceInfoNum(0), mpTaskPerformanceInfoList(0) {
        mAttr = 0x12;
    }
    virtual ~rAI();
    virtual void vf10(MtPropertyList* list);
    virtual const char* getExt() const {
        return "ais";
    }
    virtual bool vf2C(MtStream& stream);

    // Deletes the settings and frees their list. The name is ours.
    void clearTaskPerformanceInfoList() {
        if (mpTaskPerformanceInfoList) {
            for (u32 i = 0; i < mTaskPerformanceInfoNum; i++) {
                delete mpTaskPerformanceInfoList[i];
            }
            delete[] mpTaskPerformanceInfoList;
        }
        mTaskPerformanceInfoNum = 0;
        mpTaskPerformanceInfoList = 0;
    }
    // The accessors of the array mpTaskPerformanceInfoList.
    TaskPerformanceInfo* FUN_00467348(u32 index);
    void FUN_00467364(TaskPerformanceInfo* info, u32 index);
    u32 FUN_0046737c();
    void FUN_00467384(u32 num);

    u32 mTaskPerformanceInfoNum;
    TaskPerformanceInfo** mpTaskPerformanceInfoList;
    f32 mTaskPerformanceIndicator;
    char unk6C[4];
};

#endif
