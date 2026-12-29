#ifndef ENGINE_S_RESOURCE_H
#define ENGINE_S_RESOURCE_H

#include "engine/cResource.h"
#include "engine/cSystem.h"

// Loads and keeps the resources.
class sResource : public cSystem {
    MT_CLASS(sResource)

    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    // Probably loads the resource of a class at a path.
    virtual cResource* vf30(const MtDTI& dti, const char* path, u32 mode);

    // Probably where resources are taken from on another computer. The names of mEnable, mPCName and mFolderName are
    // the property names.
    class RemoteInfo : public MtObject {
        MT_CLASS(RemoteInfo)

        RemoteInfo() : mEnable(false) {
            mPCName[0] = '\0';
            mFolderName[0] = '\0';
            unk88 = 0;
            unk8C = 0;
        }
        virtual ~RemoteInfo();
        virtual void vf10(MtPropertyList* list);

        // The getters and setters of the two names.
        const char* getPCName();
        void setPCName(const char* name);
        const char* getFolderName();
        void setFolderName(const char* name);

        bool mEnable;
        char mPCName[64];
        char mFolderName[64];
        u32 unk88; // the length of mPCName
        u32 unk8C; // the length of mFolderName
    };

    static sResource* mpInstance;

    char unk14[0x25104];
};

// Probably the resource system's copy of a resource whose attributes have bit 3.
cResource* FUN_006a3634(sResource* resources, cResource* res, u32 mode);

#endif
