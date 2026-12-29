#ifndef ENGINE_C_PRIM_TAG_MANAGER_H
#define ENGINE_C_PRIM_TAG_MANAGER_H

#include "engine/cPrimTagList.h"

class cPrim;

// Probably owns the memory of the tag lists and shares it out among them. The names of the members are ours.
class cPrimTagManager : public cPrimObj {
    MT_CLASS(cPrimTagManager)

    cPrimTagManager() {
    }
    cPrimTagManager(u32 size); // the size of both arrays together, in bytes
    virtual ~cPrimTagManager();

    void FUN_0024e34c(cPrim** prims, u32 num); // probably: gives each an equal share and empties its list

    cPrimTagList::Tag* mpTags;
    cPrimTagList::SortEntry* mpSortEntries;
    u32 mSize; // the constructor's argument
    u32 mTagNum;
};

#endif
