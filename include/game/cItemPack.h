#ifndef GAME_C_ITEM_PACK_H
#define GAME_C_ITEM_PACK_H

#include "engine/MtObject.h"
#include "engine/MtPropertyList.h"

namespace mercs {

class uItem;

// How many slots there are, and the number that stands for none of them. The names are ours.
enum { ITEM_SLOT_NUM = 9, NO_ITEM_SLOT = 9 };

// The items in their slots. The names of the members are ours.
class cItemPack : public MtObject {
    MT_CLASS(cItemPack)

    cItemPack() {
        for (u32 i = 0; i < ITEM_SLOT_NUM; i++) {
            mpItem[i] = 0;
        }
    }
    virtual ~cItemPack();
    virtual void vf10(MtPropertyList* list);
    // The item in a slot, or null.
    virtual uItem* vf18(u32 slot) const {
        uItem* item = 0;
        if (slot < ITEM_SLOT_NUM) {
            item = mpItem[slot];
        }
        return item;
    }
    // Empty here and left out of the image; cBioItemPack overrides the first and the last.
    // The original has zero in the slots of vf1C, vf20, vf24 and vf28: nothing is known of their bodies.
    virtual void vf1C(u32 slot, uItem* item, u32 arg, bool silent);
    virtual void vf20();
    virtual void vf24();
    virtual void vf28(u32 from, u32 to);

    uItem* mpItem[ITEM_SLOT_NUM];
};

} // namespace mercs

#endif
