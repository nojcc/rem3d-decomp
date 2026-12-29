#ifndef ENGINE_R_GUI_ICON_INFO_H
#define ENGINE_R_GUI_ICON_INFO_H

#include "engine/cResource.h"

class MtAllocator;

// Probably the icons a GUI text can name. The names of the helper type and of its members are ours.
class rGUIIconInfo : public cResource {
    MT_CLASS(rGUIIconInfo)

    // An entry of a list of names; a list ends with a null name.
    struct Entry {
        const char* mpName;
        s32 mValue;
    };

    // Copies the file's list and its names into memory of the allocator.
    void FUN_001f4518(Entry** list, char** names, MtAllocator* allocator);

    char unk60[0x10];
};

#endif
