#include "game/weaponKinds.h"

#include "game/classId.h"

namespace mercs {

bool FUN_005d9a08(u32 id) {
    return getIdKind(id) == ID_WP_GND_LAUNCHER_EXP;
}

bool FUN_005d9a28(u32 id) {
    return getIdKind(id) == ID_WP_RKT_LAUNCHER;
}

bool FUN_005d9a48(u32 id) {
    return getIdKind(id) == ID_WP_MHG_MP5;
}

bool FUN_005d9a68(u32 id) {
    return getIdKind(id) == ID_WP_RLF_S75;
}

bool FUN_005d9a88(u32 id) {
    return getIdKind(id) == ID_WP_MGN_M29;
}

bool FUN_005d9aa8(u32 id) {
    return getIdKind(id) == ID_WP_HDG_M92F;
}

bool FUN_005d9ac4(u32 id) {
    return getIdKind(id) == ID_WP_SHG_M37;
}

} // namespace mercs
