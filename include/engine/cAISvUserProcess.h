#ifndef ENGINE_C_AI_SV_USER_PROCESS_H
#define ENGINE_C_AI_SV_USER_PROCESS_H

#include "engine/MtPropertyList.h"
#include "engine/cAIService.h"

class cAIUserProcessContainer;

// The service that keeps the containers of user processes, and for each class that they work on, what an object of that
// class declares. The names of the members are ours.
class cAISvUserProcess : public cAIService {
    MT_CLASS(cAISvUserProcess)

    // The properties that an object of one class declares.
    class UserObjectInfo : public MtObject {
        MT_CLASS(UserObjectInfo)

        UserObjectInfo() : unk04(0), unk08(0), unk14(0), unk18(0) {
        }
        virtual ~UserObjectInfo() {
        }

        const MtDTI* unk04; // the class
        MtObject* unk08;    // the object that was asked, if any
        MtPropertyList unk0C;
        UserObjectInfo* unk14; // the one before
        UserObjectInfo* unk18; // the one after
    };

    cAISvUserProcess() : unk20(0), unk24(0), unk28(0), unk2C(0) {
    }
    virtual ~cAISvUserProcess();
    virtual void vf10(MtPropertyList* list);
    virtual void vf18();
    virtual void vf1C();

    void FUN_0025afc8(cAIUserProcessContainer* container); // adds it, unless there is one of its name
    MtObject* FUN_0025b188(u32 index);                     // the container with that number
    void FUN_0025b1b0(MtObject* container, u32 index);
    void FUN_0025b3e4(cAIUserProcessContainer* container); // takes it out and deletes it
    void FUN_0025b42c(MtObject* object, bool ask);         // notes what the object's class declares
    void FUN_0025b5dc(const MtDTI* type);                  // notes a class without an object
    u32 FUN_0025b6ac();                                    // how many containers there are
    cAIUserProcessContainer* FUN_0025b6d0(const char* name);
    cAIUserProcessContainer* FUN_0025b72c(const char* name, const MtDTI* type);
    void FUN_0025b820(u32 num);
    UserObjectInfo* FUN_0025b824(u32 index);
    void FUN_0025b84c(UserObjectInfo* info); // takes it out and deletes it
    u32 FUN_0025b894();                      // how many classes are noted
    UserObjectInfo* FUN_0025b8bc(const MtDTI* type);
    UserObjectInfo* FUN_0025b8e8(const char* name);

    cAIUserProcessContainer* unk20; // the first container
    cAIUserProcessContainer* unk24; // the last
    UserObjectInfo* unk28;          // the first noted class
    UserObjectInfo* unk2C;          // the last

  private:
    void append(cAIUserProcessContainer* container);
    void append(UserObjectInfo* info);
};

#endif
