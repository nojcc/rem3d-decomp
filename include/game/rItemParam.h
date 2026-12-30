#ifndef GAME_R_ITEM_PARAM_H
#define GAME_R_ITEM_PARAM_H

#include "engine/cResource.h"
#include "engine/MtArray.h"
#include "engine/MtPropertyList.h"
#include "engine/MtString.h"

namespace mercs {

// Probably the table of the items' parameters. Its members are named after their property labels; only mParamList
// puts an m in front of its label.
class rItemParam : public cResource {
    MT_CLASS(rItemParam)

    // The members' names are translations of the property labels.
    class ItemParam : public MtObject {
        MT_CLASS(ItemParam)

        ItemParam();
        virtual ~ItemParam();
        virtual void vf10(MtPropertyList* list);

        // A number of mpValue, 0 past the end. The name is ours.
        f32 getValue(u32 no) const {
            return no < mValueNum ? mpValue[no] : 0.0f;
        }

        MtString mName;
        u32 mId;
        u8 mType; // registered as an unsigned 32-bit value
        u32 mValueNum;
        f32* mpValue;
        f32 mPlacementData[3];
        f32 mDropData[3];
        u32 mFlag;
    };

    virtual void vf10(MtPropertyList* list);

    // The elements of paramList and its length.
    ItemParam* FUN_004ec4f0(u32 index);
    void FUN_004ec508(ItemParam* item, u32 index);
    u32 FUN_004ebcd0();
    void FUN_004ebcd8(u32 num);

    u32 magic;
    u32 version;
    u32 num;
    MtArray mParamList;
};

} // namespace mercs

#endif
