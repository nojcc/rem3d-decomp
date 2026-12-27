#ifndef ENGINE_R_AI_FSM_LIST_H
#define ENGINE_R_AI_FSM_LIST_H

#include "engine/MtString.h"
#include "engine/cResource.h"
#include "engine/rAIFSM.h"

class rAIFSMList : public cResource {
    MT_CLASS(rAIFSMList)

    class Info : public MtObject {
        MT_CLASS(Info)

        Info() : mAttribute(0), mpFSM(0) {
        }
        virtual ~Info();
        virtual void vf10(MtPropertyList* list);

        MtString mName;
        u32 mAttribute;
        rAIFSM* mpFSM;
    };

    rAIFSMList() {
        mAttr = 0x12;
        mInfoNum = 0;
        mpInfoList = 0;
    }
    virtual ~rAIFSMList();
    virtual void vf10(MtPropertyList* list);
    virtual const char* getExt() const;
    virtual bool vf2C(MtStream& stream);
    virtual void vf40(); // called once the resource has been read

    // Deletes the entries. It is inlined wherever it is used, so it has no address; its name is ours.
    void clear() {
        if (mpInfoList) {
            for (u32 i = 0; i < mInfoNum; i++) {
                if (mpInfoList && i < mInfoNum && mpInfoList[i]) {
                    delete mpInfoList[i];
                    mpInfoList[i] = 0;
                }
            }
            delete[] mpInfoList;
        }
        mInfoNum = 0;
        mpInfoList = 0;
    }

    u32 FUN_0013e348();
    void FUN_0013e350(u32 num);
    Info* FUN_0013e71c(u32 index);
    void FUN_0013e738(Info* info, u32 index);

    u32 mInfoNum; // the names of the two members are ours
    Info** mpInfoList;
};

#endif
