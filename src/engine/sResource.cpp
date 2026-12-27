#include "engine/sResource.h"

#include "engine/MtPropertyList.h"
#include <stdio.h>
#include <string.h>

namespace sResource {

MT_NEW_INSTANCE(RemoteInfo)

void RemoteInfo::setFolderName(const char* name) {
    snprintf(mFolderName, sizeof(mFolderName), "%s", name);
    mFolderName[sizeof(mFolderName) - 1] = '\0';
    unk8C = strlen(mFolderName);
}

void RemoteInfo::setPCName(const char* name) {
    snprintf(mPCName, sizeof(mPCName), "%s", name);
    mPCName[sizeof(mPCName) - 1] = '\0';
    unk88 = strlen(mPCName);
}

const char* RemoteInfo::getFolderName() {
    return mFolderName;
}

const char* RemoteInfo::getPCName() {
    return mPCName;
}

// The game has this as an inline member of the class. It is here because what would emit it is the table of virtual
// functions, which needs vf10.
RemoteInfo::~RemoteInfo() {
}

#ifdef NON_MATCHING
// Short of the game's: the game calls the function that adds a property, as it does in a file with more callers of
// it. The other classes of the file are not declared yet.
void RemoteInfo::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mEnable", &mEnable, 3));
    list->FUN_002234b8(
        MtProperty(this, "mPCName", MtProperty::TYPE_CSTRING, &RemoteInfo::getPCName, &RemoteInfo::setPCName));
    list->FUN_002234b8(MtProperty(this, "mFolderName", MtProperty::TYPE_CSTRING, &RemoteInfo::getFolderName,
                                  &RemoteInfo::setFolderName));
}
#endif

} // namespace sResource
