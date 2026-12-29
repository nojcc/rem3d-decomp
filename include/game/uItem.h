#ifndef GAME_U_ITEM_H
#define GAME_U_ITEM_H

#include "game/Unk005f22e0.h"
#include "game/cItem.h"
#include "game/rItemParam.h"
#include "game/uCharaBase.h"

namespace mercs {

// Probably the kinds of ammunition among a parameters' flags: of a weapon, what it takes. The names are ours.
enum { AMMO_FLAGS = 0x387e0 };

inline u32 getAmmoFlags(const rItemParam::ItemParam* param) {
    return param->mFlag & AMMO_FLAGS;
}

// The base of the items and weapons.
class uItem : public uCharaBase {
    MT_CLASS(uItem)

    // The name is ours.
    cItem* unkCount() {
        return &unkD48;
    }

    void FUN_005615dc(); // probably sets its commands up again

    char unkD34[0x14];
    cItem unkD48;
    rItemParam::ItemParam* unkD54; // probably its parameters
    u32 unkD58;                    // probably a state
    Unk005e535c unkD5C;
    Unk005e535c unkD6C;
    char unkD7C[0xb4];
};

} // namespace mercs

#endif
