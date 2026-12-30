#ifndef GAME_CLASS_ID_H
#define GAME_CLASS_ID_H

#include "types.h"

namespace mercs {

// IDs of the game's classes, as an object's registration gives them. The values are the registered IDs; the
// enumerators' names are ours, made from the class names. ID_NONE is no registration's: it stands for no item.
enum ClassId {
    ID_NONE = 0x80000000,
    ID_PL_CHRIS = 0x80010000,
    ID_PL_JILL = 0x80010010,
    ID_PL_REBECCA = 0x80010020,
    ID_PL_CLAIRE = 0x80010030,
    ID_PL_HUNK = 0x80010040,
    ID_PL_BARRY = 0x80010050,
    ID_PL_KRAUSER = 0x80010060,
    ID_PL_WESKER = 0x80010070,
    ID_PL_WESKER_COS2 = 0x80010170,
    ID_MAJINI = 0x80030000,
    ID_MAJINI_ARMED = 0x80030010,
    ID_MAJINI_ARMED05 = 0x80030015,
    ID_MAJINI_ARMED_SET_A = 0x8003001a,
    ID_MAJINI_EVIL_BELIEVER = 0x80030020,
    ID_EVIL_BELIEVER04 = 0x80030024,
    ID_PLAGA = 0x80030100,
    ID_MAJINI_BIGMAN = 0x80030200,
    ID_MERCE_CHAIN_SAW = 0x80030210,
    ID_MERCE_CHAIN_SAW_RED = 0x80030220,
    ID_MERCE_GATLINGGUN = 0x80030230,
    ID_MERCE_PUNISHER = 0x80030240,
    ID_MERCE_PUNISHER_RED = 0x80030250,
    ID_MERCE_GARRADOR = 0x80030260,
    ID_MERCE_BIG_CHAIN_SAW = 0x80030270,
    ID_MERCE_POPOKARIMU = 0x80030300,
    ID_MERCE_BUI_KICHWA = 0x80030401,
    ID_IT_GREEN_PLANT = 0x80040100,
    ID_IT_GREEN_HERB = 0x80040101,
    ID_IT_BULLET_HDG = 0x80040200,
    ID_IT_BULLET_SHG = 0x80040201,
    ID_IT_BULLET_MHG = 0x80040202,
    ID_IT_BULLET_RLF = 0x80040203,
    ID_IT_BULLET_MGN = 0x80040204,
    ID_IT_BULLET_EXP = 0x80040205,
    ID_IT_BULLET_FLH = 0x80040206,
    ID_IT_BULLET_ELE = 0x80040207,
    ID_IT_COMBO_BONUS = 0x80040300,
    ID_WP_HDG_M92F = 0x80050000,
    ID_WP_HDG_SMR_EDG_WSK = 0x80050030,
    ID_WP_MGN_M29 = 0x80050100,
    ID_WP_MHG_MP5 = 0x80050200,
    ID_WP_SHG_M37 = 0x80050300,
    ID_WP_SHG_HYDRA = 0x80050310,
    ID_WP_RLF_S75 = 0x80050400,
    ID_WP_GND_LAUNCHER_EXP = 0x80050500,
    ID_WP_GND_LAUNCHER_EXP_SHELL = 0x80050501,
    ID_WP_GND_LAUNCHER_FLH = 0x80050510,
    ID_WP_GND_LAUNCHER_FLH_SHELL = 0x80050511,
    ID_WP_GND_LAUNCHER_ELE = 0x80050520,
    ID_WP_GND_LAUNCHER_ELE_SHELL = 0x80050521,
    ID_WP_GND_LAUNCHER_2WAY = 0x80050530,
    ID_WP_RKT_LAUNCHER = 0x80050600,
    ID_WP_RKT_LAUNCHER_SHELL = 0x80050601,
    ID_WP_ARCHERY = 0x80050700,
    ID_WP_ARCHERY_ARROW = 0x80050701,
    ID_WP_KNF_JILL = 0x80050800,
    ID_WP_GND_HAND = 0x80050900,
    ID_WP_GND_FLASH = 0x80050920,
    ID_WP_MINE = 0x80050930,
    ID_LASER_SIGHT = 0x80050a00,
    ID_WP_AXE = 0x80050b00,
    ID_WP_BOTTLE = 0x80050b01,
    ID_WP_SHOVEL = 0x80050b02,
    ID_WP_PICKAXE = 0x80050b03,
    ID_WP_DYNAMITE = 0x80050b04,
    ID_WP_BOW_GUN = 0x80050b05,
    ID_WP_ARROW = 0x80050b06,
    ID_WP_STUN_ROD = 0x80050b10,
    ID_WP_SHIELD_METAL = 0x80050b11,
    ID_WP_GND_HAND_EM = 0x80050b12,
    ID_WP_GND_FLASH_EM = 0x80050b13,
    ID_WP_COMBAT_KNIFE = 0x80050b14,
    ID_WP_RKT_LAUNCHER_EM = 0x80050b15,
    ID_WP_ROCKET_EM = 0x80050b16,
    ID_WP_DYNAMITE2 = 0x80050b20,
    ID_WP_FLAIL = 0x80050b21,
    ID_WP_SHIELD_WOOD = 0x80050b22,
    ID_WP_SCYTHE = 0x80050b23,
    ID_WP_BOW_GUN2 = 0x80050b24,
    ID_WP_ARROW2 = 0x80050b25,
    ID_WP_RKT_LAUNCHER_EM2 = 0x80050b26,
    ID_WP_ROCKET_EM2 = 0x80050b27,
    ID_WP_GND_HAND_EM_GG = 0x80050c31,
    ID_WP_BULLET = 0x80050e00,
    ID_DRUM = 0x80060003,
    ID_GAS_CYLINDER = 0x80060009
};

// A category of classes is what an ID has under one mask, and a kind, a group of them, what it has under another.
// A kind is compared with the ID of its first class. The names of these are ours.
enum {
    ID_CATEGORY_MASK = 0xf00f0000,
    ID_KIND_MASK = 0xf00fff00,
    ID_CLASS_MASK = 0xf00fffff, // all but the second and third digits, which no registered ID uses
    // Keeps the category and the second lowest digit: of a player, which character it is, whatever the costume.
    ID_CHARACTER_MASK = 0xf00f00f0,
    ID_GROUP_MASK = 0xf00f0f00, // the category and the third lowest digit: among enemies, whether one is a plaga
    ID_CATEGORY_PLAYER = 0x80010000,
    ID_CATEGORY_ENEMY = 0x80030000,
    ID_CATEGORY_ITEM = 0x80040000,
    ID_CATEGORY_WEAPON = 0x80050000,
    ID_CATEGORY_UNK6 = 0x80060000,
    ID_KIND_GND_HAND_EM_GG = 0x80050c00 // no class has this as its ID
};

inline u32 getIdCategory(u32 id) {
    return id & ID_CATEGORY_MASK;
}

inline u32 getIdGroup(u32 id) {
    return id & ID_GROUP_MASK;
}

inline u32 getIdKind(u32 id) {
    return id & ID_KIND_MASK;
}

inline bool isPlayerId(u32 id) {
    return getIdCategory(id) == ID_CATEGORY_PLAYER;
}

inline bool isEnemyId(u32 id) {
    return getIdCategory(id) == ID_CATEGORY_ENEMY;
}

inline bool isItemId(u32 id) {
    return getIdCategory(id) == ID_CATEGORY_ITEM;
}

inline bool isWeaponId(u32 id) {
    return getIdCategory(id) == ID_CATEGORY_WEAPON;
}

} // namespace mercs

#endif
