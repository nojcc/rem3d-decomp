#include "game/sEnemy.h"
#include "game/uEnemyBase.h"

namespace mercs {

// Declared only: the file's static initialiser, which sets it to no link, is not written.
extern template Unk00899464<uEnemyBase>::Iterator Unk00899464<uEnemyBase>::sNone;

void sEnemy::FUN_005702b0(u32 serial) {
    for (u32 i = 0; i < 2; i++) {
        if (unk9C[i] == serial) {
            unk9C[i] = -1;
        }
    }
}

bool sEnemy::FUN_00570328(Unk00899590<uEnemyBase>* link) {
    return unk5C.contains(link);
}

void sEnemy::FUN_00570360(u32 player, u32 enemy) {
    if (player < 2) {
        unk9C[player] = enemy;
    }
}

void sEnemy::FUN_00570370(u32 serial) {
    for (u32 i = 0; i < 2; i++) {
        if (unkA4[i] == serial) {
            unkA4[i] = -1;
        }
    }
}

void sEnemy::FUN_00570b00(u32 player, u32 enemy) {
    if (player < 2) {
        unkA4[player] = enemy;
    }
}

bool sEnemy::FUN_005712bc() {
    s32 i = 0;
    while (i < mThinkNetGestMax) {
        if (!unk74[i]) {
            return false;
        }
        i++;
    }
    return true;
}

bool sEnemy::FUN_005712f8() {
    s32 i = 0;
    while (i < mThinkNetHostMax) {
        if (!unk70[i]) {
            return false;
        }
        i++;
    }
    return true;
}

bool sEnemy::FUN_00571334() {
    s32 count = 0;
    for (Unk00899464<uEnemyBase>::Iterator it = unk5C.begin(); it != unk5C.end(); ++it) {
        count++;
        if (count >= mThinkCharaMax) {
            return true;
        }
    }
    return false;
}

bool sEnemy::FUN_0057149c() {
    bool found = false;
    for (Unk00899464<uEnemyBase>::Iterator it = unk5C.begin(); it != unk5C.end(); ++it) {
        if (it.getLink() == Unk00899464<uEnemyBase>::sNone.getLink()) {
            break;
        }
        if ((*it)->unkD34 & 0x100) {
            return true;
        }
    }
    return found;
}

void sEnemy::FUN_005714f0() {
    for (Unk00899464<uEnemyBase>::Iterator it = unk5C.begin(); it != unk5C.end(); ++it) {
        if (it.getLink() == Unk00899464<uEnemyBase>::sNone.getLink()) {
            break;
        }
        (*it)->FUN_004f20c8(0x100);
    }
}

void sEnemy::FUN_0057153c() {
    unk88 = 30.0f;
}

void sEnemy::FUN_00571e50(Unk00899590<uEnemyBase>* link) {
    unk1C.pushBack(link);
}

} // namespace mercs
