#ifndef ENGINE_R_VRAM_LOAD_LIST_H
#define ENGINE_R_VRAM_LOAD_LIST_H

#include "engine/cResource.h"

// A list of resources, by their IDs. The names of the members are ours.
class rVramLoadList : public cResource {
    MT_CLASS(rVramLoadList)

    // How the loaded file starts.
    struct Header {
        u32 unk0;
        u32 unk4;
        u32 mNum;
        u32 unkC;
        u64 mID[1]; // mNum of them
    };

    u32 getNum() const {
        return mpHeader ? mpHeader->mNum : 0;
    }
    bool FUN_0020a398(u64 id); // whether the list has the ID

    Header* mpHeader;
    char unk64[4];
};

#endif
