#ifndef GAME_WEAPON_KINDS_H
#define GAME_WEAPON_KINDS_H

#include "types.h"

namespace mercs {

// Whether an ID, of a weapon's class, is of one kind of weapon.
bool FUN_005d9a08(u32 id); // a grenade launcher
bool FUN_005d9a28(u32 id); // a rocket launcher
bool FUN_005d9a48(u32 id); // a machine gun
bool FUN_005d9a68(u32 id); // a rifle
bool FUN_005d9a88(u32 id); // a magnum
bool FUN_005d9aa8(u32 id); // a handgun
bool FUN_005d9ac4(u32 id); // a shotgun

} // namespace mercs

#endif
