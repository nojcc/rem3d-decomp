#ifndef ENGINE_C_SCR_COMMON_FILTER_H
#define ENGINE_C_SCR_COMMON_FILTER_H

#include "engine/MtObject.h"

namespace nCollision {

// Probably a filter for queries on the stage's collision; it holds a type and one of 32 groups.
class cScrCommonFilter : public MtObject {
    MT_CLASS(cScrCommonFilter)

    cScrCommonFilter();
    virtual ~cScrCommonFilter();
    virtual void vf10(MtPropertyList* list);

    // Adds the filter's members to another object's list, under the names given.
    void FUN_001384d0(MtPropertyList* list, MtObject* owner, const char* typeName, const char* groupName,
                      const char* indexName);
    u32 getScrGroup() const {
        return unk08;
    }
    void FUN_00138498(u32 group); // sets "ScrGroup"
    u8 FUN_006b698c() const {
        return unk0C;
    }
    void FUN_00138324(u32 index); // sets "ScrGroup(Index)"

    u32 mScrType;
    u32 unk08; // "ScrGroup": the bit of the group
    u8 unk0C;  // "ScrGroup(Index)": its number
};

} // namespace nCollision

#endif
