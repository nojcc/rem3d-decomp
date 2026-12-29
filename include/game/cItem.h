#ifndef GAME_C_ITEM_H
#define GAME_C_ITEM_H

#include "engine/MtObject.h"
#include "engine/MtPropertyList.h"

namespace mercs {

// Probably holds how many of an item there are. The member's name is a translation of its property's label, "値".
class cItem : public MtObject {
    MT_CLASS(cItem)

    cItem();
    virtual ~cItem();
    virtual void vf10(MtPropertyList* list);

    // The name is ours.
    void unkTake(s32 num) {
        mValue = mValue > num ? mValue - num : 0;
    }

    u32 unk04;
    s32 mValue;
};

} // namespace mercs

#endif
