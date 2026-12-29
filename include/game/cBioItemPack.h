#ifndef GAME_C_BIO_ITEM_PACK_H
#define GAME_C_BIO_ITEM_PACK_H

#include "game/cItemPack.h"
#include "game/classId.h"
#include "game/uItem.h"

namespace mercs {

class uPlayer;

// A player's items. An item is told by the ID in its class's registration.
class cBioItemPack : public cItemPack {
    MT_CLASS(cBioItemPack)

    // Probably the parameters of the chosen item, or null.
    rItemParam::ItemParam* unkParam() const;

    // The name is ours.
    static bool unkIs80050a00To0c00(u32 kind) {
        return kind == ID_LASER_SIGHT || kind == ID_WP_AXE || kind == ID_KIND_GND_HAND_EM_GG;
    }

    cBioItemPack();
    virtual ~cBioItemPack();
    virtual void vf10(MtPropertyList* list);
    virtual void vf1C(u32 slot, uItem* item, u32 arg, bool silent); // probably takes an item in
    virtual void vf20() {
    } // removed from every vtable in the image
    virtual void vf24() {
    } // removed from every vtable in the image
    virtual void vf28(u32 from, u32 to);  // combines two items, or swaps them
    virtual u32 vf2C(u32 slot) const;     // the kind of the item in a slot
    virtual s32 vf30(u32 slot) const;     // its number
    virtual void vf34(u32 slot, s32 num); // adds to the number
    virtual void vf38(u32 slot, s32 num); // takes from the number

    bool FUN_004fe54c(u32 id); // probably whether an item of a kind can be chosen
    bool FUN_004fe624();       // probably uses the chosen item up by one
    u32 FUN_004fe6d8();        // the flags of all the items
    bool FUN_004fe734(u32 slot, bool forward);
    bool FUN_004fe864();         // probably whether the chosen weapon has to be reloaded
    s32 FUN_004fe9dc(u32 flags); // the ammunition for flags
    bool FUN_004fea44(u32 slot); // chooses a slot
    bool FUN_004febbc();         // probably reloads the chosen weapon
    bool FUN_004fecfc();
    bool FUN_004fed24(bool draw); // shows or hides the chosen item
    static u32 FUN_004fedfc(u32 set, u32 slot);
    u32 FUN_004fee14(u32 kind); // the slot of the weapon that takes a kind of ammunition
    bool FUN_004feff4();
    bool FUN_004ff06c(); // whether the chosen item is a weapon
    bool FUN_004ffbc0();
    bool FUN_004ffc30();
    bool FUN_004ffe6c();
    bool FUN_004ffe9c();

    uPlayer* unk28; // probably the player
    u32 unk2C;      // probably the chosen slot
    u32 unk30;
    u32 unk34;
    u32 unk38;
    u32 unk3C;
    bool unk40;
    bool unk41;
};

inline rItemParam::ItemParam* cBioItemPack::unkParam() const {
    uItem* item = vf18(unk2C);
    rItemParam::ItemParam* param = 0;
    if (item) {
        param = vf18(unk2C)->unkD54;
    }
    return param;
}

} // namespace mercs

#endif
