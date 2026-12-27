#ifndef ENGINE_S_RESOURCE_H
#define ENGINE_S_RESOURCE_H

#include "engine/MtObject.h"

// sResource is a class, which is not declared yet.
namespace sResource {

// Probably where resources are taken from on another computer. The names of mEnable, mPCName and mFolderName are the
// property names.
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

} // namespace sResource

#endif
